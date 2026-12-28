import os
import struct, json, subprocess, collections, bisect, glob, re
ROOT=os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "..")); S=os.path.join(ROOT, "shiftable-work"); os.makedirs(S, exist_ok=True)
R=open(f"{ROOT}/baserom.gba","rb").read(); B=open(f"{S}/shift_built.gba","rb").read()
out=subprocess.run(["arm-none-eabi-nm","-n",f"{ROOT}/ygodm8.elf"],capture_output=True,text=True).stdout.splitlines()
sym=set()
for l in out:
    p=l.split()
    if len(p)==3 and p[1]!="A": sym.add(int(p[0],16)&~1)
sym.discard(0x08000000)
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
n=len(R)//4
fo=[False]*n
for i in range(n):
    v=struct.unpack_from("<I",R,4*i)[0]
    if 0x08000000<=v<0x09000000 and (v&~1) not in sym and struct.unpack_from("<I",B,4*i)[0]==v:
        fo[i]=True
tot=sum(fo); print("fixed-other:",tot)
# runs of consecutive stride-4 fixed-other words
runs=[]; i=0
while i<n:
    if fo[i]:
        j=i
        while j<n and fo[j]: j+=1
        runs.append((i,j-i)); i=j
    else: i+=1
hist=collections.Counter()
for _,L in runs:
    hist["1" if L==1 else "2-3" if L<=3 else "4-15" if L<=15 else "16+"]+=1
print("runs by length (count of runs):",dict(hist))
words_in=collections.Counter()
for s,L in runs:
    key="1" if L==1 else "2-3" if L<=3 else "4-15" if L<=15 else "16+"
    words_in[key]+=L
print("words by run class:",dict(words_in))
tgt_in=collections.Counter()
for i in range(n):
    if fo[i]:
        v=struct.unpack_from("<I",R,4*i)[0]
        tgt_in["target in incbin" if inblob(v) else "target not in incbin"]+=1
print("targets:",dict(tgt_in))
json.dump([[ (s*4)+0x08000000, L] for s,L in runs], open(f"{S}/fo_runs.json","w"))
