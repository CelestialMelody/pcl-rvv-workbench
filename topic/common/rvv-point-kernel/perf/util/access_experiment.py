#!/usr/bin/env python3
"""Formal opt-in point access experiment: plan, QEMU/ELF prepare, collect, report, plot.

Run from the workbench through make access-plan/access-prepare/access-benchmark.
All paths and run IDs are explicit; the original four BENCH workflows stay usable.
"""
import argparse
import fcntl
from hashlib import sha256
import json
import os
from pathlib import Path
import re
import shlex
import struct
import subprocess
import sys
import time
from statistics import median

import numpy as np

ROOT=Path(__file__).resolve().parents[5]
sys.path.insert(0,str(ROOT))
import access_plan as planning
from inspect_access import inspect
from util.command.run import load_console
from util.lib.python.perf import board

MODES={'matrix':('compiler-auto-vec','rvv'),'plane':('compiler-auto-vec','current','field-wise'),'sphere':('compiler-auto-vec','segment','field-wise')}
PROGRAM={'matrix':'bench_access_matrix','plane':'bench_access_plane','sphere':'bench_access_sphere'}


def hash_file(path):
    return sha256(Path(path).read_bytes()).hexdigest()


def save(path,value):
    path=Path(path)
    path.parent.mkdir(parents=True,exist_ok=True)
    path.write_text(json.dumps(value,indent=2,ensure_ascii=False,allow_nan=False)+'\n')


def read(path):
    return json.loads(Path(path).read_text())


def fnv(data):
    value=14695981039346656037
    for byte in data:
        value=((value^byte)*1099511628211)&((1<<64)-1)
    return value


def trace_info(path):
    raw=Path(path).read_bytes()
    magic,n,m,q,k=struct.unpack_from('<8sIIII',raw)
    if magic!=b'XYZKNN1\0' or q*k!=m or len(raw)!=24+12*n+4*m+4*q:
        raise ValueError('invalid trace file')
    ids=np.frombuffer(raw,dtype='<u4',count=m,offset=24+12*n)
    queries=np.frombuffer(raw,dtype='<u4',count=q,offset=24+12*n+4*m)
    if not n or not m or np.any(ids>=n) or np.any(queries>=n):
        raise ValueError('invalid trace IDs')
    return dict(file=str(Path(path).resolve()),sha256=sha256(raw).hexdigest(),cloud_points=n,
                points=m,queries=q,k=k,unique_ids=int(np.unique(ids).size),
                repeated_occurrences=int(m-np.unique(ids).size),index_sha256=sha256(ids.tobytes()).hexdigest(),
                query_sha256=sha256(queries.tobytes()).hexdigest())


def plan(args):
    trace=trace_info(args.trace) if args.trace else None
    groups=planning.matrix(trace,args.include_indexed) if args.kind=='matrix' else (planning.plane() if args.kind=='plane' else planning.sphere())
    data=dict(kind=args.kind,groups=groups,counts=planning.sample_counts(groups))
    if trace: data['trace']=trace
    save(args.output,data)
    print('Planned samples:',data['counts'])


def qemu(args,elf,argv,*,log=None):
    cmd=[args.qemu,'-L',args.sysroot,'-cpu',args.qemu_cpu,'-E','PCL_WORKBENCH_QEMU=1']
    if args.library: cmd+=['-E',f'LD_LIBRARY_PATH={Path(args.library).parent}']
    if args.trace: cmd+=['-E',f'PCL_POINT_ACCESS_TRACE={Path(args.trace).resolve()}']
    cmd+=[str(elf),*map(str,argv)]
    if log is None: return subprocess.check_output(cmd)
    with Path(log).open('w') as f:
        f.write(shlex.join(cmd)+'\n');f.flush()
        subprocess.run(cmd,stdout=f,stderr=subprocess.STDOUT,check=True)


