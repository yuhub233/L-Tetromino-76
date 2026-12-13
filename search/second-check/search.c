// Independent row-major L-tetromino enumerator. No CRT, one search per process.
typedef unsigned long long U;
#define API __declspec(dllexport)
#define BIT(i) (1ULL<<(i))
#define pop __builtin_popcountll
#define low __builtin_ctzll
#define MAX 304
#define NIL 304
#define INL static __attribute__((always_inline)) inline
typedef unsigned char B;
typedef struct {U mask,local,rim; int c[4],e[9],len,valid;} Place;
static Place cand[MAX][8];
static U occupiedBy[MAX+1],border[64],bits;
static B allowed[MAX][1024];
static int status[64],limit,area,W,H;
static int cost[256]; // status=16*degree + remaining; cost=#4 + 128*#6 forced, -1 if impossible
static volatile U nodes,solutions,full;
static volatile int stop;
static B path[76],first[76];
static const int sx[4][4]={{0,1,2,0},{0,1,2,2},{0,0,1,2},{0,-2,-1,0}};
static const int sy[4][4]={{0,0,0,1},{0,0,0,1},{0,1,1,1},{0,1,1,1}};
INL U tag(int x,int y){return BIT((x&7)+8*(y&7));}
static void build(int w,int h){
 W=w;H=h; area=w*h;limit=area/8;bits=0;
 for(int s=0;s<256;s++){
  int d=s>>4,r=s&15,lo=d+!!r,hi=d+r;
  int a=lo<=4&&hi>=4,b=lo<=6&&hi>=6;
  cost[s]=a?(b?0:1):(b?128:-1);
 }
 for(int i=0;i<area;i++)for(int k=0;k<8;k++){
  Place *p=&cand[i][k]; int x[4],y[4];p->valid=0;p->mask=p->local=p->rim=0;p->len=0;
  // Generate four horizontal orientations, plus transposes. Normalize to first cell.
  int a=k&3,dx=0,dy=0;
  if(k==7) dx=1,dy=-2;
  for(int j=0;j<4;j++){
   int xx=(k<4?sx:sy)[a][j]-dx,yy=(k<4?sy:sx)[a][j]-dy;
   x[j]=i%w+xx;y[j]=i/w+yy;
   if(x[j]<0||x[j]>=w||y[j]<0||y[j]>=h)goto skip;
   p->c[j]=i+yy*w+xx;p->mask|=BIT(yy*w+xx);p->local|=tag(x[j],y[j]);
  }
  for(int j=0;j<4;j++)for(int n=0;n<4;n++){
   int u=x[j]+(n==0)-(n==1),v=y[j]+(n==2)-(n==3);
   if(u<0||u>=w||v<0||v>=h) continue;
   U t=tag(u,v); if((p->local|p->rim)&t)continue;
   p->rim|=t;p->e[p->len++]=v*w+u;
  }
  if(p->len<4)goto skip;
  for(int j=p->len;j<9;j++)p->e[j]=NIL;
  p->valid=1;bits|=p->mask;
  skip:;
 }
 bits&=~1ULL;
 for(int m=0;m<(1<<pop(bits));m++){
  U occ=__builtin_ia32_pdep_di(m,bits);
  for(int i=0;i<area;i++){
   int f=0;for(int k=0;k<8;k++)if(cand[i][k].valid&&!(cand[i][k].mask&occ))f|=1<<k;
   allowed[i][m]=f;
  }
 }
}
static void dfs(int pos,U occ,int n,int score){
 nodes++;
 if(pos==area){
   full++;if(score==limit*129){ if(!solutions)for(int j=0;j<n;j++)first[j]=path[j];solutions++; }return;
 }
 int opts=allowed[pos][__builtin_ia32_pext_di(occ,bits)];
 int slot=n&63;U id=BIT(slot);
 while(opts && !stop){
  int k=__builtin_ctz(opts);opts&=opts-1;
  Place *p=&cand[pos][k];U nbr=0; int r=p->len;
  #pragma clang loop unroll(full)
  for(int j=0;j<9;j++){U a=occupiedBy[p->e[j]];nbr|=a;r-=!!a;}
  int s=16*pop(nbr)+r,add=cost[s]; if(add<0)continue;
  int next=score+add;U left=nbr; int undo[6],cnt=0;
  while(left){
   int t=low(left),old=status[t];int now=old+16-pop(border[t]&p->local),v=cost[now];
   if(v<0)goto restore;
   next+=v-cost[old];undo[cnt++]=(t<<8)|old;status[t]=now;left&=left-1;
  }
  if((next&127)<=limit && (next>>7)<=limit){
   int prev=status[slot];U prevborder=border[slot];status[slot]=s;border[slot]=p->rim;path[n]=(B)k;
   for(int j=0;j<4;j++)occupiedBy[p->c[j]]=id;
   U filled=occ|p->mask;int advance=low(~filled);
   dfs(pos+advance,filled>>advance,n+1,next);
   for(int j=0;j<4;j++)occupiedBy[p->c[j]]=0;status[slot]=prev;border[slot]=prevborder;
  }
  restore:while(cnt){int x=undo[--cnt];status[x>>8]=x&255;}
 }
}
API int run(int w,int h){
 if(w<2||w>16||h<w||w*h>MAX||w*h%8)return -1;
 stop=0;nodes=0;solutions=0;full=0;build(w,h);
 if(pop(bits)>10)return -2;
 dfs(0,0,0,0);return stop?0:1;
}
API void cancel(void){stop=1;}
API U getnodes(void){return nodes;}
API U getsol(void){return solutions;}
API U getfull(void){return full;}
API int getfirst(int i){return first[i];}

