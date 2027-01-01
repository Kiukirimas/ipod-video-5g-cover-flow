/* Cover Flow para el iPod Video 5G, firmware 1.3 y 1.2.1.
 * Obra derivada de "cover-flow" de iPod5.5Firm (GPL-2.0): lectura de ArtworkDB, geometria de las
 * tapas y texturas por columnas. Adaptado a 1.3 y 1.2.1, integrado al menu Music, con cache grande y
 * velocidad limitada a lo que ya esta cargado. Licencia: GPL-2.0-or-later.
 * Cambios respecto al original: diciembre de 2026. */
#include "comun.h"
#include "cf.h"
#ifdef TRZ
#define TR(n) do{u32 _t=USEC;*(volatile u32*)&F->tr=(n);while(USEC-_t<150000);}while(0)
#else
#define TR(n) ((void)0)
#endif
#define TAU 280      /* ms: suavidad del giro */
#define TITULO -27
extern const char nombre[];
#define DBID 0x108
FRIO static u32 g32(const u8*b){ return b[0]|b[1]<<8|b[2]<<16|(u32)b[3]<<24; }
#define TG(a,b,c,d) ((u32)(a)|(u32)(b)<<8|(u32)(c)<<16|(u32)(d)<<24)
FRIO static int sdiv(int a,int b){ int s=(a^b)<0; u32 q=UDIV(a<0?-a:a,b<0?-b:b); return s?-(int)q:(int)q; }
FRIO static int abre(const char*r){ int t=FOPEN(0,r,1,0x400); return (u32)(t+0x27)<0x27?0:t; }

/* ---- albumes y su arte ---- */
struct clave{u32 lo,hi,fila;};
struct lec{ int fd; u32 pos,len; u8*v; struct clave*k; u32 nk; };
#define VENT 32768
FRIO static int lee(struct lec*l,u32 p,u8*d,u32 n){
  u32 i;
  if(p<l->pos||p+n>l->pos+l->len){ int r; l->pos=p;l->len=0; if(FSEEK(l->fd,0,p,0,-1)<0)return -1; r=FREAD(l->fd,l->v,VENT); if(r<=0)return -1; l->len=r; if(n>l->len)return -1; }
  for(i=0;i<n;i++)d[i]=l->v[p-l->pos+i];
  return 0;
}
FRIO static int fila_de(struct lec*l,u32 lo,u32 hi){
  u32 a=0,b=l->nk; struct clave*k=l->k;
  while(a<b){ u32 m=(a+b)>>1; if(k[m].hi<hi||(k[m].hi==hi&&k[m].lo<lo))a=m+1; else b=m; }
  return a<l->nk&&k[a].lo==lo&&k[a].hi==hi?(int)k[a].fila:-1;
}
FRIO static void arte(struct lec*l){
  u8 h[0x40]; u32 p,fin;
  l->len=0; if(!l->nk||!(l->v=NEW(VENT)))return;
  if(!(l->fd=abre(rutadb))){ FREE(l->v); return; }
  if(lee(l,0,h,12)||g32(h)!=TG('m','h','f','d'))goto ya;
  p=g32(h+4);fin=g32(h+8);
  while(p+16<=fin){
    u32 sl,q,k,ni; if(lee(l,p,h,16)||g32(h)!=TG('m','h','s','d')||!(sl=g32(h+8)))break;
    if((g32(h+12)&0xffff)==1){
      q=p+g32(h+4); if(lee(l,q,h,12)||g32(h)!=TG('m','h','l','i'))break;
      ni=g32(h+8); q+=g32(h+4);
      for(k=0;k<ni;k++){
        u32 il,hj,c,r; int f;
        if(lee(l,q,h,0x1c)||g32(h)!=TG('m','h','i','i')||!(il=g32(h+8)))break;
        hj=g32(h+12); f=fila_de(l,g32(h+0x14),g32(h+0x18)); if(f>=0&&F->arch[f]&0x80)f=-1;
        r=q+g32(h+4);
        for(c=0;f>=0&&c<hj;c++){
          u32 ml,m; if(lee(l,r,h,0x18)||g32(h)!=TG('m','h','o','d')||!(ml=g32(h+8)))break;
          m=r+g32(h+4);
          if((g32(h+12)&0xffff)==2&&!lee(l,m,h,0x24)&&g32(h)==TG('m','h','n','i')){
            u32 id=g32(h+0x10),sz=g32(h+0x18),of=g32(h+0x14),nm=m+g32(h+4); int gr=id==1029&&sz==80000;
            if(gr||(id==1028&&sz==20000&&F->off[f]==~0u)){
              int x,d=0,v=0;
              if(!lee(l,nm,h,0x3c)&&g32(h)==TG('m','h','o','d'))
                for(x=0x24;x<0x3c;x+=2){ if(h[x]=='_')v=1; else if(v&&h[x]>='0'&&h[x]<='9')d=d*10+h[x]-'0'; else if(v)break; }
              if(d<1||d>99)d=1;
              F->off[f]=of; F->arch[f]=d|(gr?0x80:0); if(gr)break;
            }
          }
          r+=ml;
        }
        q+=il;
      }
    }
    p+=sl;
  }
ya: FCLOSE(l->fd); FREE(l->v);
}
FRIO static u32 hnom(char*db,int i){
  u16 s[48]; u32 h=2166136261u; int n=0,k; POOL(db+0x138,i,s,&n,96); if(n<=0)return 0;
  for(k=0;k<n;k++){h^=((u8*)s)[k];h*=16777619u;} return h;
}
FRIO static void suelta_tabla(void){ FREE(F->pista);FREE(F->off);FREE(F->arch);FREE(F->donde); F->pista=0;F->off=0;F->arch=0;F->donde=0;F->n=0;F->filas=0; }
FRIO static int vigente(void){ char*L=P(PROV,0x1c),*db=L&&*L==1?P(L,L_DB):0;
  return db&&db==F->db&&*(int**)(L+L_FILAS)==F->filas&&*(int*)(L+L_CUANTAS)==F->n&&*(int*)(db+0x1c)==F->nt; }