def prepare(args):
    p=read(args.plan)
    planning.validate_plan(p,args.kind)
    root=Path(args.binary_root).resolve()
    prog=PROGRAM[args.kind]
    binaries={'compiler-auto-vec':root/'compiler-auto-vec'/prog}
    if args.kind=='matrix': binaries['rvv']=root/'rvv'/prog
    else:
        if not args.fields_binary or not args.fields_source or not args.library:
            raise ValueError('complete count needs isolated field-wise ELF/source and libpcl_common')
        binaries['current' if args.kind=='plane' else 'segment']=root/'rvv'/prog
        binaries['field-wise']=Path(args.fields_binary).resolve()
    if tuple(binaries)!=MODES[args.kind]: raise ValueError('bad modes')
    out=Path(args.prepared).resolve()
    evidence=out.parent/(out.stem+'-evidence')
    evidence.mkdir(parents=True,exist_ok=True)
    inputs=evidence/'inputs';inputs.mkdir(exist_ok=True)
    build={}
    for mode,elf in binaries.items():
        if not elf.is_file(): raise FileNotFoundError(elf)
        source=Path(args.fields_source if mode=='field-wise' else args.pcl).resolve()
        deps=elf.parent/'obj'/f'{prog}.o.d'
        command=elf.parent/'obj'/f'{prog}.o.command'
        dep_text=deps.read_text()
        cmdtext=command.read_text()
        command_args=shlex.split(cmdtext)
        compile_dir=Path(command_args[1]) if command_args[0]=='cd' else ROOT
        # GCC records the actual -I spelling, including relative components.
        # Compare canonical dependency paths, never just header basenames.
        dependencies={(compile_dir/Path(word.rstrip(':'))).resolve()
                      for word in shlex.split(dep_text.replace('\\\n',' '))}
        expected=source/'common/include/pcl/point_types.h'
        if expected not in dependencies: raise RuntimeError(f'wrong point_types origin: {elf}')
        if mode!='compiler-auto-vec':
            if source/'common/include/pcl/impl/rvv_point_load.hpp' not in dependencies:
                raise RuntimeError(f'wrong RVV load source: {elf}')
        if args.kind in ('plane','sphere'):
            want=source/f'sample_consensus/include/pcl/sample_consensus/impl/sac_model_{args.kind}.hpp'
            if want not in dependencies: raise RuntimeError(f'wrong PCL public count implementation: {elf}')
        if ('-D__RVV10__' in cmdtext)!=(mode!='compiler-auto-vec'):
            raise RuntimeError('incorrect RVV macro')
        (evidence/f'{mode}.command').write_text(cmdtext)
        (evidence/f'{mode}.d').write_text(dep_text)
        qemu(args,elf,['--check'],log=evidence/f'check-{mode}.log')
        log=(evidence/f'check-{mode}.log').read_text()
        checked=sum(line.startswith('CHECK ') for line in log.splitlines())
        expected_count = {'plane':47,'sphere':50}.get(args.kind,641 if mode=='compiler-auto-vec' else 1505)
        if checked!=expected_count: raise RuntimeError(f'expected {expected_count} QEMU checks, got {checked}')
        rows=inspect(args.kind,args.objdump,elf,'compiler-auto-vec' if mode=='compiler-auto-vec' else 'rvv',
                     evidence/f'asm-{mode}',mode=='field-wise')
        save(evidence/f'asm-{mode}.json',rows)
        rev=subprocess.run(['git','-C',str(source),'rev-parse','HEAD'],capture_output=True,text=True)
        revision=rev.stdout.strip() if rev.returncode==0 else 'unversioned'
        compiler=command_args[command_args.index('&&')+1]
        relevant=[source/'common/include/pcl/point_types.h',source/'common/include/pcl/impl/rvv_point_load.hpp',
                  source/'common/include/pcl/rvv_point_traits.h']
        if args.kind in ('plane','sphere'):
            relevant.append(source/f'sample_consensus/include/pcl/sample_consensus/impl/sac_model_{args.kind}.hpp')
        build[mode]=dict(file=str(elf),sha256=hash_file(elf),checked=checked,
                         pcl_source=str(source),pcl_revision=revision,
                         source_hashes={str(f.relative_to(source)):hash_file(f) for f in relevant},
                         compiler=subprocess.check_output([compiler,'--version'],text=True).splitlines()[0],
                         flags=[arg for arg in command_args if arg.startswith(('-O','-march=','-mabi=','-mrvv-','-D__RVV10__','-U__RVV10__'))],
                         assembly=str(evidence/f'asm-{mode}.json'))
        print(f'checked {mode}: {checked} cases, {len(rows)} assembly bodies',flush=True)
    layouts={}
    if args.kind=='matrix':
        for mode,elf in binaries.items():
            rows=[json.loads(line) for line in qemu(args,elf,['--layout']).splitlines()]
            actual={r['workload']:r for r in rows}
            if layouts and layouts!=actual: raise RuntimeError('layout differs across modes')
            layouts=actual
        save(evidence/'layouts.json',layouts)
    prior=read(args.prior_manifest)['orders'] if args.prior_manifest else {}
    sequences={}
    for g in p['groups']:
        m=g['points']
        for c in g['cases']:
            access,n=c['access'],c['cloud_points']
            key=f'{access}-{n}-{m}'
            if key not in sequences:
                expected=None
                for mode,elf in binaries.items():
                    raw=qemu(args,elf,['--indices',access,n,m])
                    if expected is not None and raw!=expected:
                        raise RuntimeError(f'actual ID sequence differs: {key}/{mode}')
                    expected=raw
                ids=np.frombuffer(expected,dtype='<u4')
                if len(ids)!=m or np.any(ids>=n): raise RuntimeError(f'invalid IDs {key}')
                digest=fnv(expected)
                if access in ('direct','identity') and not np.array_equal(ids,np.arange(m,dtype='<u4')):
                    raise RuntimeError('invalid identity sequence')
                if access in ('stride16','odd'):
                    want=np.arange(m,dtype='<u4')*(16 if access=='stride16' else 2)+(access=='odd')
                    if not np.array_equal(ids,want): raise RuntimeError('invalid strided list')
                unique=int(np.unique(ids).size)
                if access!='neighbors' and unique!=m:
                    raise RuntimeError('unexpected duplicate in synthetic workload')
                path=inputs/(key+'.u32le')
                path.write_bytes(expected)
                info=dict(file=str(path),sha256=sha256(expected).hexdigest(),index_digest=digest,
                          unique=unique,repeated=m-unique,first_16=ids[:16].tolist(),
                          min_id=int(ids.min()),max_id=int(ids.max()),record_span=int(ids.max())-int(ids.min())+1,
                          prior_matches=False,offset_digests={})
                oldorder='ascending' if access in ('direct','identity') else access
                entry=prior.get(oldorder,{}).get(str(m)) if n==m else None
                if entry:
                    old_path=Path(args.prior_manifest).resolve().parent.parent/entry['file']
                    if info['sha256']!=entry['sha256'] or digest!=entry['index_digest'] or (
                            not old_path.is_file() or old_path.read_bytes()!=expected):
                        raise RuntimeError('first-round input sequence mismatch')
                    info['prior_matches']=True
                if access=='neighbors':
                    if not p.get('trace') or info['sha256']!=p['trace']['index_sha256']:
                        raise RuntimeError('neighbor replay differs from capture')
                    for meth in c['methods']:
                        qemu(args,binaries[planning.executable(args.kind,meth)],
                             ['--check-case',planning.token(g,c,meth),m],
                             log=evidence/f'real-check-{meth}.log')
                if args.kind=='plane': info['expected_inliers']=int(np.count_nonzero(ids%5<3))
                sequences[key]=info
            info=sequences[key]
            if args.kind=='sphere':
                for method in c['methods']:
                    log=evidence/f"{g['group']}-{method}.log"
                    qemu(args,binaries[planning.executable(args.kind,method)],
                         ['--check-case',planning.token(g,c,method),m],log=log)
                    match=re.search(r'inliers=(\d+) index_digest=(\d+)',log.read_text())
                    if not match or int(match[2])!=info['index_digest']:
                        raise RuntimeError('sphere actual sequence/count check missing')
                    count=int(match[1])
                    if info.setdefault('expected_inliers',count)!=count:
                        raise RuntimeError('sphere reference count differs across methods/types')
            if args.kind=='matrix' and access!='direct':
                ids=np.fromfile(info['file'],dtype='<u4')
                for size in (c['point_bytes'],c['normal_bytes']):
                    if size and str(size) not in info['offset_digests']:
                        info['offset_digests'][str(size)]=fnv((ids*size).astype('<u4').tobytes())
    if p.get('trace'):
        trace=trace_info(args.trace)
        if trace!=p['trace']: raise RuntimeError('trace changed after plan')
        raw=Path(args.trace).read_bytes()
        start=24+12*trace['cloud_points']+4*trace['points']
        (inputs/'neighbor-query-ids.u32le').write_bytes(raw[start:])
    data=dict(kind=args.kind,plan=p,plan_sha256=hash_file(args.plan),prepared_utc=time.strftime('%FT%TZ',time.gmtime()),
              binaries=build,sequences=sequences,layouts=layouts)
    if args.library: data['library']=dict(file=str(Path(args.library).resolve()),name=Path(args.library).name,sha256=hash_file(args.library))
    if args.trace: data['trace']=trace_info(args.trace)
    save(out,data)
    print(f'prepared {len(sequences)} actual sequences; {sum(v["prior_matches"] for v in sequences.values())} match prior raw IDs',flush=True)


