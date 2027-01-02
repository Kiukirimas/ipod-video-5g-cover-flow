#ifndef CF_H
#define CF_H
#define VMAX 14
#define CW 320
#define CH 216
#define T 128
#define TR_ 32             /* filas de reflejo guardadas bajo cada columna */
#define TA (T+TR_)
#define CARGA 24529     /* pantalla de bateria cargando */
#define NS 192
#define LADO 4
#define CY 76           /* centro de las tapas dentro del area (y=24 es 0) */
#define FINREF 172      /* fin del reflejo */
#define Y1 172
#define Y2 192
#ifndef RESERVA
#define RESERVA 1300000
#endif
/* bytes que siempre quedan libres para el sistema */
#define VUELTA 96      /* pasos de una vuelta de la rueda (16 albumes) */
#define CUARTO 24     /* un cuarto de vuelta (4 albumes): cada cuanto se mira la velocidad del dedo */
#define V_LETRAS 3     /* vueltas enteras de perfil para empezar a saltar de letra en letra */
#define RITMO 200000   /* us por album: mas lento que esto (5 por segundo) se vuelve a abrir la tapa, aunque el dedo siga */
#define SIGUE 2000000  /* us: y una vuelta que mantiene el giro */
#define PAUSA 350000   /* us sin tocar la rueda: se acabo el giro */
#define PASOL 16       /* pasos de rueda por letra */
#define LENTO_ 200     /* y por debajo de la cual se vuelve a abrir la tapa central */
#define VISTA 5        /* tapas que deben estar listas por delante en el giro rapido */
#define CAJA 32        /* cuadro de la letra, en el sitio del titulo: 6 pixeles hasta el reflejo y 6 hasta el borde */
#define LETRA 18       /* alto de la letra */
#define ESC 25         /* 64*LETRA/46: los contornos estan dibujados a 46 */
#define ALB 24484
#define LISTA 25474
#define IDCF 0x7e10
#define FRIO __attribute__((minsize,noinline))
#define ARRIBA 12      /* fila donde empieza la tapa central */
#define BLANCO 0xffffffffu
struct co{ const u16*q; int vs; s16 hh,arr,lado,x; };
struct cf {
  int on,ses,pend,anima,listo; char*view,*lista; void*ui;
  int per,todo,sale,hin,want,duerme,prep,lid; int n,nt,pos,meta,rueda,texto,ult,dir,falta; char*db; int*filas;
  int*pista; u32*off; u8*arch; short*donde;
  int ns,fd,fa; short de[NS]; u16*tex[NS]; u16*vacia,*fuente,*fb,*dst,*tira; u32*rec; struct co*co;
  u32 g[17],b[48],oy[26]; u32 tcarga; int ncarga,nfr,fbpos,rep,nueva; u32 quieto; u32 tfr,tr,ttx,vacias,tab;
  int ab,rap,let,mw,mh,mo,la,sal; int sent,giro,vu; int pa; u32 tg,tw,tm,tq[4]; u8*masc; /* ab: 256 = tapa central abierta, 0 = todas de perfil */
};
#define PANT (*(u16**)PANT_+24*CW)
extern struct cf CFS; extern void VOLCAR(void),TOMAR(void*,int),SUCIO(void*,int,int*),MANDAR(void*,int); extern void*SERVIDOR(void);
#define F (&CFS)
extern void ALTERNA(char*),FREE(void*),CLIC(int),SETRECT(void),POOL(void*,int,void*,int*,int),TEXTO(void*,const char*,u32,int*,int,int,int),MODO(void*,int),COLOR(void*,const u8*),EVLIST(void);
extern int EVUI(void*,int*); extern void ACTIVO(void*,int),LUZON(void);
extern void DLISTA(char*,void*,void*,void*); extern int EVLISTA(char*,int*,void*,int),ACTIVA(char*,int); extern char*ITEM(char*,int); extern void*RESNEXT(char*,u32,int);
extern void cf_libera(void),cf_paso(void),cf_pinta(char*),cf_cierra_arch(void); extern int cf_prep(struct st*,int),cf_vis(struct st*,char*,int);
extern const char rutadb[],rutat[];
#endif