FRIO static int tabla(void){
  char*pr=PROV,*L,*db; int*fi,*t; u32 n,nt,i,g,j,*h,*o; struct lec l;
  if(!pr||!(L=P(pr,0x1c))||*L!=1||!(db=P(L,L_DB)))return 0;
  fi=*(int**)(L+L_FILAS);n=*(u32*)(L+L_CUANTAS);nt=*(u32*)(db+0x1c);
  if(!fi||!n||n>20000)return 0;
  TR(10); suelta_tabla(); TR(11);
  F->pista=NEW(n*4);F->off=NEW(n*4);F->arch=NEW(n);F->donde=NEW(n*2); h=NEW(n*4);o=NEW(n*4);l.k=NEW(nt*12+4);l.nk=0;
  if(!F->pista||!F->off||!F->arch||!F->donde||!h||!o||!l.k){ suelta_tabla();FREE(h);FREE(o);FREE(l.k);return 0; }
  for(i=0;i<n;i++){ F->pista[i]=0;F->off[i]=~0u;F->arch[i]=0;F->donde[i]=-1;h[i]=hnom(db,fi[i]);o[i]=i; }
  for(g=n>>1;g;g>>=1)for(i=g;i<n;i++){ u32 v=o[i]; for(j=i;j>=g&&h[v]<h[o[j-g]];j-=g)o[j]=o[j-g]; o[j]=v; }
  TR(12); for(t=*(int**)(db+0x20),i=0;i<nt&&t;i++,t=(int*)t[1]){
    u32 k=hnom(db,t[13]),a=0,b=n; while(a<b){ u32 m=(a+b)>>1; if(h[o[m]]<k)a=m+1; else b=m; }
    if(k&&a<n&&h[o[a]]==k){ a=o[a]; if(!F->pista[a])F->pista[a]=(int)t; l.k[l.nk].lo=t[DBID/4];l.k[l.nk].hi=t[DBID/4+1];l.k[l.nk++].fila=a; }
  }
  for(g=l.nk>>1;g;g>>=1)for(i=g;i<l.nk;i++){ struct clave v=l.k[i]; for(j=i;j>=g&&(l.k[j-g].hi>v.hi||(l.k[j-g].hi==v.hi&&l.k[j-g].lo>v.lo));j-=g)l.k[j]=l.k[j-g]; l.k[j]=v; }
  FREE(h);FREE(o); F->n=n;F->filas=fi;F->nt=nt;F->db=db; TR(13); arte(&l); TR(14); FREE(l.k); return n;
}
/* ---- texturas: por columnas (x*TA+y): 128 filas de tapa y 32 de reflejo ya difuminado ---- */
/* cuanto se ve del reflejo, desde el suelo hacia abajo, en 1/512 */
static const u8 velo[TR_]={206,197,188,179,171,162,154,146,138,130,122,114,107,99,92,85,78,71,65,58,52,46,40,35,30,25,20,15,11,7,4,2};
static const u8 by[4][4]={{0,8,2,10},{12,4,14,6},{3,11,1,9},{15,7,13,5}};
__attribute__((noinline)) static void refleja(u16*d){
  int x,j;
  for(x=0;x<T;x++,d+=TA){ const u16*q=d+T-1; const u8*m=by[x&3];
    for(j=0;j<TR_;j++){ u32 c=*q--; int a=(velo[j]+m[j&3])>>4; c=(c|c<<16)&0x07e0f81f; c=((0x07e0f81fu<<5)+0x02008010u-(0x07e0f81fu-c)*a)>>5&0x07e0f81f; d[T+j]=c|c>>16; } }
}
__attribute__((noinline)) static void escala(const u16*s,int l,u16*d){
  int x,y,st=l<<9;
  for(x=0;x<T;x++){ int a=(x*st)>>16,b=a<l-1?a+1:a,v=0; const u16*p=s+a,*q=s+b;
    for(y=0;y<T;y++,v+=st){ int r=(v>>16)*l,w=(v>>16)<l-1?r+l:r; u32 e=avg(p[r],q[r]),f=avg(p[w],q[w]); *d++=avg(e,f); } d+=TR_; }
  refleja(d-T*TA);
}
FRIO static int hay(int i){ return i<0||i>=F->n||F->off[i]==~0u||F->donde[i]>=0; }
/* lee el arte original de un album en F->fuente; devuelve su lado o 0 */
FRIO static int trae(int i){
  int l; char r[40]; if(F->off[i]==~0u)return 0;
  l=F->arch[i]&0x80?200:100;
  if(F->fa!=F->arch[i]){ const char*p=rutat; int k=0,n=F->arch[i]&0x7f;
    if(F->fd)FCLOSE(F->fd); F->fd=F->fa=0; while((r[k]=p[k]))k++; r[k-1]=l==200?'9':'8'; r[k++]='_'; if(n>9){ int q=UDIV(n,10); r[k++]='0'+q; n-=q*10; } r[k++]='0'+n;
    for(p=".ithmb";(r[k]=*p);p++)k++; if(!(F->fd=abre(r))){F->off[i]=~0u;return 0;} F->fa=F->arch[i]; }
  if(FSEEK(F->fd,0,F->off[i],0,-1)<0||FREAD(F->fd,F->fuente,l*l*2)!=l*l*2){ F->off[i]=~0u; return 0; }
  return l;
}
/* carga una tapa; usa la ranura mas lejana. 1 si cargo */
FRIO static int carga(int i,int cerca){
  int s,m=-1,md=-1,d; u32 t0=USEC; int l;
  if(hay(i))return 0;
  for(s=0;s<F->ns;s++){ d=F->de[s]<0?0x7fffffff:F->de[s]-cerca; if(d<0)d=-d; if(d>md){md=d;m=s;} }
  d=i-cerca; if(d<0)d=-d; if(m<0||md<=d)return 0;
  if(F->de[m]>=0)F->donde[F->de[m]]=-1; F->de[m]=-1;
  if(!(l=trae(i)))return 0;
  escala(F->fuente,l,F->tex[m]); F->de[m]=i;F->donde[i]=m; 
#ifdef LENTO
  while(USEC-t0<LENTO);
#endif
  F->tcarga=USEC-t0;F->ncarga++; return 1;
}
/* la siguiente tapa que conviene tener: visibles primero, luego hacia donde se mueve */
FRIO static int siguiente(int c){
  int k,i,d=F->dir<0?-1:1,mx;
  for(k=0;k<=LADO+1;k++){ i=c+k*d; if(!hay(i))return i; i=c-k*d; if(!hay(i))return i; }
  mx=F->anima?(F->ab<256?VISTA:LADO)+5:F->ns>=F->n?F->n:(F->ns-LADO-2)>>1; /* girando solo lo que esta por entrar; quieto, todo lo demas */
  for(;k<mx;k++){ i=c+k*d; if(!hay(i))return i; if(!F->anima){ i=c-k*d; if(!hay(i))return i; } }
  return -1;
}
/* ---- dibujo ---- */
struct lugar{int x0,x1,h0,h1;};
static const short LX0[]={96,232,262,292,322,352},LX1[]={224,284,314,344,374,404},LH0[]={128,96,96,96,96,96},LH1[]={128,120,120,120,120,120};
/* giro rapido: tapas en perspectiva, en espejo desde el centro. El borde de afuera esta cerca (grande) y el
 * de adentro lejos (pequeno). Al cruzar el centro pasan de canto, nunca de frente */