def validate_repeat(parent, plan):
    original=planning.validate_plan(parent['plan'],parent['kind'])
    groups=planning.validate_plan(plan,parent['kind'])
    for g in groups:
        if g['part']!='repeat': raise ValueError('invalid repeat group')
        for c in g['cases']:
            matches=[x for a in original if a['points']==g['points'] for x in a['cases']
                     if all(c[k]==x[k] for k in ('workload','access','cloud_points','methods','point_bytes','normal_bytes','output_fields'))]
            if not matches or c['category']!='repeat' or key(g,c) not in parent['sequences']:
                raise ValueError('repeat must use a previously verified exact input and methods')


def prepare_repeat(args):
    parent=read(args.parent)
    plan=read(args.plan)
    validate_repeat(parent,plan)
    data=dict(parent,plan=plan,plan_sha256=hash_file(args.plan),parent_prepared_sha256=hash_file(args.parent))
    save(args.prepared,data)
    print('Repeat samples:',planning.sample_counts(plan['groups']))


def selected_groups(prepared,part):
    groups=planning.validate_plan(prepared['plan'],prepared['kind'])
    result=[g for g in groups if part=='all' or g['part']==part]
    if not result: raise ValueError('selected part has no groups')
    return result


def key(g,c):
    return f"{c['access']}-{c['cloud_points']}-{g['points']}"


