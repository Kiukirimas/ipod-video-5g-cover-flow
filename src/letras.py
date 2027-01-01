"""letras.py FUENTE.ttf > letras.h : contornos de A-Z y # para la letra grande del giro rapido.
Dos bytes por punto: x (1/4 de pixel; el bit 0 dice si es de curva) e y (1/4 de pixel)."""
import sys
from fontTools.ttLib import TTFont
from fontTools.pens.recordingPen import DecomposingRecordingPen
AL=46*4
f=TTFont(sys.argv[1]);gs=f.getGlyphSet();cm=f.getBestCmap();k=AL/f['OS/2'].sCapHeight;D=[];off=[]
for ch in '#ABCDEFGHIJKLMNOPQRSTUVWXYZ':
    p=DecomposingRecordingPen(gs);gs[cm[ord(ch)]].draw(p);C=[]
    for op,a in p.value:
        if op=='moveTo':C.append([(a[0],0)])
        elif op=='lineTo':C[-1].append((a[0],0))
        elif op=='qCurveTo':
            a=list(a)
            for i,q in enumerate(a[:-1]):
                C[-1].append((q,1))
                if i<len(a)-2:C[-1].append((((q[0]+a[i+1][0])/2,(q[1]+a[i+1][1])/2),0))
            C[-1].append((a[-1],0))
    x0=min(q[0] for c in C for q,_ in c);t=max(max(q[1] for c in C for q,_ in c)*k,AL)
    off.append(len(D));mx=my=0;B=[len(C)]
    for c in C:
        if c[-1][0]==c[0][0]:c=c[:-1]
        B.append(len(c))
        for (x,y),cv in c:
            X=round((x-x0)*k/2)*2;Y=round(t-y*k);assert 0<=X<256 and 0<=Y<256,(ch,X,Y);mx=max(mx,X);my=max(my,Y);B+=[X|cv,Y]
    D+=[mx,my,round(t-AL)]+B
off.append(len(D))
print('/* generado por letras.py a partir de Source Sans SemiBold, (c) Adobe, licencia SIL OFL 1.1 */')
print('static const u16 LO[]={%s};\nstatic const u8 LD[]={%s};'%(','.join(map(str,off[:-1])),','.join(map(str,D))))
print(len(D),'bytes',file=sys.stderr)
