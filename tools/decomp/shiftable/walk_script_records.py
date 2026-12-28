import os
"""Typed walk of gMapData / gNullScript from C struct layouts (retail bytes).
Produces pointer fields: {addr, val, kind}. Offsets from offs.c:
 ObjectData size 20 (scriptA +8, scriptR +12); MapScript size 8 (script +0);
 MapData size 504 (objects[16] @0, entryScripts[5] @320, exitScripts[5] @360,
 playerInitialState[5] @400); Script size 12 (start +0, flagClear +4, flagSet +8)."""
import struct, json, subprocess, sys
ROOT=os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "..")); S=os.path.join(ROOT, "shiftable-work"); os.makedirs(S, exist_ok=True)
R=open(f"{ROOT}/baserom.gba","rb").read()
def w(a): return struct.unpack_from("<I",R,a-0x08000000)[0]
ROM=lambda v: 0x08000000<=v<0x09000000
L1=0x08E19274
ptrs=[]; i=0
while True:
    v=w(L1+4*i)
    if not (0x08E17F70<=v<L1 and (not ptrs or v>ptrs[-1])): break
    ptrs.append(v); i+=1
N=len(ptrs)
fields={}   # addr -> (val, kind)
def add(a,v,kind):
    if a in fields and fields[a][0]!=v: raise SystemExit(f"conflict at {a:x}")
    fields[a]=(v,kind)
# L1: pointers to L2 arrays
for k in range(N): add(L1+4*k, ptrs[k], "L1->L2array")
L2end=L1
l2=[]  # (array start, length)
for k in range(N):
    end = ptrs[k+1] if k+1<N else L1
    n=(end-ptrs[k])//4
    l2.append((ptrs[k],n))
    for j in range(n):
        m=w(ptrs[k]+4*j)
        add(ptrs[k]+4*j, m, "L2->MapData")
# MapData
mapdatas=sorted({w(a) for (a,_) in [(x[0]+4*j,0) for x in l2 for j in range(x[1])]})
scripts=set(); bad=[]
def script_walk(p):
    stack=[p]
    while stack:
        s=stack.pop()
        if s in scripts: continue
        scripts.add(s)
        for off,kind in ((0,"Script->start"),(4,"Script->flagClear"),(8,"Script->flagSet")):
            v=w(s+off)
            add(s+off, v, kind)
            if kind!="Script->start" and v and ROM(v): stack.append(v)
for md in mapdatas:
    for j in range(16):
        for off,kind in ((8,"objects.scriptA"),(12,"objects.scriptR")):
            a=md+20*j+off; v=w(a); add(a,v,kind)
            if v and ROM(v): script_walk(v)
    for j in range(5):
        a=md+320+8*j; v=w(a); add(a,v,"entryScripts.script")
        if v and ROM(v): script_walk(v)
        a=md+360+8*j; v=w(a); add(a,v,"exitScripts.script")
        if v and ROM(v): script_walk(v)
    for j in range(5):
        for off,kind in ((8,"playerInit.scriptA"),(12,"playerInit.scriptR")):
            a=md+400+20*j+off; v=w(a); add(a,v,kind)
            if v and ROM(v): script_walk(v)
from collections import Counter
c=Counter(k for (_,k) in fields.values())
print("L1 entries:",N,"L2 arrays:",len(l2),"MapData structs:",len(mapdatas),"Script structs:",len(scripts))
for k,v in c.most_common(): print(f"  {v:6d} {k}")
nonrom=Counter()
for a,(v,k) in fields.items():
    if v and not ROM(v): nonrom[k]+=1
print("non-ROM non-zero values per kind:", dict(nonrom))
json.dump({"fields":{hex(a):[v,k] for a,(v,k) in fields.items()},"mapdatas":[hex(x) for x in mapdatas],"scripts":[hex(x) for x in scripts],"l2":[(hex(a),n) for a,n in l2]}, open(f"{S}/walk.json","w"))