#define TAPA_ 30       /* ancho de cada tapa de perfil */
#ifndef HUECO
#define HUECO 4        /* separacion entre tapas */
#endif
#define PASO (TAPA_+HUECO)
#define CERCA_ 124
#define LEJOS_ 96
FRIO static void lugar(int d,struct lugar*p){
  int k=d<0?-d:d,i=k>>8,f=k&255; struct lugar q; if(i>4){i=4;f=256;}
#define M(a) (a[i]+(((a[i+1]-a[i])*f)>>8))
  q.x0=M(LX0);q.x1=M(LX1);q.h0=M(LH0);q.h1=M(LH1);
  if(d<0){ p->x0=CW-q.x1;p->x1=CW-q.x0;p->h0=q.h1;p->h1=q.h0; } else *p=q;
  if(F->ab<256){ int e=d<0?-d:d,a=CW/2+(e*PASO>>8),b=e>256?a-TAPA_:CW/2+(e*HUECO>>8),l=e>64?LEJOS_:CERCA_-((CERCA_-LEJOS_)*e>>6),x0=b,x1=a-b<2?b+2:a,h0=l,h1=CERCA_;
    if(d<0){ x0=CW-x1;x1=CW-b;h0=CERCA_;h1=l; }
#define N(c) p->c=c+((p->c-c)*F->ab>>8);
    N(x0) N(x1) N(h0) N(h1) }
}
/* prepara las columnas de una tapa; la mas cercana al centro gana */
__attribute__((noinline)) static void tapa(const u16*t,const struct lugar*p,int lado){
  int w=p->x1-p->x0,c,e,us,hs,u,h; struct co*k; if(w<=0)return;
  us=UDIV(T<<16,w);hs=sdiv((p->h1-p->h0)<<16,w); c=p->x0<0?0:p->x0;e=p->x1>CW?CW:p->x1; u=(c-p->x0)*us;h=(p->h0<<16)+(c-p->x0)*hs;
  for(k=F->co+c;c<e;c++,k++,u+=us,h+=hs)if(!k->q){ k->q=t+(u>>16)*TA; k->hh=h>>16; k->vs=F->rec[h>>16]; k->arr=CY-(h>>17)-ARRIBA; k->lado=lado; }
}
#define ALT (FINREF-ARRIBA)
/* pinta de 8 en 8 columnas en un bufer que cabe en la cache y lo copia por filas */
__attribute__((noinline)) static void tiras(void){
  int x,i,y; u16*const t=F->tira; struct co*k=F->co; u32*d0=(u32*)(F->dst+ARRIBA*CW);
  for(x=0;x<CW;x+=8,d0+=4){
    u32*z=(u32*)t,*d=d0; for(i=ALT;i;i--,z+=4)z[0]=z[1]=z[2]=z[3]=BLANCO;
    for(i=0;i<8;i++,k++){
      const u16*q=k->q; int v=0,vs=k->vs,hh=k->hh,rl; u16*o; if(!q)continue;
      o=t+k->arr*8+i;
      rl=hh>>2; if(k->arr+hh+rl>ALT)rl=ALT-k->arr-hh;
#define PX(n) o[n*8]=q[v>>16];v+=vs;
#define PO(n) { u32 c=q[v>>16]; o[n*8]=((c>>1)&0x7bef)+((c>>2)&0x39e7);v+=vs; }
      if(k->lado){ for(y=hh>>2;y;y--,o+=32){ PO(0) PO(1) PO(2) PO(3) } for(y=hh&3;y;y--,o+=8)PO(0) if(v<T<<16)v=T<<16; }
      else rl+=hh;
      for(y=rl>>3;y;y--,o+=64){ PX(0) PX(1) PX(2) PX(3) PX(4) PX(5) PX(6) PX(7) } for(y=rl&7;y;y--,o+=8)PX(0)
    }
    z=(u32*)t; for(i=ALT;i;i--,z+=4,d+=CW/2){ u32 a=z[0],b=z[1],c=z[2],e=z[3]; d[0]=a;d[1]=b;d[2]=c;d[3]=e; }
  }
}
FRIO static void linea(const u16*s,int by,int y,int alto,const u8*rgb,int tipo){
  char t[240]; int i,n=0,r[4]; u32 g[20]; u8 fl[4];
  for(i=0;i<by>>1&&n<230;i++){ u32 c=s[i]; if(c<0x80)t[n++]=c; else if(c<0x800){t[n++]=0xc0|c>>6;t[n++]=0x80|(c&63);} else {t[n++]=0xe0|c>>12;t[n++]=0x80|(c>>6&63);t[n++]=0x80|(c&63);} }
  t[n]=0;
  GCINIT(g); g[7]=(u32)F->b; g[11]=g[12]=g[13]=g[14]=0; g[15]=CH;g[16]=CW;
  TR(20); ESTILO(F->view,tipo,(char*)g,(char*)fl); TR(21); COLOR(g,rgb); MODO(g,0x21);
  TR(22); r[0]=y;r[1]=8;r[2]=y+alto;r[3]=CW-8;
  TEXTO(g,t,*(u32*)IDIOMA,r,(signed char)fl[0],0,4);

}
FRIO static void rotulo(int i){
  static const u8 bl[4]={0,0,0,255},gr[4]={110,110,110,255}; u16 s[80]; int n=0,*t; u32*p=(u32*)(F->fb+Y1*CW),*o;
  F->b[1]=(u32)F->fb; /* se escribe aparte y se copia ya terminado: sin parpadeo */
  for(n=(CH-Y1)*CW/2;n;n--)*p++=BLANCO;
  POOL(F->db+0x138,F->filas[i],s,&n,160); linea(s,n,Y1,24,bl,TIPO_CEN);
  if((t=(int*)F->pista[i])){ n=0; POOL(F->db+0xe0,t[11],s,&n,160); linea(s,n,Y2,24,gr,TIPO_CEN); }
  if(F->dst!=F->fb){ F->fbpos=-1; F->b[1]=(u32)F->dst; p=(u32*)(F->fb+Y1*CW);o=(u32*)(F->dst+Y1*CW); for(n=(CH-Y1)*CW/2;n;n--)*o++=*p++; }
  F->texto=i;
}
/* ---- letra grande del giro rapido ---- */
#include "letras.h"
static const char LAT[]="AAAAAAACEEEEIIIIDNOOOOO#OUUUUYTS";
FRIO static int letra1(u32 c){
  if(c>='a'&&c<='z')return c-32; if(c>='A'&&c<='Z')return c;
  if(c>=0xc0&&c<0x100)return LAT[c&31]; if(c==0x152||c==0x153)return 'O';
  if(c>=0x430&&c<0x450)return c-32; return c<0x100||(c>=0x2000&&c<0x2100)?'#':c;
}
/* inicial del album i; con art=1, la que sigue al articulo (0 si no empieza por articulo) */
FRIO static int inicial(int i,int art){
  static const char ar[]="the \0a \0an \0el \0la \0los \0las \0un \0una \0"; const char*p=ar; u16 s[80]; int n=0,k;
  POOL(F->db+0x138,F->filas[i],s,&n,160); n>>=1; if(n<=0)return '#';
  if(!art)return letra1(s[0]);
  while(*p){ for(k=0;p[k]&&k<n&&((s[k]<'A'||s[k]>'Z')?s[k]:s[k]+32)==(u8)p[k];k++); if(!p[k]&&k<n)return letra1(s[k]); while(*p++); }
  return 0;
}
/* iTunes ordena sin el articulo y otros programas con el: se elige la que encaja con los vecinos */
FRIO static int letra(int c){
  int a=inicial(c,0),b=inicial(c,1),i,p=0,q=0x10000;
  if(!b||a==b)return a;
  for(i=c-1;i>=0&&i>c-9;i--)if(!inicial(i,1)){p=inicial(i,0);break;}
  for(i=c+1;i<F->n&&i<c+9;i++)if(!inicial(i,1)){q=inicial(i,0);break;}
  return (a<p||a>q)&&b>=p&&b<=q?b:a;
}
/* primer album de la letra siguiente (s=1) o de la anterior (s=-1) */
FRIO static int salta(int i,int s){
  int l=letra(i),j=i;
  if(s>0){ while(++j<F->n)if(letra(j)!=l)return j; return i; }
  while(j>0&&letra(j-1)==l)j--; if(j<i||!j)return j;
  l=letra(--j); while(j>0&&letra(j-1)==l)j--; return j;
}
/* un lado del contorno: suma su cobertura por filas (4 lecturas por pixel). x en 1/256, y en 1/256 de pixel */
FRIO static void lado_(short*ac,int xa,int ya,int xb,int yb){
  int s=32,y,x,i,f; if(ya==yb)return; if(ya>yb){ x=xa;xa=xb;xb=x; x=ya;ya=yb;yb=x; s=-32; }
  for(y=((ya+31)&~63)+32;y<yb;y+=64){ x=xa+sdiv((xb-xa)*(y-ya),yb-ya); if(x<0)x=0; i=(y>>8)*(CAJA+2)+(x>>8); f=x&255; ac[i]+=(s*(256-f))>>3; ac[i+1]+=(s*f)>>3; }
}
/* dibuja A-Z y # desde sus contornos en F->masc (0..128) */
FRIO static void traza(int l){
  const u8*d=LD+LO[l<'A'?0:l-64]; int w=(d[0]*ESC+511)>>8,h=(d[1]*ESC+255)>>8,c,i,j,n,a; short*ac; u8*m=F->masc;
  F->mw=w;F->mh=h;F->mo=(d[2]*ESC+128)>>8; n=(h+1)*(CAJA+2); if(!(ac=NEW(n*2))){ F->mw=F->mh=0; return; }
  for(i=0;i<n;i++)ac[i]=0;
  c=d[3]; d+=4;
  while(c--){ n=*d++; { int px=(d[0]&~1)*ESC,py=d[1]*ESC; 
      for(i=1;i<=n;i++){ const u8*q=d+2*(i<n?i:0); int x=(q[0]&~1)*ESC,y=q[1]*ESC;
        if(q[0]&1){ int e,f,ox=px,oy=py; i++; q=d+2*(i<n?i:0); e=(q[0]&~1)*ESC;f=q[1]*ESC;
          for(j=1;j<=8;j++){ int u=8-j,nx=(u*u*px+2*u*j*x+j*j*e)>>6,ny=(u*u*py+2*u*j*y+j*j*f)>>6; lado_(ac,ox,oy,nx,ny); ox=nx;oy=ny; }
          px=e;py=f; }
        else { lado_(ac,px,py,x,y); px=x;py=y; } } d+=2*n; } }
  for(j=0;j<h;j++)for(a=0,i=0;i<w;i++){ int k; a+=ac[j*(CAJA+2)+i]; k=(a<0?-a:a)>>5; *m++=k>128?128:k; }
  FREE(ac);
}
/* otros alfabetos: escribe la letra con la fuente del iPod en F->fb y la amplia en F->masc */
FRIO static void amplia(int l){
  static const u8 ne[4]={0,0,0,255}; u16 s[1]; u32*z=(u32*)(F->fb+Y1*CW); int i,x,y,x0=CW,x1=-1,y0=99,y1=-1,w,h,sw,st; u8*m=F->masc; u16*f=F->fb+Y1*CW;
  for(i=(CH-Y1)*CW/2;i;i--)*z++=BLANCO;
  F->b[1]=(u32)F->fb; s[0]=l; linea(s,2,Y1,CH-Y1,ne,TIPO_CEN); F->b[1]=(u32)F->dst; F->fbpos=-1;
  for(y=0;y<CH-Y1;y++)for(x=8;x<CW-8;x++)if((f[y*CW+x]&0x7e0)<0x500){ if(x<x0)x0=x; if(x>x1)x1=x; if(y<y0)y0=y; if(y>y1)y1=y; }
  F->mw=F->mh=F->mo=0; if(x1<0)return;
  w=x1-x0+1;h=y1-y0+1; F->mh=LETRA; sw=UDIV(w*LETRA,h); if(sw>CAJA-8){ sw=CAJA-8; F->mh=UDIV(h*sw,w); } F->mw=sw; st=UDIV(w<<8,sw);
  f+=(y0-1)*CW+x0-1;
#define G(p) (63-(((p)>>5)&63))
  for(y=0;y<F->mh;y++)for(x=0;x<sw;x++){ int u=x*st+(st>>1)+128,v=y*st+(st>>1)+128,a=u&255,b=v&255,c; const u16*q=f+(v>>8)*CW+(u>>8);
    /* suaviza la fase para que las esquinas no queden en escalera */
    c=(G(q[0])*(256-a)+G(q[1])*a)*(256-b)+(G(q[CW])*(256-a)+G(q[CW+1])*a)*b; c=(c>>14)-88; c=c*3>>1; *m++=c<0?0:c>128?128:c; }
}
/* cuadro con la letra en el sitio del titulo; aparece y se va con la animacion. Solo se repinta si cambia */
FRIO static void letrero(int c,int todo){
  static const u8 es[]={5,3,2,1,1}; int l,x,y,al=(200-F->ab)*184>>8,mx,my; if(al<=0||c<0||c>=F->n)return;
  l=letra(c); if(l==F->let&&al==F->la&&!todo)return;
  if(l!=F->let){ if(l<='Z')traza(l); else amplia(l); F->let=l; } F->la=todo?-1:al; F->todo=1;
  mx=(CAJA-F->mw+1)>>1;my=((CAJA-LETRA)>>1)-F->mo;
  for(y=0;y<CAJA;y++){ int r=y<CAJA-1-y?y:CAJA-1-y,e=r<5?es[r]:0; u16*o=F->dst+(Y1+(CH-Y1-CAJA)/2+y)*CW+(CW-CAJA)/2+e; const u8*m=y>=my&&y<my+F->mh?F->masc+(y-my)*F->mw-mx:0;
    for(x=e;x<CAJA-e;x++){ u32 k=0x07e0f81fu*((256-al)>>3)>>5&0x07e0f81f;
      if(m&&x>=mx&&x<mx+F->mw&&m[x]){ u32 g=(u32)(m[x]*al*57)>>15; k+=(0x07e0f81f-k)*g>>5&0x07e0f81f; } *o++=k|k>>16; } }
}
static void cuadro(u16*dst,int todo){
  int c=(F->pos+128)>>8,k,i; struct lugar p; u32*z=(u32*)dst;
  F->dst=dst; F->b[1]=(u32)dst; F->todo=todo;
  if(todo)for(i=ARRIBA*CW/2;i;i--)*z++=BLANCO;
  for(i=0;i<CW;i++)F->co[i].q=0;
  /* manda la mas cercana al centro */
  for(k=0;k<=2*VISTA;k++){ int d;
    i=k&1?c+((k+1)>>1):c-(k>>1);
    d=i*256-F->pos; if(i<0||i>=F->n)continue;
    lugar(d,&p); if(p.x0>=CW||p.x1<=0)continue;
#ifdef DBG
    if(!hay(i))F->vacias++;
#endif
    { int j=F->donde[i]; const u16*t=j>=0?F->tex[j]:F->vacia;
      /* saltando de letra en letra: mientras llega la tapa buena corre otra ya cargada, en vez de una vacia */
      if(j<0&&F->sal&&F->ns){ { u32 w=i*7; j=w-UDIV(w,F->ns)*F->ns; } { int u=F->ns; while(u--&&F->de[j]<0)if(++j==F->ns)j=0; } if(F->de[j]>=0)t=F->tex[j]; } tapa(t,&p,F->ab<128||d>128||d<-128); }
  }
  tiras();
  /* de perfil no hay texto debajo; la letra sale solo en la busqueda (-2) y se queda hasta que la tapa termina de abrirse */
  if(F->ab<200){ i=F->sal||(F->texto==-2&&!F->rap)?-2:-3; if(todo||F->texto!=i){ F->texto=i; z=(u32*)(dst+Y1*CW); for(i=(CH-Y1)*CW/2;i;i--)*z++=BLANCO; F->todo=1; todo=1; } if(F->texto==-2)letrero(F->meta,todo); }
  else if(todo||F->texto==-2||(c!=F->texto&&(F->pos==F->meta*256||USEC-F->ttx>200000))){ rotulo(c); F->ttx=USEC; F->todo=1; }
  F->nfr++;
}
/* ---- abrir y cerrar ---- */
FRIO static void suelta(void){
  int i; if(F->fd)FCLOSE(F->fd); F->fd=F->fa=0;
  for(i=0;i<NS;i++){ if(F->tex[i])FREE(F->tex[i]); F->tex[i]=0;F->de[i]=-1; } F->ns=0;
  FREE(F->vacia);FREE(F->fuente);FREE(F->fb);FREE(F->rec);FREE(F->co);FREE(F->tira);FREE(F->masc);F->masc=0; F->vacia=F->fuente=F->fb=F->tira=0;F->rec=0;F->co=0; F->listo=0; suelta_tabla();
}
FRIO static int abrir(void){
  int i,x,y,sel; u32*heap;
  if(F->listo&&!vigente())suelta();
  if(!F->listo){
    TR(1); if(!tabla())return 0; TR(2);
    F->fb=NEW(CW*CH*2);F->vacia=NEW(T*TA*2);F->fuente=NEW(80000);F->rec=NEW(132*4);F->co=NEW(CW*sizeof(struct co));F->tira=NEW(ALT*16);F->masc=NEW(CAJA*CAJA);F->let=0;
    if(!F->masc||!F->co||!F->tira||!F->fb||!F->vacia||!F->fuente||!F->rec){ suelta(); return 0; }
    for(i=0;i<NS&&i<F->n;i++){ heap=*(u32**)0x1081da00; if(heap[0]<RESERVA+T*TA*2||!(F->tex[i]=NEW(T*TA*2)))break; F->de[i]=-1; }
    F->ns=i; if(i<2*LADO+3&&i<F->n){ suelta(); return 0; }
    for(i=1;i<132;i++)F->rec[i]=UDIV(T<<16,i);
    for(x=0;x<T;x++)for(y=0;y<T;y++){ int c=0,a,b;
      int r=70-(y*40>>7),g=78-(y*44>>7),v=98-(y*54>>7);
      if(y>30&&y<98&&x>28&&x<102)for(a=0;a<2;a++)for(b=0;b<2;b++)c+=adentro((x*2+a)*5/4+110,(y*2+b)*5/4+160);
      r+=(170-r)*c>>2;g+=(176-g)*c>>2;v+=(190-v)*c>>2; F->vacia[x*TA+y]=(r>>3)<<11|(g>>2)<<5|v>>3; }
    refleja(F->vacia);
    for(i=0;i<17;i++)F->g[i]=0; for(i=0;i<48;i++)F->b[i]=0; for(i=0;i<26;i++)F->oy[i]=0; F->b[10]=(u32)F->oy;
    F->g[7]=(u32)F->b; F->b[1]=(u32)F->fb;F->b[2]=CW*2;F->b[3]=16;F->b[4]=4;F->b[5]=0x565;F->b[8]=CH;F->b[9]=CW;
    TR(3); F->listo=1;
    sel=*(int*)(((char**)F->lista)[0x29]+0x14);
    F->meta=((int*)F->lista)[0x2e]==F->n+1&&sel>0&&sel<=F->n?sel-1:0; F->pos=F->meta*256;
  }
  if(F->meta>=F->n)F->meta=0,F->pos=0;
  F->rueda=F->anima=F->rap=F->sal=0;F->ab=256;F->texto=-1;F->dir=1;
  while((i=siguiente(F->meta))>=0&&i-F->meta<=LADO&&F->meta-i<=LADO)if(!carga(i,F->meta))break;
  TR(4); cuadro(F->fb,1); F->fbpos=F->pos; F->rep=0; TR(5); return 1;
}
/* deja elegido en la lista el album del centro (sin tocar nada si ya lo esta) */
FRIO static int elegido(void){
  char*l=F->lista; int*f=(int*)P(l,0xa4);
  if(!f||((int*)l)[0x2e]!=F->n+1)return 0;
  if(f[5]!=F->meta+1)(*(void(**)(char*,int))(P(l,0)+0x138))(l,F->meta+1);
  return 1;
}
/* deja en Dercover, ya ampliada, la caratula del album del centro. todo=0: un trozo por llamada; 1 si esta lista */
FRIO int cf_prep(struct st*s,int todo){
  int l;
  if(F->prep!=F->meta+1){
    if((l=trae(F->meta)))poner(s,3,F->fuente,l,l,l); else poner(s,0,0,0,0,0);
    F->prep=F->meta+1; if(!todo)return 0; }
  while(s->esc){ if(bicubico(s->orig,s->big,&s->esc)){ s->esc=0; camino(s,1); } if(!todo)return 0; }
  s->fade=0; return 1;
}
/* un paso de animacion. devuelve 1 si cambio la imagen */
FRIO static int avanza(void){
  int c=(F->pos+128)>>8,d=F->meta*256-F->pos,i,dt,m,mx,s,e,ad=d<0?-d:d,ab=F->ab; u32 t=USEC;
  dt=UDIV(t-F->ult,1000); F->ult=t; if(!F->anima)dt=20; if(dt>100)dt=100;
  /* giro rapido: las tapas se quedan de perfil hasta que frena */
  /* el dedo baja de velocidad: se abre la tapa enseguida, sin recorrer lo atrasado. Si se solto, al ir llegando */
  if(F->rap&&t-F->tm>RITMO&&(ad<LENTO_||t-F->tw<RITMO)){
    F->rap=F->sal=F->vu=F->giro=0; for(i=0;i<4;i++)F->tq[i]=t;
    if(ad>512){ F->meta=c+(d>0?2:-2); if(F->meta<0)F->meta=0; if(F->meta>=F->n)F->meta=F->n-1; d=F->meta*256-F->pos; ad=d<0?-d:d; } }
  /* con la tapa central abierta: 30 % mas lento de uno en uno, 15 % si el dedo va algo mas rapido (paso gradual).
   * en el giro rapido, la velocidad completa */
  if(!F->rap){ i=ad<=280?197:ad>=380?223:197+((ad-280)*66>>8); if(!(dt=dt*i>>8))dt=1; }
  if(F->rap)ab-=dt*3>>1; else ab+=dt; if(ab<0)ab=0; if(ab>256)ab=256; if(ab!=F->ab){ F->ab=ab; F->fbpos=-1; e=1; } else e=0;
  if(!d&&e){ F->anima=1; cuadro(PANT,0); return 1; }
  if(!d){ F->anima=0; if(F->texto!=F->meta||F->rep){ F->rep=0; F->quieto=t; cuadro(PANT,1); return 1; }
    if(elegido()){ i=siguiente(c);
      if(i<0||i-c>LADO+1||c-i>LADO+1){ if(t-F->quieto<250000||!cf_prep(S,0))return 0; } /* lista por si se abre este album */
      if(i<0||!carga(i,c))F->duerme=1; }
    return 0; }
  F->anima=1; F->dir=d; s=d>0?1:-1;
  if(F->sal){ if((i=siguiente(F->meta))>=0)carga(i,F->meta); }
  else if((i=siguiente(c))>=0&&(d>200||d<-200||(i-c<=LADO+1&&c-i<=LADO+1)))carga(i,c); /* al llegar no se lee nada que no haga falta */
  m=sdiv(d*dt,TAU); mx=(F->rap?20:VMAX)*dt>>2; if(m>mx)m=mx; if(m<-mx)m=-mx;
  i=(dt>>4)+1; m+=d>0?i:-i; if(d>0?m>d:m<d)m=d; /* frena hasta 1 pixel por cuadro antes de parar */
  /* tope: solo avanza hasta donde todas las tapas visibles ya estan en memoria */
  mx=F->ab<256?VISTA:LADO; for(e=c,i=0;i<mx+4&&hay(e+s);i++)e+=s;
  e=(e-s*mx)*256; if(i<mx+4&&!F->sal){ if(d>0&&F->pos+m>e)m=e>F->pos?e-F->pos:0; if(d<0&&F->pos+m<e)m=e<F->pos?e-F->pos:0; }
  if(!m){ F->falta++; if(ab==0||ab==256)return 0; }
  F->pos+=m; cuadro(PANT,0); return 1;
}
/* lo llama el firmware cuando repinta la pantalla */
FRIO static void copia_fb(void){ u32*a=(u32*)PANT,*b=(u32*)F->fb; int i; for(i=CW*CH/2;i;i--)*a++=*b++; }
FRIO void cf_pinta(char*v){
  u32 gc[20]; if(!F->fb||!F->listo)return;
  if(F->fbpos!=F->pos){ cuadro(F->fb,1); F->fbpos=F->pos; F->rep=1; F->duerme=0; F->texto=-1; F->ttx=USEC-300000; } /* luego se rehace la pantalla entera */
  F->b[1]=(u32)F->fb;
  if(I(v,0x5c)){ copia_fb(); F->duerme=0; return; } /* vista aun sin ensanchar */
  GCINIT(gc); GCVIEW(v,gc); *((u8*)gc+0x10)=0; F->nueva=0; BLIT(gc,F->g,(int*)&F->b[6],(int*)&F->b[6]);
}
/* manda a la pantalla solo las filas que cambiaron, con los mismos pasos que usa el firmware */
FRIO static void envia(void){
  int r[4]; void*v; int c=*(int*)CAPA;
  if(*(u8*)PENDE)VOLCAR();
  r[0]=24+(F->todo?0:ARRIBA);r[1]=0;r[2]=F->todo?H:24+FINREF;r[3]=CW; v=SERVIDOR(); TOMAR(v,c); SUCIO(v,c,r); MANDAR(v,c);
}
/* el firmware puede devolver la vista a su sitio original (p. ej. al volver de la pantalla de carga): se mira siempre el real */
FRIO static void marco(char*v,int cf){
  int r[4]; r[0]=cf?24:0;r[1]=cf?0:W;r[2]=H;r[3]=320;
  if(I(v,0x5c)!=r[1]){ (*(void(**)(char*,int*,int))(P(v,0)+0x64))(v,r,0); INVAL(v); }
}
FRIO void cf_paso(void){
  u32 t=USEC; marco(F->view,1);
  if(avanza()){ envia(); F->tfr=USEC-t; }
}
FRIO void cf_cierra_arch(void){ if(F->fd)FCLOSE(F->fd); F->fd=F->fa=0; }
FRIO void cf_libera(void){ if(!F->on&&!F->ses&&F->fb)suelta(); }
/* cambio de pantalla: 1 si la nueva es Cover Flow */
FRIO int cf_vis(struct st*s,char*v,int id){
  char*l; if(F->on&&id==ALB)return 1;
  if(id==ALB&&(F->pend||F->ses)&&s->view&&(l=hijo(v,V_ALB))&&(l=hijo(l,LISTA))){
    F->lista=l;F->view=s->view;F->pend=0;
    if(abrir()){ F->ses=F->on=F->nueva=1;F->duerme=F->sale=F->hin=0; F->per=15; TPERIOD(s->timer,15); TSTART(s->timer); s->run=1; marco(s->view,1); return 1; }
    F->ses=0; /* sin albumes o sin memoria: queda la lista Albums normal */
  }
  if(id==24430&&F->ses){ F->ses=0; F->sale=20; } /* menu principal: devuelve la memoria */
  if(F->on){ int i; u32*a=(u32*)F->fb,*b=(u32*)PANT; for(i=CW*CH/2;i;i--)*a++=*b++; F->b[1]=(u32)F->fb; /* guarda lo que se ve para la salida */
    if(F->ses&&id!=CARGA)F->lid=id; /* la lista de canciones del album */
    F->on=0;F->sale=20;F->hin=0; TPERIOD(s->timer,MS); TSTART(s->timer); s->run=1; marco(F->view,0); }
  return 0;
}
/* eventos de la lista Albums mientras se ve Cover Flow */
/* la lista real vive detras de Cover Flow: no se pinta. Si le toca antes que a la vista de Cover Flow, pone ya la imagen buena */
FRIO void h_dlis(char*l,void*a,void*b,void*c){
  struct st*s=S;
  if(!F->on||l!=F->lista||!s||s->tapa){ DLISTA(l,a,b,c); return; }
  if(F->nueva&&!(s->tr&&(s->hb>40||s->hb<-40))&&F->fb&&F->listo){ if(F->fbpos!=F->pos){ cuadro(F->fb,1); F->fbpos=F->pos; F->rep=1; F->texto=-1; } copia_fb(); }
}
FRIO int h_list(char*l,int*ev,void*a,int b){
#ifdef TRAZA
  extern void LG(u32,u32,u32,u32); if(F->on)if(ev[1]!=0xd)LG(4,ev[1],ev[2],ev[4]);
#endif
  struct st*s=S; int t=ev[1],n;
  if(!F->on||l!=F->lista||!s||s->tapa)return EVLISTA(l,ev,a,b);
  if(t==9)return 1;
  if(t==0xf){
#ifdef DBGLUZ
    F->tab=USEC;
#endif
    if(F->ui)ACTIVO(F->ui,0); /* la rueda renueva la luz */
    if(!F->listo)return 1;
    { u32 t=USEC; /* cuenta vueltas enteras, seguidas y rapidas, en un mismo sentido */
      /* de perfil si los ultimos 2, 3 o 4 cuartos de vuelta tardaron menos que esto: un aceleron, o un ritmo constante en el
       * que la tapa central, abierta, ya no se distingue y deja una sombra cuadrada en medio */
      static const u32 lim[4]={0,700000,1500000,2400000}; int i,v=ev[3]>0?ev[3]:-ev[3];
      n=(ev[3]^F->sent)<0; if(n)F->rueda=0; if(n||t-F->tw>PAUSA){ F->giro=F->vu=0; F->tg=F->tm=t; for(i=0;i<4;i++)F->tq[i]=t; }
      F->tw=t; F->sent=ev[3]; F->giro+=v; if((F->pa+=v)>=6){ F->pa=0; F->tm=t; }
      if(!F->rap){ if(F->giro>=CUARTO){ F->giro-=CUARTO; F->vu++; v=F->meta*256-F->pos;
          if(v>LENTO_||v<-LENTO_)for(i=1;i<4;i++)if(F->vu>i&&t-F->tq[i]<lim[i])F->rap=1; /* en la ultima tapa ya no hay adonde girar */
          for(i=3;i;i--)F->tq[i]=F->tq[i-1]; F->tq[0]=t; if(F->rap){ F->giro=F->vu=0; F->tg=t; } } }
      else if(F->giro>=VUELTA){ F->giro-=VUELTA; F->vu=t-F->tg<SIGUE?F->vu+1:0; F->tg=t; if(F->vu>=V_LETRAS)F->sal=1; } }
    F->rueda+=ev[3];
    if(F->sal){ n=sdiv(F->rueda,PASOL); F->rueda-=n*PASOL;
      if(n){ int m=salta(F->meta,n>0?1:-1),d=m*256-F->pos; if(m!=F->meta){ F->meta=m; CLIC(1);
          /* las cartas siguen corriendo: se acerca a 6 de la letra nueva */
          if(d>6*256||d<-6*256)F->pos=(m+(d>0?-6:5))*256+(F->pos&255); if(F->pos<0)F->pos=0; if(F->pos>(F->n-1)*256)F->pos=(F->n-1)*256; } }
      return 1; }
    n=sdiv(F->rueda,6); F->rueda-=n*6;
    if(n){ int m=F->meta+n,p=(F->pos+128)>>8; if(m>p+7)m=p+7; if(m<p-7)m=p-7; if(m>=F->n)m=F->n-1; if(m<0)m=0;
      if(m!=F->meta){ F->meta=m; CLIC(1); if(!F->anima)F->ult=USEC; F->duerme=0; if(!s->run){ s->run=1; TSTART(s->timer); } } }
    return 1;
  }
  if(t==4){
    int k=(ev[4]>>16)&0xff;
    if(F->listo&&F->rap&&!F->sal&&k!=0x6e)F->meta=(F->pos+128)>>8; /* en pleno giro vale la tapa que se ve en el centro */
    if(k==0x6f){ if(!F->listo)return 1; elegido(); } /* el firmware abre la fila elegida al soltar el boton */
    else if(k==0x6e)F->ses=0;
    else if(F->listo)elegido(); /* Play: se decide al soltar (suena_ya) */
  }
  return EVLISTA(l,ev,a,b);
}
#ifdef TRAZA
extern void LG(u32,u32,u32,u32);
#endif
/* lo que esta cargado para sonar: 0 nada, 1 el album del centro, 2 otro */
FRIO static int cargado(void){
  char*o=P(P(P(P(PROV,0x1c),L_REP),4),0x2a4); int*c=(int*)F->pista[F->meta];
  if(!o)return 0;
  return c&&(o=P(o,0x20))&&hnom(F->db,((int*)o)[13])==hnom(F->db,c[13])?1:2;
}
/* Play en Cover Flow. El guion del firmware pausa si algo suena, y si no, reproduce desde el principio la lista elegida.
 * Si suena otro album se pausa antes (al soltar el boton), y asi arranca el del centro */
