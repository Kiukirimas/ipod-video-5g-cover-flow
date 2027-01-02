"""construir.py iPod_13.x.ipsw SALIDA.bin [-DDBG ...]   (vale el ipsw 1.2.1 o el 1.3)
Construye el firmware modificado (iPod Video 5G, firmware 1.2.1 o 1.3) desde el ipsw de Apple.
Necesita clang, lld y llvm (probado con la version 18).  Licencia: GPL-2.0-or-later."""
import sys,os,struct,zipfile,subprocess,tempfile
if len(sys.argv)<3:raise SystemExit(__doc__)
AQUI=os.path.dirname(os.path.abspath(__file__));sys.path.insert(0,AQUI)
os.environ['IPSW']=os.path.abspath(sys.argv[1]);TMP=tempfile.mkdtemp()
from arbol import *
from menus import menus
from version import X
SRC=os.environ['IPSW']
BASE=0x4600;LEN=X.LEN;NLEN=LEN+0x200;W=160
z=zipfile.ZipFile(SRC);orig=z.read(X.arch);fw=bytearray(orig);n=bytearray(o)+bytes(NLEN-LEN)
tl=struct.unpack_from('<I',o,ini+4)[0]
TAB={}
for i in range(ini+12+16*len(sec),ini+tl,12):
    rid,_,off,sz=struct.unpack_from('<hHII',o,i);TAB.setdefault((rid,ini+tl+off),i)
BM={r[1]:(r[2],r[3]) for r in res if r[0]=='BMap'}
REG=[]
DBG=X.DEF+' '.join(sys.argv[3:]).split()

def liberar(dup,bueno):
    (a,l),(b,m)=BM[dup],BM[bueno];assert l==m and o[a:a+l]==o[b:b+l]
    struct.pack_into('<I',n,TAB[dup,a]+4,b-ini-tl);n[a:a+l]=bytes(l);REG.append((a,l))
for d,b in((13982,13980),(24336,24311),(30254,30253),(30252,30251),(24360,X.NOTA)):liberar(d,b)
k=len(REG)
for d in(24362,24363,24364,24365):liberar(d,24361)
s=sorted(REG[k:]);assert all(s[i][0]+s[i][1]==s[i+1][0] for i in range(3));REG[k:]=[(s[0][0],832)]
# ---- idioma hungaro -> italiano; su bloque aloja Cover Flow
HU,HUL=X.HU,X.HUL
assert struct.unpack_from('<I',n,X.PHU)[0]==HU
struct.pack_into('<I',n,X.PHU,X.IT);n[HU:HU+HUL]=bytes(HUL)
# ---- codigo
def run(*a):subprocess.run(a,check=True)
CF=['--target=armv4t-none-eabi','-marm','-Os','-ffreestanding','-fno-builtin','-fomit-frame-pointer','-ffunction-sections','-Wall']
TY={r[1]:r[2] for r in res if r[0]=='Type'}
run('clang',*CF,*DBG,'-DTIPO_IZQ=%d'%TY[24222],'-DTIPO_CEN=%d'%TY[24223],'-c',AQUI+'/cls.c','-o',TMP+'/c.o')
run('clang',*[x if x!='-Os' else '-O2' for x in CF],*DBG,'-DTIPO_IZQ=%d'%TY[24222],'-DTIPO_CEN=%d'%TY[24223],'-mno-unaligned-access','-c',AQUI+'/cf.c','-o',TMP+'/f.o')
RG=2404 if '-DTRAZA' in sys.argv else 4 # registro: solo en pruebas
open(TMP+'/b.S','w').write(' .section .bss.cfs,"aw",%%nobits\n .global CFS\n .align 2\nCFS: .space 2400\n .global REG\nREG: .space %d\n'%RG);run('clang',CF[0],'-c',TMP+'/b.S','-o',TMP+'/b.o')
ids=[i for _,i in menus()]
open(TMP+'/ids.S','w').write(' .section .text.menus,"ax"\n .global menus\n .align 2\nmenus: .hword '+','.join(map(str,ids))+',0\n .align 2\n')
run('clang',*CF[:2],'-c',TMP+'/ids.S','-o',TMP+'/i.o');run('clang',CF[0],'-c',AQUI+'/cls.S','-o',TMP+'/v.o')
fn=[]
for f in(TMP+'/c.o',TMP+'/i.o',TMP+'/v.o'):
    for l in subprocess.check_output(['llvm-size','-A',f],text=True).splitlines():
        p=l.split()
        if len(p)==3 and p[0].startswith('.text.') and p[0]!='.text.cfdat' and int(p[1]):fn.append((int(p[1])+3&~3,p[0]))
        elif len(p)==3 and p[0].startswith(('.rodata','.data','.bss')) and int(p[1]):raise SystemExit('datos: '+l)
