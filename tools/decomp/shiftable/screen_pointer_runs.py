import os
import json, struct, sys, subprocess, re, glob, bisect, os, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from symbol_near import near
ROOT=os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "..")); S=os.path.join(ROOT, "shiftable-work"); os.makedirs(S, exist_ok=True)
R=open(f"{ROOT}/baserom.gba","rb").read()
def w(a): return struct.unpack_from("<I",R,a-0x08000000)[0]
runs=json.load(open(f"{S}/fo_runs.json"))
out=subprocess.run(["arm-none-eabi-nm","-n",f"{ROOT}/ygodm8.elf"],capture_output=True,text=True).stdout.splitlines()
glob_=set()
for l in out:
    p=l.split()
    if len(p)==3 and p[1] in "TDRBC": glob_.add(int(p[0],16)&~1)
simple=re.compile(r'^\s*\.incbin\s+"baserom\.gba"\s*,\s*(0x[0-9A-Fa-f]+|\d+)\s*,\s*(0x[0-9A-Fa-f]+|\d+)')
pcs=[]
for p in glob.glob(f"{ROOT}/data/*.s"):
    for l in open(p):
        m=simple.match(l)
        if m: pcs.append((int(m.group(1),0)+0x08000000,int(m.group(2),0)))
pcs.sort(); ps=[x[0] for x in pcs]
def inblob(a):
    i=bisect.bisect_right(ps,a)-1
    return i>=0 and pcs[i][0]<=a<pcs[i][0]+pcs[i][1]
src=""
for f in glob.glob(f"{ROOT}/src/**/*.c",recursive=True)+glob.glob(f"{ROOT}/include/**/*.h",recursive=True):
    src+=open(f,errors="ignore").read()+"\n"
def decl_is_ptr_array(name):
    m=re.search(r"^(?:extern\s+|const\s+|static\s+)*([^;=()]*?)\b"+re.escape(name)+r"\s*\[", src, re.M)
    if not m: return None
    return "*" in m.group(1) or "*" in src[m.start():m.end()]
rows=[]
for a,L in runs:
    if L<16: continue
    vals=[w(a+4*k) for k in range(L)]
    distinct=len(set(vals))
    resolved=sum(1 for v in vals if (v&~1) in glob_ or inblob(v))
    owner=near(a)
    d=decl_is_ptr_array(owner[0]) if owner else None
    rows.append(dict(addr=a,len=L,distinct=distinct,resolved=resolved,owner=owner[0] if owner else None,off=owner[1] if owner else None,decl_ptr=d))
json.dump(rows,open(f"{S}/screen.json","w"))
c=collections.Counter()
for r in rows:
    c["decl ptr" if r["decl_ptr"] else "decl not ptr/unknown"]+=r["len"]
print("runs:",len(rows),"words by decl:",dict(c))
for r in rows:
    print(hex(r["addr"]),r["len"],"distinct",r["distinct"],"resolved",r["resolved"],"owner",r["owner"],"+",r["off"],"ptrdecl",r["decl_ptr"])