int h_ui(void*u,int*ev){
  F->ui=u;
#ifdef TRAZA
  if(ev[1]>3&&ev[1]<8)LG(8,ev[1],ev[4],((u8*)u)[0x44]);
#endif
  if(F->on&&F->listo&&ev[1]==7&&(ev[4]>>16&0xff)==16&&cargado()==2&&PSTATE(P(PROV,0x1c))==1)ALTERNA(PROV);
  return EVUI(u,ev); }
/* y si el del centro estaba en pausa, sigue donde iba en vez de empezar otra vez */
FRIO int h_play(void){ if(!F->on||!F->listo||cargado()!=1)return 0; ALTERNA(PROV); return 1; }
FRIO int h_act(char*l,int fila){
  char*d=P(l,0x144),*i; F->pend=F->ses=0;
  if(d&&(i=ITEM(d,fila))&&(i=P(i,0x10))&&*(s16*)(i+0x14)==IDCF)F->pend=1; else if(F->listo&&!F->on)F->sale=20;
  return ACTIVA(l,fila);
}
FRIO void*h_res(char*p,u32 t,int id){
  if(t==0x53747220&&((u16)id==IDCF||((s16)id==TITULO&&(F->pend||F->on))))return (void*)nombre;
  return RESNEXT(p,t,id);
}

