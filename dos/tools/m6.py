"""m6.py N [fn] [-c ctx]: compile seg6/part05.c as object N (12..15) with BC++ 3.0, compare each function with the original."""
import sys, struct, shutil, re
W=os.path.join(os.environ.get('RETRO_WORKSPACE', '.'), 'reconstructions/phantasia-decomp/build/whole-dll')
sys.path.insert(0,W); sys.path.insert(0,W+'/gen'); sys.path.insert(0,os.path.join(os.environ.get('RETRO_WORKSPACE', '.'), 'reconstructions/phantasia-decomp/scripts/vendor'))
import dos, prepare, wholedll
from pathlib import Path
from iced_x86 import Decoder, Formatter, FormatterSyntax
S=Path(__file__).parent/'s6'; S.mkdir(exist_ok=True)
N=int(sys.argv[1]); want=[a for a in sys.argv[2:] if a.startswith('ewe')]
ctx=int(sys.argv[sys.argv.index('-c')+1]) if '-c' in sys.argv else 6
quiet='-q' in sys.argv
R={12:(0,0x114b),13:(0x114b,0x12e7),14:(0x12e7,0x17ce),15:(0x17ce,0x1937)}[N]
shutil.copy(W+'/seg6/part05.c', S/'P.C')
for h in Path(W+'/seg6').glob('*.h'): shutil.copy(h, S/h.name.upper())
nm='E6'+'ABCD'[N-12]
import os
FL=os.environ.get('M6_FLAGS', prepare.FLAGS)
flags=f'{FL} -DSEG6_OBJECT={N} -DSEG6_STANDALONE -zC{nm}_TEXT -zR{nm}_DATA -zTFAR_DATA -zS{nm}_GRP -zD{nm}_DATA -zG{nm}_GRP -zBFAR_DATA -zE{nm}_DATA -zFFAR_DATA -zH{nm}_GRP'
(S/'P.CFG').write_bytes((flags.replace(' -z','\r\n-z')+'\r\n-Ib:\\include\r\n').encode())
(S/'R.BAT').write_bytes(b'@echo off\r\nb:\\bin\\bcc @P.CFG P.C > C.LOG\r\nexit\r\n')
(S/'P.OBJ').unlink(missing_ok=True)
dos.run(S,'R.BAT',120)
log=(S/'C.LOG').read_text(errors='replace')
print('\n'.join(l for l in log.split('\n') if re.match(r'(Error|Warning|Fatal)',l))[:3000])
if not (S/'P.OBJ').exists(): sys.exit(1)
b=(S/'P.OBJ').read_bytes(); p=0; names=[None]; segs=[]; img={}; pubs={}
while p<len(b):
    t=b[p]; l=struct.unpack_from('<H',b,p+1)[0]; d=b[p+3:p+3+l-1]
    if t==0x96:
        q=0
        while q<len(d): n=d[q]; names.append(d[q+1:q+1+n].decode('latin1')); q+=1+n
    elif t==0x98: segs.append(names[d[3]])
    elif t==0xa0:
        s=segs[d[0]-1]; off=struct.unpack_from('<H',d,1)[0]; im=img.setdefault(s,bytearray())
        if len(im)<off+len(d)-3: im+=bytes(off+len(d)-3-len(im))
        im[off:off+len(d)-3]=d[3:]
    elif t==0x90:
        q=2 if d[1] else 4
        if not d[1]: q=4
        while q<len(d):
            n=d[q]; name=d[q+1:q+1+n].decode(); off=struct.unpack_from('<H',d,q+1+n)[0]; q+=1+n+2+1
            if segs[d[1]-1].endswith('TEXT'): pubs[name]=off
    p+=3+l
code=bytes(img.get(nm+'_TEXT',b'')); data=bytes(img.get(nm+'_DATA',b''))
ne=wholedll.NE(prepare.DLL); o=bytes(ne.segs[5]['data']); od=bytes(ne.segs[N-1]['data'])
mask=set()
for r in ne.rels:
    if r['seg']==6 and r['target'][0]!='os':
        for k in range(4 if r['type']==3 else 2): mask.add(r['off']+k)
fm=Formatter(FormatterSyntax.INTEL)
def dis(d,base,lo,hi,ip0):
    out=[]
    for i in Decoder(16,d,ip=ip0):
        if lo<=i.ip-ip0<hi: out.append(f'  +{i.ip-ip0:04x} {d[i.ip-ip0:i.ip-ip0+i.len].hex():<16} {fm.format(i)}')
    return out
pubs={k.upper():v for k,v in pubs.items()}
ofn=sorted(int(n[10:],16) for n in pubs if re.fullmatch(r'_EWE_SEG6_[0-9A-F]{4}',n))
bst=sorted(pubs.values())
allo=[0,0x59,0x19e,0x2e3,0x40b,0x413,0x608,0x753,0x7d1,0x114b,0x11a3,0x1228,0x12e7,0x130f,0x1387,0x17ce,0x183e,0x1937]
bad=0
for a in ofn:
    name=f'_EWE_SEG6_{a:04X}'; e=min(x for x in allo if x>a); ba=pubs[name]; be=min([x for x in bst if x>ba]+[len(code)])
    A=o[a:e]; B=code[ba:be]
    first=next((k for k in range(min(len(A),len(B))) if A[k]!=B[k] and (a+k) not in mask),None)
    nd=sum(1 for k in range(min(len(A),len(B))) if A[k]!=B[k] and (a+k) not in mask)
    ok = len(A)==len(B) and first is None
    bad+=not ok
    print(f'{name.lower()[1:]}: orig {len(A)} built {len(B)}  {"OK" if ok else f"DIFF {nd} first +{first}"}  (built at {ba:04x})')
    if not ok and not quiet and (not want or name.lower()[1:] in want):
        k=first if first is not None else min(len(A),len(B))
        print(' orig:'); print('\n'.join(dis(A,0,k-ctx*2,k+ctx*4,a)))
        print(' built:'); print('\n'.join(dis(B,0,k-ctx*2,k+ctx*4,ba)))
exp=[x for x in allo if R[0]<=x<R[1]]
print('missing functions:',[hex(x) for x in exp if x not in ofn])
print('data: orig',len(od),'built',len(data),'equal' if od==data else 'first diff at '+str(next((k for k in range(min(len(od),len(data))) if od[k]!=data[k]),min(len(od),len(data)))))
if od!=data:
    k=next((k for k in range(min(len(od),len(data))) if od[k]!=data[k]),min(len(od),len(data)))
    print(' orig ',od[max(0,k-24):k+40]); print(' built',data[max(0,k-24):k+40])