def validate_sample(row,kind,g,c,number,method,seq):
    expected=dict(benchmark=PROGRAM[kind].removeprefix('bench_'),group=g['group'],
                  workload=c['workload'],access=c['access'],method=method,cloud_points=c['cloud_points'],
                  points=g['points'],round=number,iterations=g['iterations'],warmup=g['warmup'],
                  point_bytes=c['point_bytes'],normal_bytes=c['normal_bytes'],output_fields=c['output_fields'],
                  index_digest=seq['index_digest'])
    if kind=='matrix':
        expected['offset_digest']=0 if c['access']=='direct' else seq['offset_digests'][str(c['point_bytes'])]
        expected['normal_offset_digest']=0 if c['access']=='direct' or not c['normal_bytes'] else seq['offset_digests'][str(c['normal_bytes'])]
    else:
        expected['inliers']=seq['expected_inliers'];expected['expected_inliers']=seq['expected_inliers']
    for field,value in expected.items():
        if type(row.get(field)) is not type(value) or row[field]!=value:
            raise ValueError(f'{field}: expected {value!r}, received {row.get(field)!r}')
    if type(row.get('total_ns')) is not int or not 0<row['total_ns']<2**64:
        raise ValueError('invalid total_ns')


def idle(target,log):
    cmd=['ssh','-T','-o','BatchMode=yes','-o','ConnectTimeout=8','-o','StrictHostKeyChecking=yes','--',target]
    remote="date -u; uptime; ps -eo pid,psr,pcpu,etime,comm,args --sort=-pcpu | head -25; echo BENCH_PROCESSES; ps -eo pid,comm,args | awk '$2 ~ /^(compiler-auto-v|rvv|current|field-wise|segment|bench_)/ {print}'"
    for _ in range(30):
        output=subprocess.check_output([*cmd,remote],text=True,timeout=25)
        with log.open('a') as f: f.write(output+'\n')
        if not output.split('BENCH_PROCESSES\n',1)[-1].strip(): return
        print('Board benchmark process still present; waiting',flush=True);time.sleep(10)
    raise RuntimeError('board remains occupied')


