"""Inspect actual point-access ELF hot functions and count load/store instructions."""
import argparse
import json
from pathlib import Path
from fractions import Fraction
import re
import subprocess

HEAD=re.compile(r'^([0-9a-f]+) <(.+)>:\s*$',re.M)
LINE=re.compile(r'^\s*([0-9a-f]+):\s+([0-9a-f]+)\s+([\w.]+)(?:\s+([^\n]+))?',re.M)
KERNEL=re.compile(r'access_kernel<pcl::(\w+), \(point_access::Fields\)(\d+), (true|false)(?:, (true|false), (true|false))?>\(')


def blocks(objdump,elf):
    raw=subprocess.check_output([objdump,'-d','-C',str(elf)],text=True)
    heads=list(HEAD.finditer(raw))
    return [(m[2],raw[m.start():heads[i+1].start() if i+1<len(heads) else len(raw)])
            for i,m in enumerate(heads)]


def instructions(body):
    return [(op,args or '',insn) for addr,insn,op,args in LINE.findall(body)]


def details(name,body):
    ins=instructions(body)
    ops=[op for op,args,code in ins]
    active=None; effective=[]
    for op,args,_ in ins:
        if op.startswith('vset'):
            vtype=re.search(r'e(\d+),(mf?[1248])',args)
            if vtype:
                sew=int(vtype[1]);mul=vtype[2]
                active=Fraction(1,int(mul[2:])) if mul.startswith('mf') else Fraction(int(mul[1:]))
                active=active*32/sew
        if op in ('vluxei32.v','vluxseg3ei32.v','vlse32.v','vlsseg3e32.v','vle32.v','vse32.v'):
            effective.append(None if active is None else str(active))
    return dict(symbol=name,instructions=len(ins),effective_f32_groups=effective,indexed_fields=ops.count('vluxei32.v'),
        indexed_segments=ops.count('vluxseg3ei32.v'),strided_fields=ops.count('vlse32.v'),
        strided_segments=ops.count('vlsseg3e32.v'),vector_stores=ops.count('vse32.v'),
        offset_loads=ops.count('vle32.v'),
        stack=[op+' '+args for op,args,_ in ins if re.search(r'\(sp\)|\bsp,|,sp\b',args)],
        whole_register_transfers=[op+' '+args for op,args,_ in ins if re.fullmatch(r'v[ls][1248]r(?:e\d+)?\.v',op)],
        vector_ops=[op+' '+args for op,args,_ in ins if op.startswith('v')],
        opcode_sequence=' '.join(code for op,args,code in ins))


def matrix(objdump,elf,mode,out):
    rows=[]
    for name,body in blocks(objdump,elf):
        match=KERNEL.search(name)
        if not match and name not in ('gap_direct','gap_indexed'): continue
        info=details(name,body)
        if match:
            point,fields,indexed,xseg,nseg=match.groups()
            fields=int(fields);idx=indexed=='true'
            normals=fields in (2,3,4);extras=fields in (1,3,4)
            outputs=3+3*normals+extras
            if mode=='rvv':
                sx=xseg=='true';sn=nseg=='true'
                segments=int(sx)+int(normals and sn)
                single=3*(not sx)+3*int(normals and not sn)+int(extras)
                expected=(single,segments,0,0) if idx else (0,0,single,segments)
                actual=tuple(info[k] for k in ('indexed_fields','indexed_segments','strided_fields','strided_segments'))
                if actual!=expected or info['vector_stores']!=outputs or any(v!='2' for v in info['effective_f32_groups']):
                    raise RuntimeError(f'wrong RVV access {name}: {actual}, expected {expected}')
                if idx and info['offset_loads']<(2 if fields==4 else 1):
                    raise RuntimeError(f'indexed path missing offset loads: {name}')
                if not idx and info['offset_loads']:
                    raise RuntimeError(f'direct path has offset loads: {name}')
                method=('segment' if sx else 'field-wise') if not normals else (
                    ('segment' if sx else 'fields')+'-'+('segment' if sn else 'fields'))
            else:
                method='compiler-auto-vec'
            workload={0:point,1:'xyzi-intensity',2:'point-normal',3:'point-normal-curvature',4:'split-normal-curvature'}[fields]
            info.update(workload=workload,access='indexed' if idx else 'direct',method=method,output_fields=outputs)
            file=f'{mode}-{workload}-{info["access"]}-{method}.asm'
        else:
            if mode!='rvv' or info['indexed_segments'] or info['strided_segments'] or (
                info['indexed_fields']!=3 if name=='gap_indexed' else info['strided_fields']!=3):
                raise RuntimeError('gapped layout does not fall back to field loads')
            info.update(workload='gapped',access=name,method='layout',output_fields=3)
            file=f'{mode}-{name}.asm'
        (out/file).write_text(body)
        info['file']=file
        rows.append(info)
    expected=22 if mode=='compiler-auto-vec' else 58
    if len(rows)!=expected: raise RuntimeError(f'{mode}: expected {expected} actual hotspot bodies, got {len(rows)}')
    return rows


def counting(kind,objdump,elf,mode,fields,out):
    rows=[]
    for name,body in blocks(objdump,elf):
        if not ('countWithinDistance' in name or name=='plane_count_call' or 'sphere_public_call' in name): continue
        info=details(name,body)
        if not info['instructions']: continue
        file=f'{mode}-{kind}-{len(rows)}.asm'
        (out/file).write_text(body)
        info['file']=file
        rows.append(info)
    if not rows: raise RuntimeError('missing public plane count functions')
    if mode=='rvv':
        hot=[r for r in rows if r['indexed_fields'] or r['indexed_segments']]
        expected_bodies=1 if kind=='plane' else 2
        sites=2 if kind=='plane' else 1
        if len(hot)!=expected_bodies: raise RuntimeError(f'expected {expected_bodies} vector gather bodies, found {len(hot)}')
        for r in hot:
            if (r['indexed_fields'],r['indexed_segments'])!=((3*sites,0) if fields else (0,sites)):
                raise RuntimeError('wrong complete count gather implementation')
            if (kind=='plane' and not r['strided_segments']) or not any('e32,m2' in op for op in r['vector_ops']) or not any('vcpop.m' in op for op in r['vector_ops']):
                raise RuntimeError('missing identity strided path or mask count')
    return rows


def inspect(kind,objdump,elf,mode,out,fields=False):
    out.mkdir(parents=True,exist_ok=True)
    return matrix(objdump,elf,mode,out) if kind=='matrix' else counting(kind,objdump,elf,mode,fields,out)


def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--nm',default='') # source commands record the symbol tool too
    p.add_argument('--objdump',required=True)
    p.add_argument('--kind',choices=('matrix','plane','sphere'),required=True)
    p.add_argument('--ordinary',type=Path,required=True)
    p.add_argument('--rvv',type=Path,required=True)
    p.add_argument('--plane-fields',type=int,default=0)
    p.add_argument('--out',type=Path,required=True)
    a=p.parse_args()
    data={mode:inspect(a.kind,a.objdump,elf,mode,a.out,bool(a.plane_fields))
          for mode,elf in (('compiler-auto-vec',a.ordinary),('rvv',a.rvv))}
    (a.out/'summary.json').write_text(json.dumps(data,indent=2)+'\n')
    print('verified hotspots',[(m,len(rows)) for m,rows in data.items()])


if __name__=='__main__': main()

# 文件说明：doc/mirror/topic/common/rvv-point-kernel/perf/util/inspect_access.py.md
