import os
import sys
sys.path.insert(0,os.path.join(os.environ.get('RETRO_WORKSPACE', '.'), 'reconstructions/phantasia-decomp/scripts/vendor'))
sys.path.insert(0,os.path.join(os.environ.get('RETRO_WORKSPACE', '.'), 'reconstructions/grimyre-decomp/build/whole-dll/gen'))
from iced_x86 import Decoder, Formatter, FormatterSyntax
from wholedll import NE
from pathlib import Path
def dis(path, seg, a, b):
    n=NE(Path(path)); d=n.segs[seg-1]['data']
    rel={r['off']:r for r in n.rels if r['seg']==seg}
    dec=Decoder(16,d[a:b],ip=a); f=Formatter(FormatterSyntax.INTEL)
    for i in dec:
        notes=[f"{rel[o]['target']}" for o in range(i.ip,i.ip+i.len) if o in rel]
        print(f'{i.ip:04x} {d[i.ip:i.ip+i.len].hex():<16} {f.format(i)}  {" ".join(notes)}')
if __name__=='__main__':
    dis(sys.argv[1],int(sys.argv[2]),int(sys.argv[3],16),int(sys.argv[4],16))
