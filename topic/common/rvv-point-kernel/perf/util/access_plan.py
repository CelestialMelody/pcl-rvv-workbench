"""Frozen point-access sampling matrix. Used by access_experiment.py.

The direct 105 groups count each direct traversal once, including at the
nine cross-over points. N/M reuses the two PointXYZI 65536 indexed cases.
"""
from math import gcd

POINTS={'PointXYZ':16,'PointXYZI':32,'PointXYZRGB':32,'PointXYZRGBA':32,
        'PointNormal':48,'PointXYZRGBNormal':48,'PointXYZINormal':48}
SIZES=tuple(2**n for n in (*range(4,13),*range(15,21)))
REPRESENTATIVES=('PointXYZ','PointXYZI','PointXYZRGBNormal')
CROSS_SIZES=(4096,65536,1048576)
METHODS=('compiler-auto-vec','field-wise','segment')
NORMAL_METHODS=('compiler-auto-vec','fields-fields','segment-fields','fields-segment','segment-segment')
PLANE_METHODS=('compiler-auto-vec','current','field-wise')
ORDERS=('direct','identity','shuffled')
MULTI={'xyzi-intensity':(32,0,4,METHODS),'point-normal':(48,0,6,NORMAL_METHODS),
       'point-normal-curvature':(48,0,7,NORMAL_METHODS),
       'split-normal-curvature':(16,32,7,NORMAL_METHODS)}


def case(workload,access,cloud,category,methods=METHODS,point_bytes=None,normal_bytes=0,outputs=3):
    if point_bytes is None: point_bytes=POINTS[workload]
    return dict(workload=workload,access=access,cloud_points=cloud,category=category,
                methods=list(methods),point_bytes=point_bytes,normal_bytes=normal_bytes,
                output_fields=outputs)


def group(name,part,count,iterations,warmup,cases,rounds=6):
    return dict(group=name,part=part,points=count,iterations=iterations,warmup=warmup,
                rounds=rounds,cases=cases)


def direct_schedule(n):
    if n<=128: return 32768,5
    if n<=4096: return 4096,5
    if n<=65536: return 16,5
    return 4,1


def matrix(trace=None,include_indexed=False):
    result=[]
    for point in POINTS:
        for n in SIZES:
            it,warm=direct_schedule(n)
            cases=[case(point,'direct',n,'direct')]
            if point in REPRESENTATIVES and n in CROSS_SIZES:
                cases += [case(point,o,n,'cross-index') for o in ORDERS[1:]]
            if point=='PointXYZI' and n==65536:
                cases += [case(point,o,1048576,'nm') for o in ('identity','shuffled','stride16')]
            result.append(group(f'xyz-{point}-{n}','direct-small' if n<=4096 else 'direct-large',
                                n,it,warm,cases))
    for workload,(b,nb,f,methods) in MULTI.items():
        for n in (4096,65536):
            result.append(group(f'multi-{workload}-{n}','multi',n,512 if n==4096 else 16,5,
                                [case(workload,o,n,'multi',methods,b,nb,f) for o in ORDERS]))
    if trace:
        n,m=trace['cloud_points'],trace['points']
        result.append(group('neighbors-milk','real',m,16,5,[case('PointXYZ','neighbors',n,'real')]))
    if include_indexed:
        for point in POINTS:
            for n in SIZES:
                # Formal replay of the original two index orders; independent run IDs.
                it,warm=(4096,5) if n<=4096 else (4,1)
                result.append(group(f'indexed-{point}-{n}','indexed',n,it,warm,
                                    [case(point,o,n,'indexed') for o in ORDERS[1:]]))
    return result


def plane():
    def pcase(access,n,category):
        return case('plane-PointXYZI',access,n,category,PLANE_METHODS,32,0,0)
    return [
        group('plane-nm-65536','plane',65536,16,5,[
            pcase('identity',65536,'plane-nm'),pcase('shuffled',65536,'plane-nm'),
            pcase('identity',1048576,'plane-nm'),pcase('shuffled',1048576,'plane-nm'),
            pcase('stride16',1048576,'plane-nm')]),
        group('plane-odd-65536','plane',65536,16,5,[pcase('odd',131072,'plane-odd')]),
        group('plane-odd-1048576','plane',1048576,4,1,[pcase('odd',2097152,'plane-odd')]),
    ]


