import os
import os, subprocess, bisect, sys
ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", ".."))
ELF=os.path.join(ROOT, "ygodm8.elf")
out=subprocess.run(["arm-none-eabi-nm","-n",ELF],capture_output=True,text=True).stdout.splitlines()
syms=[]
for l in out:
    p=l.split()
    if len(p)==3 and p[1] in "TDRBtdrb": syms.append((int(p[0],16),p[2]))
syms.sort(); addrs=[s[0] for s in syms]
def near(a):
    i=bisect.bisect_right(addrs,a)-1
    if i<0: return None
    base,name=syms[i]
    return name, a-base
if __name__=="__main__":
    for x in sys.argv[1:]:
        a=int(x,16)&~1
        print(hex(a), near(a))