/* Ampliacion bicubica (Mitchell) de 200x200 a 300x300 con tramado ordenado: de cada 2x2 pixeles
 * salen 3x3, con fases 5/6, 1/2 y 1/6. *e = fila+1; 1 al terminar */
int bicubico(const u16*s,u16*d,int*e){
  short l[612]; int y0=*e-1,y1=y0+40,y,k,x,c,Y=y0*3>>1;
  if(y1>200)y1=200;
  d+=Y*300;
  for(y=y0;y<y1;y+=2){
    const u16*b=s+y*200,*a=y?b-200:b,*g=b+200,*h=y<198?g+200:g;
    for(k=0;k<3;k++,Y++){
      short*o=l+3; const u8*t=by[Y&3]; int X=0;
      for(x=0;x<200;x++,o+=3){ int A0=a[x],B0=b[x],G0=g[x],H0=h[x];
#define CA(v,j) (j==0?(v)>>11:j==1?((v)>>5)&63:(v)&31)
#define VE(j) o[j]=k==1?17*(CA(B0,j)+CA(G0,j))-CA(A0,j)-CA(H0,j):k?26*CA(G0,j)+6*CA(H0,j):6*CA(A0,j)+26*CA(B0,j);
        VE(0) VE(1) VE(2) }
      for(c=0;c<3;c++){ l[c]=l[c+3]; o[c]=o[c-3]; }
      o=l+3;
      for(x=0;x<200;x+=2,o+=6){ int n,v[3],w[3],z[3],q=t[X&3]*64+32,u=t[(X+1)&3]*64+32,i=t[(X+2)&3]*64+32; X+=3;
        for(n=0;n<3;n++){ int mx=n==1?63:31,r,A1=o[n-3],B1=o[n],G1=o[n+3],H1=o[n+6];
          r=(6*A1+26*B1+q)>>10; v[n]=r>mx?mx:r<0?0:r; r=(17*(B1+G1)-A1-H1+u)>>10; w[n]=r<0?0:r>mx?mx:r; r=(26*G1+6*H1+i)>>10; z[n]=r>mx?mx:r<0?0:r; }
        *d++=v[0]<<11|v[1]<<5|v[2]; *d++=w[0]<<11|w[1]<<5|w[2]; *d++=z[0]<<11|z[1]<<5|z[2]; }
    }
  }
  *e=y1+1; return y1==200;
}
_Static_assert(sizeof(struct cf)<=2400,"cf");
