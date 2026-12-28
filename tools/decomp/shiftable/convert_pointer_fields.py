import os
"""Convert ROM pointer fields in data/*.s to .4byte references.
Addresses come from ELF symbols (anchors) plus line sizes, so a target can
be placed inside an incbin or on a boundary between .4byte lines.
Input: JSON {"fields": {addr_hex: [value, kind]}}.
Skipped (reported): target not on an item boundary, non-global target with no
label possible, field not inside an incbin/.4byte item of known address."""
import json, re, glob, os, subprocess, sys, collections, bisect
ROOT=os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", ".."))
src=json.load(open(sys.argv[1]))
fields={int(a,16):(v,k) for a,(v,k) in src["fields"].items()}
nm=subprocess.run(["arm-none-eabi-nm","-n",f"{ROOT}/ygodm8.elf"],capture_output=True,text=True).stdout.splitlines()
symaddr={}; symglobal={}; symname_at=collections.defaultdict(list)
for l in nm:
    p=l.split()
    if len(p)!=3 or p[1] in "Aaw" or p[1] in "Uu": continue
    a=int(p[0],16)
    symaddr.setdefault(p[2],a)
    symname_at[a].append((p[1],p[2]))
    symglobal[p[2]]= p[1].isupper()
simple=re.compile(r'^(\s*)\.incbin\s+"baserom\.gba"\s*,\s*(0x[0-9A-Fa-f]+|\d+)(?:\s*,\s*(0x[0-9A-Fa-f]+|\d+))?\s*$')
ROMLEN=os.path.getsize(f"{ROOT}/baserom.gba")
word=re.compile(r'^(\s*)\.4byte\s+(.*)$')
label=re.compile(r'^([A-Za-z_][\w.]*):\s*$')
files={}
items=[]   # (addr, size, file, lineidx, kind)
for path in sorted(glob.glob(f"{ROOT}/data/*.s")):
    fn=os.path.basename(path)
    lines=open(path).read().split("\n"); files[fn]=lines
    cur=None
    for i,l in enumerate(lines):
        m=label.match(l)
        if m and m.group(1) in symaddr: cur=symaddr[m.group(1)]; continue
        m=simple.match(l)
        if m:
            off=int(m.group(2),0)
            size=int(m.group(3),0) if m.group(3) else ROMLEN-off   # open-ended: to end of ROM
            if cur is not None: items.append((cur,size,fn,i,"incbin"))
            cur=None if cur is None else cur+size
            continue
        if word.match(l):
            if cur is not None: items.append((cur,4,fn,i,"4byte"))
            cur=None if cur is None else cur+4
            continue
        if re.match(r'^\s*\.2byte\b',l):
            if cur is not None: items.append((cur,2,fn,i,"2byte"))
            cur=None if cur is None else cur+2
items.sort()
starts=[x[0] for x in items]
def item_at(a):
    i=bisect.bisect_right(starts,a)-1
    if i>=0 and items[i][0]<=a<items[i][0]+items[i][1]: return items[i]
    return None
def resolve(v):
    """Return ('sym', expr) for a global symbol target, ('label', addr) for a
    data item target, or None."""
    t=v&~1
    if t in symname_at:
        for typ,name in symname_at[t]:
            if typ.isupper() or name.startswith("gDataPtr_"):
                return ("sym", name+(f"+{v-t}" if v-t else ""))
    it=item_at(v)
    if it is None: return None
    if it[0]==v or (it[4]=="incbin"): return ("label", v)
    return None
skipped=collections.Counter(); events=collections.defaultdict(list); labels={}
for a,(v,k) in sorted(fields.items()):
    if not v: skipped["zero"]+=1; continue
    it=item_at(a)
    if it is None or it[4]=="2byte" or a+4>it[0]+it[1] or it[4]=="4byte" and it[0]!=a:
        skipped["field not in incbin/4byte of known address"]+=1; continue
    if it[4]=="4byte":
        skipped["already .4byte"]+=1; continue
    r=resolve(v)
    if r is None: skipped["target not resolvable"]+=1; continue
    if r[0]=="sym": expr=r[1]
    else:
        name=f"gDataPtr_{v:08X}"
        if v not in labels:
            labels[v]=name
            q=item_at(v)
            events[(q[2],q[3])].append((v,"label",name))
        expr=labels[v]
    events[(it[2],it[3])].append((a,"word",expr))
# Apply bottom-up per file. Items are identified by (file, line index).
byfile=collections.defaultdict(list)
for (fn,ln) in events: byfile[fn].append(ln)
nw=nl=0
for fn,lns in byfile.items():
    L=files[fn]
    for ln in sorted(set(lns), reverse=True):
        it=[x for x in items if x[2]==fn and x[3]==ln][0]
        base,size,_,_,kind=it
        ev=sorted(events[(fn,ln)], key=lambda e:(e[0], 0 if e[1]=="label" else 1))
        ind=re.match(r'^(\s*)',L[ln]).group(1)
        if kind=="4byte":
            out=[]
            for addr,kd,payload in ev:
                if kd=="label": out+= [f"{ind}.global {payload}", f"{payload}:"]; nl+=1
            out.append(L[ln])
            if ev and ev[0][0]!=base: raise SystemExit("bad label placement")
            L[ln:ln+1]=out; continue
        if kind!="incbin": raise SystemExit("cannot place into "+kind)
        out=[]; cur=base
        for addr,kd,payload in ev:
            if addr>cur: out.append(f'{ind}.incbin "baserom.gba", 0x{cur-0x08000000:X}, 0x{addr-cur:X}'); cur=addr
            if kd=="label": out+=[f"{ind}.global {payload}", f"{payload}:"]; nl+=1
            else: out.append(f"{ind}.4byte {payload}"); cur=addr+4; nw+=1
        if base+size>cur: out.append(f'{ind}.incbin "baserom.gba", 0x{cur-0x08000000:X}, 0x{base+size-cur:X}')
        L[ln:ln+1]=out
for fn,L in files.items():
    if fn in byfile: open(f"{ROOT}/data/{fn}","w").write("\n".join(L))
print("converted fields:",nw,"labels:",nl,"skipped:",dict(skipped))
