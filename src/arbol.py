import struct
from leer import o,bloques
ini,sec,res=next(b for b in bloques() if any(s[0]=='BMap' for s in b[1]))
V={r[1]:r for r in res if r[0]=='View'};S={r[1]:o[r[2]:r[2]+r[3]].split(b'\0')[0].decode('utf8','replace') for r in res if r[0]=='Str '}
def els(v):
    _,_,p,n=V[v];c=struct.unpack_from('<I',o,p)[0];q=p+4
    for _ in range(c):
        ln=struct.unpack_from('<I',o,q)[0]
        w=struct.unpack_from('<%di'%(ln//4),o,q+4);yield q,w;q+=4+ln
M={0x100:'T',0x200:'L',0x300:'B',0x400:'R',-2147483646:'padre',-2147483647:'abs',-2147483644:'ancho',-2147483640:'alto',-2147483628:'ancho*',-2147483624:'alto*',-2147483614:'padre*'}
def sh(v):
    v&=0xffff
    return v-65536 if v>32767 else v
def show(v,d=0,seen=()):
    if v not in V or v in seen or d>6:return
    for q,w in els(v):
        e=[(M.get(w[7+3*k+0],hex(w[7+3*k]&0xffffffff)),w[8+3*k],w[6+3*k]) for k in range(4)]
        tag=struct.pack('<i',w[1])[::-1].decode('latin1')
        print('  '*d,v,tag,'id',sh(w[2]),'cls',hex(w[0]),'type',w[3],' '.join('%s=%s%+d%s'%(n,a,b,'(ref %d)'%r if r else '') for n,(a,b,r) in zip('TLBR',e)))
        if tag=='None':show(sh(w[2]),d+1,seen+(v,))
def padres(t):
    return [v for v in V for _,w in els(v) if struct.pack('<i',w[1])[::-1]==b'None' and sh(w[2])==t]
