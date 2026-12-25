// Exact maxima of pi(x+y)-pi(x) for fixed widths y, y<=x<=X (integer x).
// Segmented odd-only sieve streams primes; per width a two-pointer
// finalisation over a circular prime buffer gives, for every prime start
// p (x=p-1), the exact count of primes in [p, p+y-1] = pi(x+y)-pi(x).
// Boundary x=y and x=X are evaluated from pi thresholds tracked in-stream.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
typedef uint64_t u64; typedef int64_t i64;
static const u64 WIDTHS[]={3159,10000,100000,1000000};
#define NW 4
static u64 Xglob;
static u64 best[NW], bestx[NW], bestlast[NW];
static u64 chk[NW], chkx[NW]; // checkpoint X=1e8
static u64 pi_at[16]; static u64 thr[16]; static int nthr=0;
// circular buffer of primes
#define BUFSZ (1<<22)
static u64 buf[BUFSZ];
static u64 head_idx[NW]; // next start index to finalise per width
static u64 prime_idx=0; // index of next prime to insert
static void consider(int w,u64 x,u64 cnt,u64 last){
  if(x<WIDTHS[w]||x>Xglob) return;
  if(cnt>best[w]){best[w]=cnt;bestx[w]=x;bestlast[w]=last;}
  if(x<=100000000ULL && cnt>chk[w]){chk[w]=cnt;chkx[w]=x;}
}
static void on_prime(u64 q){
  u64 iq=prime_idx;
  buf[iq&(BUFSZ-1)]=q;
  for(int t=0;t<nthr;t++) if(q<=thr[t]) pi_at[t]=iq+1;
  for(int w=0;w<NW;w++){
    u64 y=WIDTHS[w];
    while(head_idx[w]<iq){
      u64 p=buf[head_idx[w]&(BUFSZ-1)];
      if(p> Xglob+1) { head_idx[w]++; continue; }
      if(p<=q-y){ // q first prime > p+y-1 (earlier primes would have triggered)
        u64 cnt=iq-head_idx[w];
        u64 last=buf[(iq-1)&(BUFSZ-1)];
        consider(w,p-1,cnt,last);
        head_idx[w]++;
      } else break;
    }
  }
  prime_idx++;
}
int main(int argc,char**argv){
  Xglob=strtoull(argv[1],0,10);
  u64 LIM=Xglob+1+1000000;
  // thresholds: y,2y,X,X+y
  for(int w=0;w<NW;w++){thr[nthr++]=WIDTHS[w];thr[nthr++]=2*WIDTHS[w];thr[nthr++]=Xglob;thr[nthr++]=Xglob+WIDTHS[w];}
  // small primes to sqrt(LIM)
  u64 sq=(u64)sqrt((double)LIM)+1;
  char*comp=calloc(sq+1,1); u64 *spr=malloc((sq+1)*sizeof(u64)); int ns=0;
  for(u64 i=2;i<=sq;i++) if(!comp[i]){spr[ns++]=i; if(i*i<=sq) for(u64 j=i*i;j<=sq;j+=i) comp[j]=1;}
  on_prime(2);
  const u64 BLOCK=1<<21; // integers per block (odd only stored)
  unsigned char*iscomp=malloc(BLOCK/2);
  for(u64 lo=3; lo<=LIM; lo+=BLOCK){
    u64 hi=lo+BLOCK-1; if(hi>LIM)hi=LIM;
    u64 nodd=(hi-lo)/2+1;
    memset(iscomp,0,nodd);
    for(int i=0;i<ns;i++){ u64 p=spr[i]; if(p==2)continue; if(p*p>hi)break;
      u64 start=(lo+p-1)/p*p; if(start<p*p)start=p*p; if(!(start&1))start+=p;
      for(u64 j=start;j<=hi;j+=2*p) iscomp[(j-lo)/2]=1;
    }
    for(u64 i=0;i<nodd;i++) if(!iscomp[i]) on_prime(lo+2*i);
  }
  // finalise remaining starts (window extends beyond LIM only if p>X+1, excluded; starts p<=X+1 have p+y-1<=LIM-? p<=X+1 => p+1e6-1<=LIM-1 ok, and a prime >p+y-1 may not exist in stream if gap; handle:)
  for(int w=0;w<NW;w++){
    while(head_idx[w]<prime_idx){
      u64 p=buf[head_idx[w]&(BUFSZ-1)];
      if(p<=Xglob+1){
        // count primes in [p,p+y-1] by scanning buffer forward
        u64 cnt=0,last=p; for(u64 j=head_idx[w];j<prime_idx;j++){u64 q=buf[j&(BUFSZ-1)]; if(q>p+WIDTHS[w]-1)break; cnt++; last=q;}
        consider(w,p-1,cnt,last);
      }
      head_idx[w]++;
    }
    // boundaries x=y and x=X
    u64 piy=pi_at[4*w], pi2y=pi_at[4*w+1], piX=pi_at[4*w+2], piXy=pi_at[4*w+3];
    consider(w,WIDTHS[w],pi2y-piy,0);
    consider(w,Xglob,piXy-piX,0);
    printf("y=%llu pi_y=%llu max=%llu argx=%llu last=%llu deficit=%llu chk1e8=%llu chkx=%llu piX=%llu\n",
      (unsigned long long)WIDTHS[w],(unsigned long long)piy,(unsigned long long)best[w],
      (unsigned long long)bestx[w],(unsigned long long)bestlast[w],
      (unsigned long long)(piy-best[w]),(unsigned long long)chk[w],(unsigned long long)chkx[w],
      (unsigned long long)piX);
  }
  printf("primes_streamed=%llu LIM=%llu\n",(unsigned long long)prime_idx,(unsigned long long)LIM);
  return 0;
}
