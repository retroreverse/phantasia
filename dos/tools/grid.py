"""grid.py N SRC.c [-n top] [--fixed 'flags'] [--toggle 'f1 f2 ...'] [--defs 'A=1;A=2']: compile SRC as object N under
every combination of the toggled options and every define set; rank by instruction distance per function."""
import sys; sys.path.pop(0)  # tools/dis.py would hide the standard module
import struct, shutil, re, os, itertools, argparse, difflib
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
W=Path(__file__).resolve().parents[1]
sys.path[:0]=[str(W),str(W/'gen'),str(W.parents[1]/'scripts/vendor')]
import dos, prepare, wholedll
from iced_x86 import Decoder, Formatter, FormatterSyntax
a=argparse.ArgumentParser(); a.add_argument('N',type=int); a.add_argument('src'); a.add_argument('-n',type=int,default=4)
a.add_argument('--fixed',default=prepare.FLAGS); a.add_argument('--toggle',default=''); a.add_argument('--defs',default='')
a.add_argument('--fn',default=''); a.add_argument('--show',action='store_true'); a=a.parse_args()
T=Path(os.environ.get('GRID_TMP','/home/retroreverse/.claude/tmp/grid')); N=a.N
allo=[0,0x59,0x19e,0x2e3,0x40b,0x413,0x608,0x753,0x7d1,0x114b,0x11a3,0x1228,0x12e7,0x130f,0x1387,0x17ce,0x183e,0x1937]
ne=wholedll.NE(prepare.DLL); o=bytes(ne.segs[5]['data'])
mask=set()
for r in ne.rels:
    if r['seg']==6 and r['target'][0]!='os': mask|=set(range(r['off'],r['off']+(4 if r['type']==3 else 2)))
nm='E6'+'ABCD'[N-12]
def parse(b):
    p=0; names=[None]; segs=[]; img={}; pubs={}; fix=set(); last=None
    while p<len(b):
        t=b[p]; l=struct.unpack_from('<H',b,p+1)[0]; d=b[p+3:p+3+l-1]
        if t==0x96:
            q=0
            while q<len(d): n=d[q]; names.append(d[q+1:q+1+n].decode('latin1')); q+=1+n
        elif t==0x98: segs.append(names[d[3]])
        elif t==0xa0:
            s=segs[d[0]-1]; off=struct.unpack_from('<H',d,1)[0]; im=img.setdefault(s,bytearray())
            if len(im)<off+len(d)-3: im+=bytes(off+len(d)-3-len(im))
            im[off:off+len(d)-3]=d[3:]; last=(s,off)
        elif t==0x9c and last and last[0].endswith('TEXT'):
            q=0
            while q<len(d):
                if not d[q]&0x80: q+=1+(3 if d[q]&3==0 else 2)-0; continue
                loc=(d[q]>>2)&15; at=last[1]+((d[q]&3)<<8|d[q+1]); fd=d[q+2]; q+=3
                if not fd&0x80 and (fd>>4)&7<4 : q+=1+(d[q]>>7)
                if not fd&8: q+=1+(d[q]>>7)
                if not fd&4: q+=2
                fix.add((at,loc))
        elif t==0x90:
            q=2 if d[1] else 4
            while q<len(d):
                n=d[q]; name=d[q+1:q+1+n].decode().upper(); off=struct.unpack_from('<H',d,q+1+n)[0]; q+=n+4
                if segs[d[1]-1].endswith('TEXT'): pubs[name]=off
        p+=3+l
    return bytes(img.get(nm+'_TEXT',b'')),bytes(img.get(nm+'_DATA',b'')),pubs
fm=Formatter(FormatterSyntax.INTEL)
def dis(d):
    out=[]
    for i in Decoder(16,d,ip=0):
        s=fm.format(i); 
        if re.match(r'j|call',s): s=re.sub(r'\b[0-9A-F]+h$',lambda m:'%+d'%(i.near_branch16-i.ip) if i.near_branch16 else m[0],s)
        s=re.sub(r'call .*','call',s); s=re.sub(r'(mov (?:ax|dx|bx),|push )0(FFFFh)?$',r'\1?',s)
        out.append(s)
    return out
