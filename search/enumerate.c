/* Exhaustive test of balanced {4,6} tilings by L tetrominoes up to area 304.
   C99. Build: cc -std=c99 -O3 enumerate.c -o enumerate && ./enumerate
   No solver, randomness, time limit, or symmetry assumption is used.
   A board is counted in its fixed orientation (width <= height), with tile
   labels ignored. The last columns count legal boards and balanced boards.
   Compilation with -DAS_DLL exposes the same enumeration for a Python driver. */
#ifndef AS_DLL
#include <stdio.h>
#endif
#if defined(AS_DLL) && defined(_WIN32)
#define API __declspec(dllexport)
#else
#define API
#endif
#define AREA 304
#define TILES 76
#define MAXREC 150000
#define HASH 262144
#define MAXSOL 512
typedef unsigned char Byte;
typedef unsigned long long U64;
static int W,H,A;                         /* board dimensions and area */
static int split, bottom, error, stored;
static Byte cell[AREA];                    /* tile IDs, 0 for blank */
static int degree[TILES+1], holes[TILES+1];
static U64 legal, balanced, joins;
static int max_sixes;
static Byte solutions[MAXSOL][AREA];

/* The at most eight orientations whose first row-major cell is i. A shape
   stores its four cells, the distinct neighbouring squares on the board,
   and for each such square a mask of the tile cells touching it. */
typedef struct {int p[4], m, ring[10], touch[10];} Shape;
static Shape opt[AREA][8];
static int num[AREA];
static const int dx[4]={1,0,-1,0}, dy[4]={0,1,0,-1};
static int inside(int x,int y){return x>=0 && y>=0 && x<W && y<H;}
static void build(void){
    for(int z=0;z<A;z++){num[z]=0;cell[z]=0;}
    for(int z=0;z<A;z++)for(int k=0;k<4;k++)for(int s=-1;s<=1;s+=2){
        int x=z%W,y=z/W,a=dx[k],b=dy[k],c=s*b,e=-s*a;
        if(!inside(x+2*a,y+2*b)||!inside(x+c,y+e))continue;
        int t[4]={z,z+a+b*W,z+2*(a+b*W),z+c+e*W};
        int first=z;
        for(int i=1;i<4;i++)if(t[i]<first)first=t[i];
        if(num[first]>=8){error=1;return;}
        Shape *p=&opt[first][num[first]++];int m=0;
        for(int i=0;i<4;i++){
            p->p[i]=t[i];
            for(int j=0;j<4;j++){
                int u=t[i]%W+dx[j],v=t[i]/W+dy[j],r=u+v*W;
                if(!inside(u,v)||r==t[0]||r==t[1]||r==t[2]||r==t[3])continue;
                int l=0;while(l<m && p->ring[l]!=r)l++;
                if(l==m){p->ring[m]=r;p->touch[m++]=0;}
                p->touch[l]|=1<<i;
            }
        }
        p->m=m;
    }
}

/* All cross-prefix contacts are recomputed from scratch on full grids. */
static void test(const Byte *g){
    int deg[TILES+1], six=0;
    static Byte seen[TILES+1][TILES+1];
    for(int i=1;i<=A/4;i++){
        deg[i]=0;for(int j=1;j<=A/4;j++)seen[i][j]=0;
    }
    for(int i=0;i<A;i++)for(int dir=0;dir<2;dir++){
        if(dir==0?i%W==W-1:i+W>=A)continue;
        int u=g[i],v=g[i+(dir==0?1:W)];
        if(u==v||seen[u][v])continue;
        seen[u][v]=seen[v][u]=1;deg[u]++;deg[v]++;
    }
    for(int i=1;i<=A/4;i++){
        if(deg[i]==6)six++;else if(deg[i]!=4)return;
    }
    legal++;if(six>max_sixes)max_sixes=six;
    if(six==A/8){
        if(balanced>=MAXSOL){error=2;return;}
        for(int i=0;i<A;i++)solutions[balanced][i]=g[i];
        balanced++;
    }
}

