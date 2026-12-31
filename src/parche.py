"""parche.py IPSW MODIFICADO.bin SALIDA.bps [IPSW MODIFICADO.bin SALIDA.bps ...] SALIDA.html
Crea el parche BPS y la pagina que lo aplica. Lo que ya esta en el firmware de Apple se
guarda como "copiar desde el original", nunca como datos.  Licencia: GPL-2.0-or-later."""
import sys,os,zipfile,zlib,base64
MIN=12
def num(x):
    b=bytearray()
    while 1:
        c=x&127;x>>=7
        if not x:b.append(c|128);return bytes(b)
        b.append(c);x-=1
def crear(s,t):
    assert len(s)==len(t)
    out=bytearray(b'BPS1'+num(len(s))+num(len(t))+num(0));lit=bytearray();so=to=0;i=0;nl=0;n=len(t)
    def ac(k,l):out.extend(num((l-1)<<2|k))
    def vac():
        nonlocal lit,nl
        if lit:ac(1,len(lit));out.extend(lit);nl+=len(lit);lit=bytearray()
    def igual(a,x,b,y):
        l=0
        while x+l+4096<=len(a) and y+l+4096<=len(b) and a[x+l:x+l+4096]==b[y+l:y+l+4096]:l+=4096
        while x+l<len(a) and y+l<len(b) and a[x+l]==b[y+l]:l+=1
        return l
    def rel(d):return num(abs(d)<<1|(d<0))
    while i<n:
        l=igual(s,i,t,i)
        if l>=4:vac();ac(0,l);i+=l;continue
        l=0
        if i and t[i]==t[i-1]:
            while i+l<n and t[i+l]==t[i-1]:l+=1
        if l>=MIN:vac();ac(3,l);out.extend(rel(i-1-to));to=i-1+l;i+=l;continue
        p=s.find(t[i:i+MIN]) if i+MIN<=n else -1
        if p>=0:
            l=igual(s,p,t,i);vac();ac(2,l);out.extend(rel(p-so));so=p+l;i+=l;continue
        lit.append(t[i]);i+=1
    vac()
    for x in(s,t):out.extend(zlib.crc32(x).to_bytes(4,'little'))
    out.extend(zlib.crc32(out).to_bytes(4,'little'));return bytes(out),nl
if __name__=='__main__':
    # argumentos: IPSW BIN SALIDA.bps [IPSW BIN SALIDA.bps ...] SALIDA.html
    ar=sys.argv[1:-1];P=[]
    if len(ar)<3 or len(ar)%3:raise SystemExit(__doc__)
    for i in range(0,len(ar),3):
        z=zipfile.ZipFile(ar[i]);s=z.read(next(n for n in z.namelist() if n.startswith('Firmware-')));t=open(ar[i+1],'rb').read()
        p,nl=crear(s,t);open(ar[i+2],'wb').write(p);print(ar[i+2],len(p),'bytes; datos propios',nl)
        P.append('{n:"%s",p:"%s"}'%(os.path.basename(ar[i+1]),base64.b64encode(p).decode()))
    h=open(os.path.join(os.path.dirname(os.path.abspath(__file__)),'aplicar.plantilla.html'),encoding='utf8').read()
    open(sys.argv[-1],'w',encoding='utf8').write(h.replace('@@PARCHES@@',','.join(P)))
