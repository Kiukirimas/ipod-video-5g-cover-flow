/* Panel de caratula, menus a media pantalla y transiciones. Licencia: GPL-2.0-or-later. */
#include "comun.h"
#include "cf.h"
#ifdef TRAZA
extern u32 REG[]; void LG(u32 t,u32 a,u32 b,u32 c){ u32 k=REG[0],*r=REG+1+(k-UDIV(k,118)*118)*5; r[0]=t;r[1]=a;r[2]=b;r[3]=c;r[4]=USEC; REG[0]=k+1; }
#endif
B u32 rnd(struct st*s,u32 m){ s->rnd=s->rnd*1103515245u+12345u; return ((s->rnd>>16)*m)>>16; }
B u32 huella(const u16*p,int n){ u32 k=5381; int i; n=n>>6; for(i=0;i<64;i++)k=k*33+p[i*n+(i&7)]; return k; } /* 64 puntos de toda la imagen */

/* ventana de 160x240 dentro de la imagen de 300x300, a cuartos de pixel. De dos en dos pixeles por palabra: primero a lo ancho
 * y luego a lo alto; un promedio redondea hacia arriba y el otro hacia abajo para que el brillo no cambie entre cuadros */
#define SUB(a,b) (((a)|(b))-((((a)^(b))&0xf7def7deu)>>1))
#define BAJ(a,b) (((a)&(b))+((((a)^(b))&0xf7def7deu)>>1))
static inline __attribute__((always_inline)) u32 mez(u32 a,u32 b,int f){ u32 m; if(!f)return a; m=SUB(a,b); return f==2?m:f==1?BAJ(a,m):BAJ(b,m); }
static inline __attribute__((always_inline)) void pasa(const u32*p,u32*o,int i,int f){
  int x; u32 a=*p++,b,c; for(x=W/2;x;x--,a=b){ b=*p++; c=a>>16|b<<16; *o++=i?mez(c,b,f):mez(a,c,f); }
}
A void fila(const u16*p,u32*o,int f){
  const u32*q=(const u32*)((u32)p&~3u); int i=((u32)p>>1)&1;
  if(i){ if(f==0)pasa(q,o,1,0); else if(f==1)pasa(q,o,1,1); else if(f==2)pasa(q,o,1,2); else pasa(q,o,1,3); }
  else { if(f==0)pasa(q,o,0,0); else if(f==1)pasa(q,o,0,1); else if(f==2)pasa(q,o,0,2); else pasa(q,o,0,3); }
}
A void ventana(struct st*s,u16*d,int f){
  const u16*q=s->prev,*p=s->big+(s->y>>16)*BIG+(s->x>>16); u32*o=(u32*)d,*a=s->fil,*b=a+W/2,*t; int y,x,fx=(s->x>>14)&3,fy=(s->y>>14)&3;
  if(fy)fila(p,a,fx);
  for(y=H;y;y--,o+=W/2){
    if(!fy){ fila(p,o,fx); p+=BIG; }
    else {
      p+=BIG; fila(p,b,fx);
      if(fy==2)for(x=0;x<W/2;x++)o[x]=BAJ(a[x],b[x]);
      else { const u32*c=fy==1?a:b; for(x=0;x<W/2;x++){ u32 m=BAJ(a[x],b[x]); o[x]=SUB(c[x],m); } }
      t=a;a=b;b=t;
    }
    if(f){ u16*e=(u16*)o; for(x=W;x;x--){ u32 n=*e,v=*q++; n=(n|n<<16)&0x07e0f81f; v=(v|v<<16)&0x07e0f81f; v=(v+(((n-v)*f)>>4))&0x07e0f81f; *e++=v|v>>16; } }
  }
}
/* sombra del menu sobre la caratula */
C void sombra(u16*o){
  int x,y; for(y=H;y;y--,o+=W) for(x=0;x<11;x++){ u32 v=o[x],k=32-(((11-x)*(11-x))*20>>7); v=(v|v<<16)&0x07e0f81f; v=((v*k)>>5)&0x07e0f81f; o[x]=v|v>>16; }
}
/* copia la caratula a 200x200 recortando al centro */
A void copia(struct st*s,const u16*p,int st,int w,int h){
  u16*o=s->orig; int x,y,m=w<h?w:h; u32 k=UDIV(m<<16,200),v; p+=((h-m)>>1)*st+((w-m)>>1);
  for(y=0,v=0;y<200;y++,v+=k){ const u16*a=p+(v>>16)*st; u32 u=0; for(x=200;x;x--,u+=k)*o++=a[u>>16]; }
}
B int adentro(int x,int y){ /* nota musical, en tercios de pixel */
  int k,b;
  for(k=0;k<2;k++){
    int ex=x-(174+k*132),ey=y-(405-k*30); ex+=ey>>1;
    if(ex*ex*4+ey*ey*9<37*37*4)return 1;
    b=x-(201+k*132); if(b>=0&&b<12&&y<405-k*30&&y>228-k*30)return 1;
  }
  b=x-201; if(b>=0&&b<144){ b=y-228+(b*30>>7); if(b>=0&&b<39)return 1; }
  return 0;
}
A void fija(struct st*s){
  int x,y,i,j; u16*o=s->big;
  for(y=0;y<H;y++,o+=BIG) for(x=0;x<W;x++){
    int c=0,t=y,r=150-(t*95>>8),g=168-(t*105>>8),b=212-(t*108>>8);
    if(y>65&&y<150&&x>38&&x<122) for(i=0;i<3;i++)for(j=0;j<3;j++)c+=adentro(x*3+i,y*3+j);
    r+=(235-r)*c*7>>6; g+=(240-g)*c*7>>6; b+=(252-b)*c*7>>6;
    o[x]=(r>>3)<<11|(g>>2)<<5|b>>3;
  }
}
/* elige el siguiente recorrido; siempre en diagonal y hasta un borde */
C void camino(struct st*s,int nuevo){
  int x=s->x>>16,y=s->y>>16,tx,ty,n,m;
  if(nuevo){ s->ud^=1; x=rnd(s,2)?RX:0; y=s->ud?0:RY; tx=RX-x; ty=RY-y; s->x=x<<16;s->y=y<<16; }
  else if(rnd(s,2)){ tx=x<RX/2?RX:0; do{ty=rnd(s,RY+1);m=ty-y;}while(m<RY/3&&m>-RY/3); }
  else { ty=y<RY/2?RY:0; do{tx=rnd(s,RX+1);m=tx-x;}while(m<RX/3&&m>-RX/3); }
  tx-=x;ty-=y; n=tx<0?-tx:tx; m=ty<0?-ty:ty; if(m>n)n=m; n*=2*GOLPE; /* medio pixel por golpe; n y los pasos, en ms */
  s->dx=tx<0?-(int)UDIV(-tx<<16,n):(int)UDIV(tx<<16,n);
  s->dy=ty<0?-(int)UDIV(-ty<<16,n):(int)UDIV(ty<<16,n);
  s->x=(x<<16)+0x2000;s->y=(y<<16)+0x2000; /* redondeo a cuartos */
  s->n=n;s->pause=0;
}
/* caratula nueva: congela lo que se ve, la amplia por partes y entra con fundido */
B void poner(struct st*s,int src,const u16*p,int st,int w,int h){
  if(!s->esc)ventana(s,s->prev,s->fade);
  s->src=src; s->n=s->pause=0; F->prep=0;
  if(!src){ s->esc=0; s->x=s->y=0; fija(s); s->fade=1; return; }
  s->key=huella(p,st*h); copia(s,p,st,w,h); s->esc=1; s->fade=0;
}
C int vista(struct st*s,u32 k){ int i; if(k==s->key)return 1; for(i=0;i<4;i++)if(s->hist[i]==k)return 1; return 0; }
C void cierra(struct st*s){ if(s->fd)FCLOSE(s->fd); s->fd=0; s->lee=0; }
/* deja lista en memoria la siguiente caratula al azar */
C void leer(struct st*s){
  int t,r; u16*q; u32 k;
  if(s->fail){ s->fail--; return; }
  if(!s->fd){ t=FOPEN(0,ruta,1,0x400); if((u32)(t+0x27)<0x27){ s->fail=300; return; } s->fd=t; }
  q=s->pool[s->npool]; if(!q)q=s->pool[s->npool]=NEW(80000);
  if(!q){ s->fail=300; return; }
  /* por trozos, uno por golpe, para no frenar el menu */
  if(!s->lee){ s->cual=rnd(s,s->mx); if((FSEEK(s->fd,0,s->cual*80000,0,-1)|0)<0)goto mal; }
  if(FREAD(s->fd,(u8*)q+s->lee,TROZO)!=TROZO)goto mal;
  if((s->lee+=TROZO)<80000)return;
  s->lee=0; k=huella(q,40000);
  for(t=r=0;t<s->npool;t++)r|=huella(s->pool[t],40000)==k;
  if((vista(s,k)||r)&&++s->left<12)return; /* sin repetir las ultimas */
  s->left=0; s->npool++; return;
mal:
  r=s->cual; s->lee=0; if(r)s->mx=r; else { cierra(s); s->fail=300; }
}
C int otra(struct st*s){
  u16*q=s->pool[0]; int i; if(!s->npool)return 0;
  for(i=3;i;i--)s->hist[i]=s->hist[i-1]; s->hist[0]=s->key;
  poner(s,2,q,200,200,200);
  for(i=1;i<NP;i++)s->pool[i-1]=s->pool[i]; s->pool[NP-1]=q; s->npool--; s->lee=0; return 1;
}
/* mira que suena; si cambio la caratula, la pide */
A void mira(struct st*s){
  char*pr=PROV;
    s->playing=pr&&P(pr,0x1c)&&PSTATE(P(pr,0x1c))==1; /* 2 = en pausa */
    if(s->playing)s->calla=0; else s->calla++;
    if(s->playing){
      u32*m=GETRES(pr,0x44726177,25544); if(s->fd)cierra(s);
      if(m&&m[1]&&(u16)m[5]==0x565){ s->noart=0; if((s->src!=1&&s->src!=3)||huella((u16*)m[1],(m[2]>>1)*(m[8]-m[6]))!=s->key)poner(s,1,(u16*)m[1],m[2]>>1,m[9]-m[7],m[8]-m[6]); else s->src=1; }
      else if(++s->noart>7&&s->src)poner(s,0,0,0,0,0);
    }
}
/* deja la caratula ya ampliada para que pueda entrar pegada al menu. No se hace antes, durante Now
 * Playing, porque pedir la caratula alli puede dejar en blanco la de esa pantalla */
