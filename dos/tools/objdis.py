"""objdis.py FILE.OBJ: disassemble the code LEDATA of an OMF object (16-bit), mark fixups."""
import os
import sys, struct
sys.path.insert(0,os.path.join(os.environ.get('RETRO_WORKSPACE', '.'), 'reconstructions/phantasia-decomp/scripts/vendor'))
sys.path.insert(0,os.path.join(os.environ.get('RETRO_WORKSPACE', '.'), 'reconstructions/phantasia-decomp/build/whole-dll/gen'))
from iced_x86 import Decoder, Formatter, FormatterSyntax
import omfdump, re
def code(path):
    b=open(path,'rb').read(); p=0; segs=[]; names=[None]; img={}
    while p<len(b):
        t=b[p]; l=struct.unpack_from('<H',b,p+1)[0]; d=b[p+3:p+3+l-1]
        if t==0x96:
            q=0
            while q<len(d): n=d[q]; names.append(d[q+1:q+1+n].decode('latin1')); q+=1+n
        elif t==0x98: segs.append(names[d[3]])
        elif t==0xa0:
            s=segs[d[0]-1]; off=struct.unpack_from('<H',d,1)[0]; img.setdefault(s,bytearray())
            if len(img[s])<off+len(d)-3: img[s]+=bytes(off+len(d)-3-len(img[s]))
            img[s][off:off+len(d)-3]=d[3:]
        p+=3+l
    return img
def main(path, only=None):
    img=code(path); fx={}
    for line in omfdump.dump(path,True):
        m=re.match(r'\s+FIXUP (\S+)\+(0x[0-9a-f]+) loc (\d+) frame (.*?) target (.*?) disp',line)
        if m: fx[(m.group(1),int(m.group(2),16))]=m.group(5)
    f=Formatter(FormatterSyntax.INTEL)
    for s,d in img.items():
        if not s.endswith('TEXT'):
            print(s, bytes(d)); continue
        for i in Decoder(16,bytes(d),ip=0):
            notes=[fx[(s,o)] for o in range(i.ip,i.ip+i.len) if (s,o) in fx]
            print(f'{i.ip:04x} {bytes(d[i.ip:i.ip+i.len]).hex():<18} {f.format(i)}  {" ".join(notes)}')
if __name__=='__main__': main(sys.argv[1])