typedef struct {U64 mask; int next; Byte grid[AREA];} Record;
static Record rec[MAXREC+1];
static int head[HASH];
static unsigned key(U64 a){return (unsigned)(((a^(a>>17))*0x9E3779B97F4A7C15ULL)>>27)&(HASH-1);}
static void record_or_join(int n){
    U64 mask=0;
    for(int j=0;j<2*W;j++)if(cell[split+j])mask|=1ULL<<j;
    if(bottom){
        if(stored>=MAXREC){error=3;return;}
        Record *r=&rec[++stored];
        /* Reflect a prefix constructed from the top to the bottom. */
        r->mask=(mask>>W)|((mask&((1ULL<<W)-1))<<W);
        unsigned b=key(r->mask);r->next=head[b];head[b]=stored;
        for(int i=0;i<A;i++)r->grid[(H-1-i/W)*W+i%W]=cell[i];
    }else{
        U64 need=((1ULL<<(2*W))-1)^mask;
        for(int j=head[key(need)];j && !error;j=rec[j].next){
            if(rec[j].mask!=need)continue;  /* no hash-collision shortcut */
            Byte grid[AREA];joins++;
            for(int i=0;i<A;i++){
                int a=cell[i],b=rec[j].grid[i];
                if((!a)==(!b)){error=4;return;}
                grid[i]=(Byte)(a?a:n+b);
            }
            test(grid);
        }
    }
}

/* d distinct existing neighbours, r distinct unfilled adjacent cells.
   Future tiles add at most r neighbours and, when r>0, at least one. */
static int possible(int d,int r){
    int lo=d+(r>0),hi=d+r;
    return (lo<=4 && 4<=hi)||(lo<=6 && 6<=hi);
}
static int bits[TILES+1];
static const int pop[16]={0,1,1,2,1,2,2,3,1,2,2,3,2,3,3,4};
static void dfs(int first,int n){
    while(first<split && cell[first])first++;
    if(first>=split){
        record_or_join(n);
        if(bottom||error)return;
    }
    /* Before split the first empty cell is compulsory. Afterwards optionally
       add any subset of disjoint horizontal Ls lying in the two central rows,
       once each, in increasing order of their first cells. */
    int end=first<split?first:split+W-1;
    for(int z=first;z<=end;z++)for(int a=0;a<num[z];a++){
        const Shape *p=&opt[z][a];
        if(z>=split && p->p[0]/W!=p->p[2]/W)continue;
        if(cell[p->p[0]]|cell[p->p[1]]|cell[p->p[2]]|cell[p->p[3]])continue;
        int r=0,d=0,adj[10],delta[10];
        for(int j=0;j<p->m;j++){
            int v=cell[p->ring[j]];
            if(!v){r++;continue;}
            if(!bits[v])adj[d++]=v;
            bits[v]|=p->touch[j];
        }
        int ok=possible(d,r);
        for(int j=0;j<d;j++){
            int v=adj[j];delta[j]=pop[bits[v]];bits[v]=0;
            if(!possible(degree[v]+1,holes[v]-delta[j]))ok=0;
        }
        if(!ok)continue;
        for(int j=0;j<d;j++){degree[adj[j]]++;holes[adj[j]]-=delta[j];}
        degree[n+1]=d;holes[n+1]=r;
        for(int j=0;j<4;j++)cell[p->p[j]]=(Byte)(n+1);
        dfs(z+1,n+1);
        for(int j=0;j<4;j++)cell[p->p[j]]=0;
        for(int j=0;j<d;j++){degree[adj[j]]--;holes[adj[j]]+=delta[j];}
        if(error)return;
    }
}

/* Any balanced board has area divisible by eight and at least seven tiles
   (one tile has six neighbours). Width one cannot hold an L. */
API int enumerate(int w,int h,U64 *stats){
    W=w;H=h;A=w*h;
    if(W<2||H<W||A<32||A>AREA||A%8)return 5;
    error=stored=0;legal=balanced=joins=0;max_sixes=0;
    for(int i=0;i<HASH;i++)head[i]=0;
    build();if(error)return error;
    int top=(H-1)/2;
    bottom=1;split=(H-top-2)*W;dfs(0,0);
    if(!error && stored){bottom=0;split=top*W;dfs(0,0);}
    stats[0]=stored;stats[1]=joins;stats[2]=legal;stats[3]=max_sixes;stats[4]=balanced;
    return error;
}
API int get_solution(int i,Byte *g){
    if(i<0||(U64)i>=balanced)return 0;
    for(int j=0;j<A;j++)g[j]=solutions[i][j];
    return 1;
}
#ifndef AS_DLL
int main(void){
    U64 a[5];int boards=0;U64 count=0;
    puts("width height stored joins legal max_sixes balanced");
    for(int area=32;area<=AREA;area+=8)for(int w=2;w*w<=area;w++)if(area%w==0){
        int h=area/w,err=enumerate(w,h,a);
        if(err){fprintf(stderr,"INCOMPLETE: error %d on %d x %d\n",err,w,h);return 1;}
        printf("%d %d %llu %llu %llu %llu %llu\n",w,h,a[0],a[1],a[2],a[3],a[4]);
        count+=a[4];boards++;
    }
    printf("Boards: %d; balanced tilings: %llu\n",boards,count);
    return 0;
}
#endif