def sphere():
    result=[]
    for point,b,scales in (('PointXYZ',16,(65536,1048576)),('PointXYZRGBNormal',48,(1048576,))):
        for n in scales:
            for access in ORDERS[1:]:
                result.append(group(f'sphere-{point}-{access}-{n}','sphere-replay',n,16 if n==65536 else 4,
                                    5 if n==65536 else 1,[case('sphere-'+point,access,n,'sphere-replay',METHODS,b,0,0)],9))
    return result


def validate_plan(plan, kind):
    """Check the structural contract used by preparation, collection and replay."""
    if plan['kind'] != kind or kind not in ('matrix', 'plane', 'sphere'):
        raise ValueError('plan kind mismatch')
    groups = plan['groups']
    if not isinstance(groups, list) or not groups:
        raise ValueError('plan must contain groups')
    names = set()
    for g in groups:
        for field in ('group', 'part'):
            if not isinstance(g[field], str) or not g[field]:
                raise ValueError(f'invalid group {field}')
        if g['group'] in names:
            raise ValueError(f"duplicate planned group {g['group']}")
        names.add(g['group'])
        for field, minimum in (('points', 1), ('rounds', 1), ('iterations', 1), ('warmup', 0)):
            if type(g[field]) is not int or g[field] < minimum:
                raise ValueError(f"invalid {field} in {g['group']}")
        if not isinstance(g['cases'], list) or not g['cases']:
            raise ValueError(f"empty case list in {g['group']}")
        workloads = {c['workload'] for c in g['cases']}
        if len(workloads) != 1:
            raise ValueError('joint comparisons require the same workload')
        identities = set()
        for c in g['cases']:
            identity = (c['access'], c['cloud_points'])
            if identity in identities:
                raise ValueError(f"duplicate case in {g['group']}: {identity}")
            identities.add(identity)
            if not isinstance(c['category'], str) or not c['category']:
                raise ValueError('case category must be named')
            for field, minimum in (('cloud_points', 1), ('point_bytes', 1),
                                   ('normal_bytes', 0), ('output_fields', 0)):
                if type(c[field]) is not int or c[field] < minimum:
                    raise ValueError(f'invalid case {field}')
            wanted = (PLANE_METHODS if kind == 'plane' else
                      MULTI[c['workload']][3] if kind == 'matrix' and c['workload'] in MULTI else METHODS)
            methods = c['methods']
            if (not isinstance(methods, list) or len(methods) != len(wanted)
                    or methods[0] != wanted[0] or set(methods) != set(wanted)):
                raise ValueError(f"invalid method set in {g['group']}")
    if 'counts' in plan and plan['counts'] != sample_counts(groups):
        raise ValueError('plan sample counts do not match groups')
    return groups


def sample_counts(plan):
    counts={}
    for g in plan:
        for c in g['cases']:
            counts[c['category']]=counts.get(c['category'],0)+g['rounds']*len(c['methods'])
    return counts


def sample_plan(g):
    # Rotate all case/method pairs jointly for each round. Cross comparisons
    # therefore share the same round, count, warmup and iteration budget.
    methods=[(c,m) for c in g['cases'] for m in c['methods']]
    step=len(methods)//2
    while gcd(step,len(methods))!=1:
        step+=1
    for number in range(1,g['rounds']+1):
        # A coprime step spreads the six actual starting positions across
        # scenarios and methods; three-method groups rotate each method twice.
        shift=((number-1)*step)%len(methods)
        ordered=methods[shift:]+methods[:shift]
        for c,m in ordered:
            yield c,number,m


def token(g,c,method):
    return f"{g['group']}/{c['workload']}/{c['access']}/{c['cloud_points']}/{method}"


def executable(kind,method):
    if kind=='matrix': return 'compiler-auto-vec' if method==METHODS[0] else 'rvv'
    if kind in ('plane','sphere'): return 'compiler-auto-vec' if method==METHODS[0] else method
    raise ValueError(kind)

# 文件说明：doc/mirror/topic/common/rvv-point-kernel/perf/util/access_plan.py.md