def score(A,B):
    x,y=dis(A),dis(B)
    j=lambda v:[re.sub(r'^(j\w+).*',r'\1',s) for s in v]
    m=difflib.SequenceMatcher(None,j(x),j(y),autojunk=False)
    return len(x)+len(y)-2*sum(k.size for k in m.get_matching_blocks())
tog=a.toggle.split(); sets=[' '.join(c) for r in range(len(tog)+1) for c in itertools.combinations(tog,r)]
jobs=[(f,d) for f in sets for d in (a.defs.split(';') if a.defs else [''])]
W_=min(14,len(jobs))
def work(w):
    S=T/f'w{w}'; shutil.rmtree(S,ignore_errors=True); S.mkdir(parents=True)
    shutil.copy(a.src,S/'P.C'); mine=jobs[w::W_]; bat=['@echo off']
    for k,(f,d) in enumerate(mine):
        fl=f'{a.fixed} {f} -DSEG6_OBJECT={N} -DSEG6_STANDALONE '+' '.join('-D'+x for x in d.split() )
        fl+=f' -zC{nm}_TEXT -zR{nm}_DATA -zTFAR_DATA -zS{nm}_GRP -zD{nm}_DATA -zG{nm}_GRP -zBFAR_DATA -zE{nm}_DATA -zFFAR_DATA -zH{nm}_GRP'
        (S/f'{k}.CFG').write_bytes((fl.replace(' -','\r\n-')+'\r\n-Ib:\\include\r\n').encode())
        bat.append(f'b:\\bin\\bcc @{k}.CFG -oO{k}.OBJ P.C > {k}.LOG')
    (S/'R.BAT').write_bytes(('\r\n'.join(bat)+'\r\nexit\r\n').encode()); dos.run(S,'R.BAT',900); res=[]
    for k,(f,d) in enumerate(mine):
        p=S/f'O{k}.OBJ'
        if not p.exists(): res.append((f,d,None,S/f'{k}.LOG')); continue
        res.append((f,d,parse(p.read_bytes()),p))
    return res
with ThreadPoolExecutor(W_) as ex: R=[r for x in ex.map(work,range(W_)) for r in x]
best={}; bad=[r for r in R if r[2] is None]
for f,d,r,p in R:
    if r is None: continue
    code,data,pubs=r; st=sorted(pubs.values())
    for n,at in pubs.items():
        m=re.fullmatch(r'_EWE_SEG6_([0-9A-F]{4})',n)
        if not m: continue
        s=int(m[1],16); e=min(x for x in allo if x>s); be=min([x for x in st if x>at]+[len(code)])
        A,B=o[s:e],code[at:be]
        ex=len(A)==len(B) and all(A[k]==B[k] or s+k in mask for k in range(len(A)))
        best.setdefault(s,[]).append((0 if ex else 1+score(A,B),len(B)-len(A),f,d,A,B))
for s in sorted(best):
    if a.fn and '%04x'%s not in a.fn: continue
    print(f'== {s:04x}'); seen={}
    for x in sorted(best[s],key=lambda x:(x[0],abs(x[1]))): seen.setdefault((x[0],x[1],x[5]),[]).append(x)
    for k in list(seen)[:a.n]:
        v=seen[k]; print(f'  dist {k[0]} len{k[1]:+d}  x{len(v)}:',' | '.join(f'[{x[2]}] {{{x[3]}}}' for x in v[:6]))
    if a.show:
        x=seen[next(iter(seen))][0]
        if x[0]: print('\n'.join(l for l in difflib.unified_diff(dis(x[4]),dis(x[5]),'orig','built',n=4,lineterm='')))
if bad: print(len(bad),'failed;',bad[0][:2]); print(bad[0][3].read_text('cp437')[-1500:])