def collect(args):
    prepared=read(args.prepared);kind=prepared['kind']
    groups=selected_groups(prepared,args.part)
    if not re.fullmatch(r'[A-Za-z0-9][A-Za-z0-9_.-]{0,95}',args.run_id): raise ValueError('invalid run ID')
    run=Path(args.run).resolve()
    run.mkdir(parents=True,exist_ok=False)
    data=dict(run_id=args.run_id,topic='common/rvv-point-kernel',topic_version='pcl',kind=kind,
              status='waiting',part=args.part,prepared=str(Path(args.prepared).resolve()),
              prepared_sha256=hash_file(args.prepared),groups=groups,counts=planning.sample_counts(groups),
              request_count=sum(planning.sample_counts(groups).values()))
    save(run/'context.json',data)
    artifacts={}
    modes=MODES[kind]
    for mode in modes:
        src=prepared['binaries'][mode]
        path=Path(src['file'])
        if hash_file(path)!=src['sha256']: raise RuntimeError('ELF changed since QEMU check')
        artifacts[mode]=path.read_bytes()
    if prepared.get('library'):
        info=prepared['library'];path=Path(info['file'])
        if hash_file(path)!=info['sha256']: raise RuntimeError('library changed')
        artifacts['lib/'+info['name']]=path.read_bytes()
    if any(c['access']=='neighbors' for g in groups for c in g['cases']):
        info=prepared['trace'];path=Path(info['file'])
        if hash_file(path)!=info['sha256']: raise RuntimeError('trace changed')
        artifacts['data/trace.bin']=path.read_bytes()
    lengths={n:len(v) for n,v in artifacts.items()}
    hashes={n:sha256(v).hexdigest() for n,v in artifacts.items()}
    console=load_console()
    done=0
    Path(args.lock).parent.mkdir(parents=True,exist_ok=True)
    try:
        with Path(args.lock).open('a') as lock:
            print('waiting for common Jupiter lock',flush=True)
            waited=time.monotonic()
            fcntl.flock(lock,fcntl.LOCK_EX)
            data['lock_wait_s']=time.monotonic()-waited
            data['lock_acquired_utc']=time.strftime('%FT%TZ',time.gmtime())
            print('acquired lock',data['lock_acquired_utc'],flush=True)
            idle(args.target,run/'occupancy-before.txt')
            probe=board.check_board(console,args.target,args.cpu)
            data['status']='collecting'; data['probe']=probe;data['artifact_sha256']=hashes
            save(run/'context.json',data)
            begun=time.monotonic()
            with board._signals(), (run/'board.log').open('xb') as log, (run/'sample.jsonl').open('xb') as samples:
                board._log(log,'probe '+json.dumps(probe))
                study=kind!='matrix' or 'data/trace.bin' in artifacts
                request=['collect-study' if study else 'collect',str(args.cpu),json.dumps(lengths)]
                if study: request.append(json.dumps(modes))
                with board._session(args.target,request,log) as (host,process):
                    host.settimeout(board.DEPLOY_TIMEOUT)
                    for artifact in artifacts.values(): host.sendall(artifact)
                    ready=json.loads(board._line(host))
                    hardware=ready['ready']
                    for field in ('model','arch','kernel','cpu','isa','boot_id','runtime'):
                        if hardware[field]!=probe[field]: raise RuntimeError('board identity changed')
                    if hardware['vlen_bits']!=256 or ready['sha256']!=hashes:
                        raise RuntimeError('wrong VLEN or deployment hash')
                    data['board']=hardware;data['deployment']=ready['deployment']
                    save(run/'context.json',data)
                    board._log(log,'ready '+json.dumps(ready))
                    host.settimeout(board.SAMPLE_TIMEOUT)
                    for g in groups:
                        for c,number,method in planning.sample_plan(g):
                            mode=planning.executable(kind,method)
                            token=planning.token(g,c,method)
                            request=f"{mode} {token} {g['points']} {g['iterations']} {number} {g['warmup']}"
                            board._log(log,f'{done+1}/{data["request_count"]} {request}')
                            host.sendall((request+'\n').encode('ascii'))
                            raw=board._line(host)
                            row=json.loads(raw)
                            validate_sample(row,kind,g,c,number,method,prepared['sequences'][key(g,c)])
                            samples.write(raw);samples.flush();done+=1
                        print(f"{done}/{data['request_count']} {g['group']}",flush=True)
                    host.settimeout(board.PROBE_TIMEOUT)
                    host.sendall(b'finish\n')
                    data['board']['environment_end']=json.loads(board._line(host))['environment_end']
                    board._completed(host,process)
            data['collection_seconds']=time.monotonic()-begun
            data['accepted_samples']=done
            idle(args.target,run/'occupancy-after.txt')
            data['lock_released_utc']=time.strftime('%FT%TZ',time.gmtime())
        if done!=data['request_count']: raise RuntimeError('incomplete accepted samples')
        data['status']='complete'
        save(run/'context.json',data)
        report(run)
        print(f'complete: {done} samples, {data["collection_seconds"]:.1f}s physical-board session')
    except (Exception,KeyboardInterrupt) as e:
        data.update(status='failed',error=str(e),accepted_samples=done)
        save(run/'context.json',data)
        raise