free=[[a,l,[]] for a,l in REG]
GR=['.text.h_blit','.text.h_event','.text.h_vis']
for sz,name in sorted(fn,reverse=True):
    if name in GR or not any(r[1]>=sz for r in free):
        if name not in GR:GR.append(name)
        continue
    r=min((r for r in free if r[1]>=sz),key=lambda r:r[1]);r[1]-=sz;r[2].append(name)
free.sort();print('codigo',sum(x[0] for x in fn),'libre',[r[1] for r in free])
open(TMP+'/l.ld','w').write('SECTIONS{ .cf %#x : {'%HU+TMP+'/f.o(.text .text.* .rodata .rodata.* .data .data.*) *(.text.cfdat) '+' '.join('*(%s)'%x for x in GR)+'} .cfb (NOLOAD) : {*(.bss.cfs)} '+''.join(' .r%d %#x : {%s}'%(i,a,' '.join('*(%s)'%x for x in ns)) for i,(a,_,ns) in enumerate(free) if ns)+' /DISCARD/ : {*(.ARM*) *(.comment)} }')
F=X.F
run('ld.lld','-T',TMP+'/l.ld',*['--defsym=%s=%#x'%q for q in F.items()],TMP+'/c.o',TMP+'/i.o',TMP+'/v.o',TMP+'/f.o',TMP+'/b.o','-o',TMP+'/l.elf')
# nada puede quedar fuera de los bloques que se copian al firmware
for l in subprocess.check_output(['llvm-size','-A',TMP+'/l.elf'],text=True).splitlines():
    q=l.split()
    if len(q)==3 and q[1]!='0' and q[0].startswith(('.text','.rodata','.data','.bss')):raise SystemExit('seccion suelta: '+l)
for i,(a,_,ns) in enumerate(free):
    if ns:
        run('llvm-objcopy','-O','binary','-j','.r%d'%i,TMP+'/l.elf',TMP+'/r.bin');b=open(TMP+'/r.bin','rb').read();n[a:a+len(b)]=b
run('llvm-objcopy','-O','binary','-j','.cf',TMP+'/l.elf',TMP+'/r.bin');b=open(TMP+'/r.bin','rb').read();n[HU:HU+len(b)]=b
sy={l.split()[2]:int(l.split()[0],16) for l in subprocess.check_output(['llvm-nm',TMP+'/l.elf'],text=True).splitlines() if len(l.split())==3}
def bl(a,t,op=0xeb):
    w=struct.unpack_from('<I',n,a)[0];assert op==0xea or w>>24==0xeb;struct.pack_into('<I',n,a,op<<24|((t-a-8)>>2&0xffffff))
def word(a,old,t):
    assert struct.unpack_from('<I',n,a)[0]==old,hex(a);struct.pack_into('<I',n,a,t)