A void prepara(struct st*s){
  mira(s);
  while(s->esc)if(bicubico(s->orig,s->big,&s->esc)){ s->esc=0; camino(s,1); }
  s->fade=0;
}
A int paso(struct st*s){
  int c=0; u32 t=USEC,dt=UDIV(t-s->ta,1000); if(dt>100)dt=MS; s->ta=t;
  /* el movimiento va por tiempo, en cada cuadro */
  if(s->n&&!s->esc){ int m=s->n>(int)dt?(int)dt:s->n; s->x+=s->dx*m; s->y+=s->dy*m; c=1; if(!(s->n-=m))s->pause=s->src==1?50:25; }
  if((s->ac+=dt)<GOLPE)return c;
  s->ac-=GOLPE; /* lo demas, a golpes de 60 ms */
  if(!s->sel&&!s->div--){ s->div=3; mira(s); }
  /* entre una cancion y otra el firmware dice por un instante que no suena nada: esperar antes de pasar a otra caratula */
  if(!s->sel&&!s->playing&&(!(s->src&1)||s->calla>4)){ /* sel: lista abierta desde Cover Flow, se queda su album */
    /* lee con la imagen quieta, y de varias en varias: un disco duro puede descansar entre tandas */
    if(s->npool<1)s->llena=1; if(s->npool>=NP)s->llena=0;
    if(s->llena&&!s->esc&&(s->pause||s->src!=2))leer(s);
    if(s->src!=2&&!otra(s)&&s->src&&s->fail)poner(s,0,0,0,0,0);
  }
  if(s->esc){ if(!bicubico(s->orig,s->big,&s->esc))return 0; s->esc=0; camino(s,1); s->fade=1; return 1; }
  if(s->fade){ if(++s->fade>15)s->fade=0; c=1; }
  if(s->pause&&!(s->llena&&s->pause==1&&!s->sel&&!s->playing&&!s->fail&&!s->npool)&&!--s->pause){ if(s->src==1||s->sel)camino(s,0); else if(s->src==2&&!otra(s))camino(s,0); c=1; }
  return c;
}
D void corre(struct st*s,int ms){ TPERIOD(s->timer,ms); TSTART(s->timer); s->run=1; }
/* fin de una transicion entre menu y pantalla completa */
D void fin(struct st*s){
  s->tr=0;
  if(s->mode){ if(s->sw)I(s->sw,0x64)=I(s->sw,0x174)=W; corre(s,MS); if(s->view)INVAL(s->view); }
  else if(F->on)INVAL(F->view);
}
A int h_event(void*o,const u32*ev){
  struct st*s=S; int c;
  if(ev[1]!=9||!s||ev[2]!=(u32)s->timer)return EVNEXT(o,ev);
  if(s->tr&&USEC-s->tt>900000)fin(s);
  if(s->tr&&!s->tapa){ TSTART(s->timer); return 1; }
  if(F->on&&!s->tapa){ if(LUZ)cf_paso(); if(F->on&&F->duerme){ s->run=0; return 1; } if(F->per!=(F->anima?2:15)){ F->per=F->anima?2:15; TPERIOD(s->timer,F->per); } TSTART(s->timer); return 1; }
  if(F->sale){ F->sale=0; cf_libera(); }
  if(!s->mode||!s->view||s->tapa){ s->run=0; return 1; }
  c=LUZ&&paso(s);
  if(c)INVAL(s->view);
  TSTART(s->timer); return 1;
}
/* imagen del panel: caratula + sombra; blanco si algo tapa los menus */
A void compone(struct st*s){
  u16*o=s->buf; int x;
  if(s->tapa){ for(x=W*H;x;x--)*o++=0xffff; return; }
  if(s->esc){ u32*a=(u32*)s->buf; const u32*b=(const u32*)s->prev; for(x=W*H/2;x;x--)*a++=*b++; }
  else ventana(s,s->buf,s->fade);
  sombra(s->buf);
}
A void h_draw(char*v,void*a,void*b){
  struct st*s=S; u32 gc[20];
  if(!(I(v,0x20)&FLAG)){ DRAW(v,a,b); return; }
  if(!s)return;
#ifdef TRAZA
  LG(2,F->on,s->mode,s->hb);
#endif
  s->view=v;
  if(s->tr&&!s->tapa){ if(s->hb>40||s->hb<-40)return; fin(s); } /* durante el barrido solo dibuja la transicion */
  if(F->on&&!s->tapa){ if(!s->run)corre(s,15); cf_pinta(v); return; }
  if(!s->mode)return;
  if(!s->run&&!s->tapa){ s->run=1; TSTART(s->timer); }
  compone(s);
  GCINIT(gc); GCVIEW(v,gc); *((u8*)gc+0x10)=0;
  BLIT(gc,s->g,(int*)&s->b[6],(int*)&s->b[6]);
}
D void h_init(void*own,void*t,int a,int b){
  struct st*s=NEW(sizeof*s); u32*q=(u32*)s; u32 i;
  TMAKE(own,t,a,b); if(!s)return;
  for(i=0;i<sizeof*s/4;i++)q[i]=0;
  s->big=NEW(BIG*BIG*2);s->prev=NEW(W*H*2);s->fil=NEW(W*4);s->buf=NEW(W*H*2);s->orig=NEW(80000); if(!s->big||!s->prev||!s->fil||!s->buf||!s->orig)return;
  s->g[7]=(u32)s->b; s->b[1]=(u32)s->buf;s->b[2]=W*2;s->b[3]=16;s->b[4]=4;s->b[5]=0x565;s->b[8]=H;s->b[9]=W;
  s->rnd=USEC; s->mx=8192; fija(s);
  TMAKE(own,s->timer,0,0); TPERIOD(s->timer,MS); S=s;
}
D char*hijo(char*v,int id){ u32 it[2]; char*h; ITB(it,v+0x78); while(ITN(it,&h))if(ID(h)==id)return h; return 0; }
/* barra superior: en los menus, titulo a la izquierda e iconos junto a la bateria */
#define IZQ 0x3c
#define DER 0x54
D void barra(char*t,int m){
  char*h; u32 it[2];
  I(t,0x50)=m?0x80000004:0x80000002; I(t,0x54)=m?W:0;
  if((h=hijo(t,V_TITULO))){ char*k; I(h,IZQ)=m?6:40; I(h,DER)=m?-58:-40;
    ITB(it,h+0x78); while(ITN(it,&k))if(I(k,0)==C_ETIQ&&I(k,0xc8)==(m?TIPO_CEN:TIPO_IZQ)){ I(k,0xc8)=m?TIPO_IZQ:TIPO_CEN; ESTILO(k,I(k,0xc8),k+0x74,k+0xb9); } }
  if((h=hijo(t,25563)))I(h,IZQ)=m?106:2;
  if((h=hijo(t,25550)))I(h,IZQ)=m?106:5;
  if((h=hijo(t,24515))){ I(h,0x38)=m?0x80000002:0x400; I(h,IZQ)=m?88:1; }
}
D void h_vis(char*v,int on){
  struct st*s=S; char*p; int m=0,r[4],id,era=F->on; const u16*q;
  if(!on||!s||!(p=P(v,0x10))||I(p,0)!=C_MARCO)return;
  if(ID(p)==V_TAPADA){ s->tapa=ID(v)!=V_MENUS; if(s->tapa){ cf_cierra_arch(); cierra(s); } if(!s->tapa&&s->view)INVAL(s->view); } /* cronometro, candado... tapan los menus */
  if(ID(p)!=24085)return;
#ifdef TRAZA
  LG(3,ID(v),F->on,s->mode);
#endif
  id=ID(v); for(q=menus;*q;q++)if(*q==id)m=1;
  if(cf_vis(s,v,id))m=0;
  s->sw=p; s->mode=m;
  if(!m){ cierra(s); if(!F->on)cf_cierra_arch(); } /* sin archivos abiertos fuera de los menus: con USB el firmware espera a que se cierren todos */
  if(id!=s->vid){ int c=id==CARGA||s->vid==CARGA; s->vid=id; s->tr=0; s->sel=m&&F->ses&&F->listo&&id==F->lid;
    if(c){ if(m){ if(s->sel)cf_prep(s,1); corre(s,MS); if(s->view)INVAL(s->view); } } /* la pantalla de carga aparece y se va sin barrido */
    else if(s->pm!=m||era!=F->on){ s->cf=F->on?era?0:1:era?2:0; s->om=s->pm; s->tr=1; s->tt=USEC; F->hin=0; s->hb=999; s->nb=0; if(m){ u32 t=USEC; if(s->sel)cf_prep(s,1); else prepara(s); compone(s); F->tr=USEC-t; } corre(s,m?MS:15); }
    s->pm=m;
  } else if(s->tr)fin(s);
  I(p,0x64)=I(p,0x174)=m&&!s->tr?W:320;
  v=P(p,0x10); if((p=hijo(v,24069))&&(p=hijo(p,24506))){
    r[0]=r[1]=0;r[2]=24;r[3]=m?W:320;
    if(I(p,0x64)!=r[3]){ barra(p,m); (*(void(**)(char*,int*,int))(P(p,0)+0x64))(p,r,0); INVAL(v); }
  }
}
D void h_dtor(char*e){ struct st*s=S; if(s&&s->view==e)s->view=0; DTOR(e); }
/* transicion de un menu a una pantalla completa: menu y caratula salen juntos */
D void h_blit(void*g,void*h,const int*a,const int*b){
  struct st*s=S; int x[4],y[4];
#ifdef TRAZA
  LG(1|(a==b)<<4,(((u32*)g)[7]<<16)|((u32)h&0xffff),(a[0]&0xffff)|a[2]<<16,b[1]);
#endif
  if(s&&!s->tapa&&s->tr&&a[1]==0&&a[2]==H&&a!=b){
    int entra; if(!F->hin&&(b[1]==320||b[1]==-320))F->hin=(int)h; entra=(int)h==F->hin; if(entra)s->hb=b[1];
    x[0]=0;x[1]=0;x[2]=H-24;x[3]=320; y[0]=b[0];y[1]=b[1];y[2]=b[2];y[3]=b[1]+320;
    if(F->fb&&a[3]==W&&s->cf==(entra?1:2)){ BLIT(g,F->g,x,y); return; } /* Cover Flow entra o sale entero */
    if(entra&&s->mode&&a[3]==W){ /* el menu entra pegado a la caratula: un solo bloque */
      u32*q=g; int t=q[13],k=b[1]<0?-b[1]:0;
      BLIT(g,h,a,b); x[0]=a[0];x[2]=H;x[3]=W; y[1]=b[1]+W; BLIT(g,s->g,x,y);
      if(k<W){ void*v=SERVIDOR(); x[0]=0;x[1]=k;x[2]=24; y[0]=0;y[1]=b[1]+W+k;y[2]=24; q[13]=0; BLIT(g,s->g,x,y); q[13]=t; y[1]=0;y[3]=320; SUCIO(v,*(int*)CAPA,y); } /* la parte de la caratula que va junto a la barra */
      return; }
  }
  if(s&&a==b&&!s->tapa&&s->tr&&F->fb&&a[1]==0&&a[3]>=W&&a[2]-a[0]>=H-24){ /* fotos previas: 1 y 2 la que sale, luego la que entra */
    int entra; if(!s->nb++)s->h1=(int)h; entra=s->nb>1&&(int)h==s->h1;
    if(a[3]==W&&s->cf==(entra?1:2)){ x[0]=0;x[1]=0;x[2]=H-24;x[3]=320; y[0]=a[2]-(H-24);y[1]=0;y[2]=a[2];y[3]=320; BLIT(g,F->g,x,y); return; }
  }
  if(s&&(!s->mode||s->tapa)&&a[1]==0&&a[3]==W){
    x[0]=a[0];x[1]=0;x[2]=a[2];x[3]=320; y[0]=b[0];y[1]=b[1];y[2]=b[2];y[3]=b[1]+320;
    BLIT(g,h,x,y);
    if(a==b&&(!s->tr||s->om)){ compone(s); x[0]=H-a[2]+a[0];x[2]=H;x[3]=W; y[1]=W;y[3]=320; BLIT(g,s->g,x,y); }
    return;
  }
  BLIT(g,h,a,b);
}
