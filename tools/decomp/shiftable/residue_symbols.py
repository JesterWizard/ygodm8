import os
"""List words that are unmoved ROM-range values equal to an ELF symbol (fixed-symbol)
in the current tree. Builds the shifted image first (rebuilds default at the end)."""
import struct, subprocess, json, sys, collections
ROOT=os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "..")); S=os.path.join(ROOT, "shiftable-work"); os.makedirs(S, exist_ok=True)
def build(extra):
    subprocess.run(f"cd {ROOT} && make clean >/dev/null 2>&1 && make {extra} >/dev/null 2>&1", shell=True)
build("ROM_BASE=0x08800000")
B=open(f"{ROOT}/ygodm8.gba","rb").read()
subprocess.run(f"cp {ROOT}/ygodm8.gba {S}/shift_built.gba", shell=True)
build("")
R=open(f"{ROOT}/baserom.gba","rb").read()
out=subprocess.run(["arm-none-eabi-nm","-n",f"{ROOT}/ygodm8.elf"],capture_output=True,text=True).stdout.splitlines()
exact={}
for l in out:
    p=l.split()
    if len(p)==3 and p[1]!="A" and int(p[0],16)!=0x08000000: exact.setdefault(int(p[0],16)&~1,p[2])
rows=[]
for off in range(0,len(R)-3,4):
    v=struct.unpack_from("<I",R,off)[0]
    if 0x08000000<=v<0x09000000 and (v&~1) in exact and struct.unpack_from("<I",B,off)[0]==v:
        rows.append((0x08000000+off,v,exact[v&~1]))
json.dump(rows,open(f"{S}/fs_rows.json","w"))
print("fixed-symbol:",len(rows))
print("targets:", collections.Counter(n for _,_,n in rows).most_common(15))