bl(X.INIT,sy['h_init']);word(X.VEV,F['EVNEXT'],sy['h_event'])
word(X.VVISTA+4,F['DTOR'],sy['h_dtor']);word(X.VVISTA+0x70,F['DRAW'],sy['h_draw'])
assert n[X.VIS:X.VIS+4]==struct.pack('<I',0xe92d4070);bl(X.VIS,sy['v_vis'],0xea)
for a in X.BL:bl(a,sy['h_blit'])
bl(X.BLB,sy['h_blit'],0xea)
print('cover flow',len(b),'CFS',hex(sy['CFS']));assert sy['CFS']+2400+RG<=HU+HUL-448,'no cabe: sobran %d bytes'%(sy['CFS']+2400+RG-(HU+HUL-448));print('quedan',HU+HUL-448-sy['CFS']-2400-RG)
word(X.VUI,F['EVUI'],sy['h_ui']);word(X.VLIS,F['EVLISTA'],sy['h_list']);word(X.VDLIS,F['DLISTA'],sy['h_dlis']);word(X.VACT,F['ACTIVA'],sy['h_act'])
assert struct.unpack_from('<I',n,X.RES)[0]==0xe92d40f8;bl(X.RES,sy['h_res'],0xea)
assert struct.unpack_from('<I',n,X.IRNP)[0]==0xe3a00001;struct.pack_into('<I',n,X.IRNP,0xeb000000);bl(X.IRNP,sy['v_np'])
PL=F['PLAYSIG']-4;assert struct.unpack_from('<I',n,PL)[0]==0xe92d40f8;bl(PL,sy['v_play'],0xea)
# menu Music con la opcion Cover Flow, tras Albums
MU=HU+HUL-448;mr=next(r for r in res if r[0]=='Menu' and r[1]==24440);md=o[mr[2]:mr[2]+mr[3]];c0=struct.unpack_from('<I',md)[0]
its=[bytearray(md[4+40*i:44+40*i]) for i in range(c0)];k=[struct.unpack_from('<h',x,0x18)[0] for x in its].index(X.ALBUMS)
nu=bytearray(its[k]);struct.pack_into('<h',nu,0x18,0x7e10);struct.pack_into('<h',nu,0x20,0x7e10);its.insert(k+1,nu)
bb=struct.pack('<I',c0+1)+b''.join(its);assert len(bb)==444;n[MU:MU+444]=bb;struct.pack_into('<II',n,TAB[24440,mr[2]]+4,(MU-ini-tl)&0xffffffff,444)
# ---- bufer de musica: 8 MB
word(X.MUS,0xe1a00001,0xe3a00608)
# ---- sin salto automatico a Now Playing a los 10 s
a,v,w=X.SALTO;assert o[a]==v;n[a]=w
# ---- vistas
q0=X.SOBRA
def nueva(v,E):
    global q0
    b=struct.pack('<I',len(E))+b''.join(struct.pack('<I',4*len(e))+struct.pack('<%dI'%len(e),*[x&0xffffffff for x in e]) for e in E)
    assert q0+len(b)<=NLEN and not any(n[q0:q0+len(b)]),'vista';n[q0:q0+len(b)]=b
    struct.pack_into('<II',n,TAB[v,V[v][2]]+4,q0-ini-tl,len(b));q0+=len(b)+3&~3
def E(v):return [list(w) for _,w in els(v)]
PAD,ALTO,ANCHO,ABS=0x80000002,0x80000008,0x80000004,0x80000001
def borde(e,**k):
    for m,x in k.items():
        j=6+3*'TLBR'.index(m);e[j:j+3]=[0,x[0],x[1]]
    return e
for q,i in menus():struct.pack_into('<Ii',n,q+4+4*16,ANCHO,W)
p=borde(E(25528)[0],T=(PAD,0),L=(PAD,W),B=(PAD,0),R=(PAD,0));p[5]|=0x1000000
nueva(X.RAIZ,E(X.RAIZ)+[p])
fw[BASE:BASE+NLEN]=n;struct.pack_into('<I',fw,0x4210,NLEN);struct.pack_into('<I',fw,0x421c,sum(n)&0xffffffff)
assert fw[X.RSRC:]==orig[X.RSRC:]
fw[0x4258]=1
open(sys.argv[2],'wb').write(fw)
print('listo:',sys.argv[2])