def ratio(values):
    return dict(median=median(values),min=min(values),max=max(values),wins=sum(x>1 for x in values),
                losses=sum(x<1 for x in values),ties=sum(x==1 for x in values),round_values=values)


def rows_for(run,prepared_override=None,validated_samples=None):
    context=read(run/'context.json')
    if context['status']!='complete': raise RuntimeError('selected run is incomplete')
    prepared_file=prepared_override or context['prepared']
    if hash_file(prepared_file)!=context['prepared_sha256']:
        raise RuntimeError('prepared manifest changed')
    prepared=read(prepared_file)
    if (context['topic']!='common/rvv-point-kernel' or context['topic_version']!='pcl'
            or context['kind']!=prepared['kind']):
        raise RuntimeError('run source does not match prepared manifest')
    groups=selected_groups(prepared,context['part'])
    if context['groups']!=groups:
        raise RuntimeError('run groups differ from the prepared selection plan')
    sequence_keys = {key(group, case) for group in groups for case in group['cases']}
    for name in sequence_keys:
        sequence = prepared['sequences'][name]
        if hash_file(sequence['file']) != sequence['sha256']:
            raise RuntimeError(f'saved actual ID sequence differs from manifest: {name}')
    counts=planning.sample_counts(groups)
    expected_count=sum(counts.values())
    if (context['counts']!=counts or context['request_count']!=expected_count
            or context['accepted_samples']!=expected_count):
        raise RuntimeError('run sample counts differ from the prepared plan')
    if context['board']['vlen_bits']!=256 or context['board']['cpu']!=context['probe']['cpu']:
        raise RuntimeError('board VLEN or intended affinity differs')
    artifacts={m:v['sha256'] for m,v in prepared['binaries'].items()}
    if prepared.get('library'):
        info=prepared['library'];artifacts['lib/'+info['name']]=info['sha256']
    if any(c['access']=='neighbors' for g in context['groups'] for c in g['cases']):
        artifacts['data/trace.bin']=prepared['trace']['sha256']
    if context['artifact_sha256']!=artifacts:
        raise RuntimeError('saved deployment hashes differ')
    rows=[json.loads(line) for line in (run/'sample.jsonl').read_text().splitlines()]
    if len(rows)!=expected_count:
        raise RuntimeError(f'raw sample count differs: expected {expected_count}, got {len(rows)}')
    index=0;raw_groups=[]
    for g in groups:
        times={}
        for c,number,method in planning.sample_plan(g):
            row=rows[index]; index+=1
            validate_sample(row,context['kind'],g,c,number,method,prepared['sequences'][key(g,c)])
            if validated_samples is not None:
                validated_samples.append(dict(run_id=context['run_id'], category=c['category'],
                                              prepared_key=key(g,c), correctness='passed', **row))
            times[c['access'],c['cloud_points'],method,number]=row['total_ns']
        raw_groups.append((g,times))
    return context,prepared,raw_groups


def summarize_run(run,prepared_override=None,validated_samples=None):
    context,prepared,raw_groups=rows_for(run,prepared_override,validated_samples)
    output=[];cross=[]
    for g,times in raw_groups:
        numbers=range(1,g['rounds']+1)
        for c in g['cases']:
            def t(method,r):
                return times[c['access'],c['cloud_points'],method,r]
            methods=c['methods']
            lat={m:median(t(m,r)/g['iterations']/g['points'] for r in numbers) for m in methods}
            bounds={m:[min(t(m,r)/g['iterations']/g['points'] for r in numbers),
                       max(t(m,r)/g['iterations']/g['points'] for r in numbers)] for m in methods}
            baseline=methods[0]
            speedups={m:ratio([t(baseline,r)/t(m,r) for r in numbers]) for m in methods[1:]}
            if context['kind']=='plane': comparisons=[('field-wise','current')]
            elif len(methods)==5: comparisons=[('fields-fields','segment-segment'),('fields-fields','segment-fields'),
                 ('fields-fields','fields-segment'),('segment-fields','segment-segment'),('fields-segment','segment-segment')]
            else: comparisons=[('field-wise','segment')]
            paired={a+'/'+b:ratio([t(a,r)/t(b,r) for r in numbers]) for a,b in comparisons}
            output.append(dict(group=g['group'],part=g['part'],points=g['points'],rounds=g['rounds'],
                               iterations=g['iterations'],warmup=g['warmup'],**c,
                               ns_per_point=lat,ns_per_point_bounds=bounds,paired=paired,
                               speedups=speedups,run_id=context['run_id'],sequence=prepared['sequences'][key(g,c)]))
        # Only compare conditions measured in the same joint round.
        cases=g['cases']
        for i,a in enumerate(cases):
            for b in cases[i+1:]:
                for method in a['methods']:
                    if method not in b['methods']: continue
                    values=[times[a['access'],a['cloud_points'],method,r]/times[b['access'],b['cloud_points'],method,r] for r in numbers]
                    cross.append(dict(group=g['group'],workload=a['workload'],points=g['points'],
                                      numerator_access=a['access'],numerator_cloud=a['cloud_points'],
                                      denominator_access=b['access'],denominator_cloud=b['cloud_points'],method=method,
                                      rounds=g['rounds'],ratio=ratio(values),run_id=context['run_id']))
    return dict(run_id=context['run_id'],kind=context['kind'],counts=context['counts'],cases=output,cross=cross)


