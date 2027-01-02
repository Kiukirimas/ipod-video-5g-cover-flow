/* comun.h */
/* Panel de caratula estilo Classic / nano 3G para el iPod Video 5G, firmware 1.3 y 1.2.1. Codigo propio. */
#ifdef V13 /* firmware 1.3 */
#define LUZ_ 0x1081ff40
#define CAPA 0x1081e0d4
#define IDIOMA 0x1081ec4c
#define PENDE 0x1081ec55
#define PANT_ 0x10883638
#define V_TAPADA -276
#define V_MENUS -277
#define V_TITULO -285
#define V_ALB -320
#define C_MARCO 0x673004
#define C_ETIQ 0x677920
#define L_FILAS 0xc60
#define L_CUANTAS 0xc6c
#define L_DB 0xcf8
#define L_REP 0xca0
#else /* firmware 1.2.1 */
#define LUZ_ 0x1081ff60
#define CAPA 0x1081e0d0
#define IDIOMA 0x1081ec48
#define PENDE 0x1081ec51
#define PANT_ 0x10879068
#define V_TAPADA -278
#define V_MENUS -279
#define V_TITULO -287
#define V_ALB -322
#define C_MARCO 0x66f174
#define C_ETIQ 0x67398c
#define L_FILAS 0xc58
#define L_CUANTAS 0xc60
#define L_DB 0xce8
#define L_REP 0xc90
#endif
typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8; typedef short s16;
#define W 160
#define H 240
#define BIG 300
#define RX (BIG-W)
#define RY (BIG-H)
#define NP 4          /* caratulas al azar listas en memoria */
#define TROZO 16000   /* bytes que lee de una vez */
#define FLAG 0x1000000
#define MS 30         /* un cuadro del panel */
#define GOLPE 60      /* ritmo de lo demas: fundido, pausas, lecturas */
#define A __attribute__((noinline))
#define B __attribute__((noinline))
#define C __attribute__((noinline))
#define D __attribute__((noinline))
struct st {
  u32 timer[10]; u32 g[17]; u32 b[10];
  char *view,*sw; int mode,run,src,tapa; u32 key; int x,y,dx,dy,n,pause,fade; u32 rnd; int ud,noart,div,playing;
  int npool,left,fd,mx,fail,esc,vid,pm,tr,hb,h1,nb,sel,cf,om; u32 tt,ta,ac,lee,hist[4]; int cual,llena,calla; u32*fil; u16 *pool[NP]; u16 *big,*prev,*buf,*orig;
};
extern struct st *volatile S;
extern const u16 menus[]; extern const char ruta[];
extern void DRAW(void*,void*,void*),BLIT(void*,void*,const int*,const int*),TMAKE(void*,void*,int,int),TPERIOD(void*,int),TSTART(void*),
 INVAL(void*),DTOR(void*),ITB(void*,void*),GCINIT(void*),GCVIEW(void*,void*),FCLOSE(int);
extern int EVNEXT(void*,const u32*),ITN(void*,void*),PSTATE(void*),FOPEN(int,const char*,int,int),FREAD(int,void*,int),FSEEK(int,int,u32,u32,int);
extern void *NEW(u32); extern void ESTILO(char*,int,char*,char*); extern u32 *GETRES(void*,u32,int); extern u32 UDIV(u32,u32);
#define USEC (*(volatile u32*)0x60005010)
#define PROV (*(char*volatile*)0x1081da18)
#define LUZ (*(volatile u8*)LUZ_)
#define P(v,o) (*(char**)((v)+(o)))
#define I(v,o) (*(int*)((v)+(o)))
#define ID(v) (*(s16*)((v)+0x1c))
static inline u32 avg(u32 a,u32 b){ return (a&b)+(((a^b)&0xf7de)>>1); }

extern int adentro(int,int); extern char*hijo(char*,int);
extern void poner(struct st*,int,const u16*,int,int,int),camino(struct st*,int); extern int bicubico(const u16*,u16*,int*);
struct cf;