def report(run,prepared_override=None):
    run=Path(run)
    summary=summarize_run(run,prepared_override)
    saved=run/'summary.json'
    if saved.exists() and read(saved)!=summary: raise RuntimeError('saved summary differs from raw samples')
    save(saved,summary)
    with (run/'report.tsv').open('w') as f:
        f.write('workload\taccess\tcloud_points\tpoints\trounds\tcomparison\tmedian\tmin\tmax\twins\tlosses\tmedian_ns_per_point\n')
        for c in summary['cases']:
            for name,r in c['paired'].items():
                f.write(f"{c['workload']}\t{c['access']}\t{c['cloud_points']}\t{c['points']}\t{c['rounds']}\t{name}\t{r['median']:.9g}\t{r['min']:.9g}\t{r['max']:.9g}\t{r['wins']}\t{r['losses']}\t{json.dumps(c['ns_per_point'])}\n")
    print('recomputed',len(summary['cases']),'cases',summary['counts'])
    return summary


def plot(run,prepared_override=None):
    if os.environ.get('PUBLISH_REPORT')!='0': raise ValueError('use PUBLISH_REPORT=0')
    from access_results import plots
    run=Path(run);summary=report(run,prepared_override)
    plots(run/'plot',summary['cases'],summary['cross'])

def main():
    parser=argparse.ArgumentParser(description=__doc__)
    sub=parser.add_subparsers(dest='action',required=True)
    p=sub.add_parser('plan');p.add_argument('--kind',choices=MODES,required=True)
    p.add_argument('--output',type=Path,required=True);p.add_argument('--trace',type=Path)
    p.add_argument('--include-indexed',action='store_true')
    p=sub.add_parser('prepare');p.add_argument('--kind',choices=MODES,required=True)
    for k in ('plan','binary-root','prepared','pcl'):
        p.add_argument('--'+k,type=Path,required=True)
    for k in ('fields-binary','fields-source','library','trace','prior-manifest'):
        p.add_argument('--'+k,type=Path)
    for k in ('qemu','sysroot','qemu-cpu','nm','objdump'):
        p.add_argument('--'+k,required=True)
    p=sub.add_parser('prepare-repeat')
    for k in ('parent','plan','prepared'):
        p.add_argument('--'+k,type=Path,required=True)
    p=sub.add_parser('collect');p.add_argument('--prepared',type=Path,required=True)
    p.add_argument('--part',default='all');p.add_argument('--run',type=Path,required=True)
    p.add_argument('--run-id',required=True);p.add_argument('--target',required=True)
    p.add_argument('--cpu',type=int,required=True);p.add_argument('--lock',type=Path,required=True)
    for action in ('report','plot'):
        p=sub.add_parser(action);p.add_argument('--run',type=Path,required=True);p.add_argument('--prepared',type=Path)
    args=parser.parse_args()
    if args.action=='plan': plan(args)
    elif args.action=='prepare': prepare(args)
    elif args.action=='prepare-repeat': prepare_repeat(args)
    elif args.action=='collect': collect(args)
    elif args.action=='report': report(args.run,args.prepared)
    else: plot(args.run,args.prepared)


if __name__=='__main__': main()

# 文件说明：doc/mirror/topic/common/rvv-point-kernel/perf/util/access_experiment.py.md
