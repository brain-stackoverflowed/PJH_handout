#ifndef __wasm__
#include <string.h>
#else
void*memcpy(void*,const void*,__SIZE_TYPE__);
#endif
// PJH 수식 엔진: 한/글 수식 스크립트 -> 글자 좌표. 외부 라이브러리 없음.
// 규칙은 11pt에서 잰 값을 em으로 바꿔 쓴다. 좌표 단위는 내부 1100 = 1em, y는 위가 +.
enum{K_ORD,K_DIGIT,K_BIN,K_REL,K_OPEN,K_CLOSE,K_COMMA,K_PRIME,K_SYM,K_BIG,K_INT,K_LIM,K_FUNC,K_SWITCH,K_THIN,K_SPACE,K_FRAC,K_STRUCT,K_LR,K_GROUP,K_SCR,K_WORD};
#include "표.h"
#include "폭.h"
#include "한글기호.h"
#include "조정.h"
#include "기호.h"
#include "잉크.h"
#include "작은글자.h"
#include "윤곽.h"
typedef struct{int g,o,ol;float x,y,sx,sy,sk,w,h;}Prim;           // g=0: 줄(w,h)
typedef struct{unsigned char kind,scr,cap,isfunc,islim,low,lean,ends;float w,up,dn,sup,sub,room;int p0,p1;int fk,mi,gp,pc,exw;}It;
typedef struct{It b,u,d;int hu,hd;float ux,uy,dx,dy;}Mg;static Mg MG[2000];static int nmg;
#define MAXP 20000
#define MAXT 12000
#define MAXI 6000
static Prim P[MAXP];static int np;
static char S[60000];static int TK[MAXT],TL[MAXT],nt,pos;static char TQ[MAXT];static char TG[MAXT];static int TR[MAXT],run_,SR[MAXI];
static It ST[MAXI];static int ns;
static int upright,bold,full_line,depth,unknown,aug;
static Ent HE;static char HK[24];
static float EM=1100;
static int air;                                   // 1이면 고른 간격과 읽기 좋은 크기, 0이면 한/글 그대로
static const float SC1[4]={1.f,.68f,A_둘째첨자,A_셋째첨자},DR1[4]={1.003f,.676f,A_둘째첨자,A_셋째첨자};
enum{NL=8};static float DRAWY[NL],SC[NL],DRAW[NL],LINE[NL],UPB[NL],Hh[NL];    // Hh: 단계별 글자 크기(HWPUNIT). LINE: 줄 높이. 픽셀(75)의 정수 배
static float fmn(float a,float b){return a<b?a:b;}
static int px(float h){return (int)(h/75.f+.5f);}
static int ppem(int h){int p=(h+74)/150;p=(2*h-150+299)/300;p*=2;return p<2?2:p;}   // 짝수 픽셀
static int DV=12;                 // 인쇄 눈금(HWPUNIT). 600dpi면 12, 1200dpi면 6. 평가원 시험지는 1200dpi
static float dsz(int h){if(DV==6)return 3.f*(int)(h/3.f+.5f);int n=h/12;return 12.f*(h%12<6?n:n%2?n+1:n-1);}      // 그리는 크기: 600dpi. 반올림이 홀수면 올리고 짝수면 내린다
static int keepEM;
static void setsize(int h0){                      // 글자 크기를 정하고 단계별 값을 미리 계산한다
  int h=h0;if(!keepEM)EM=h0;h0=EM;for(int i=0;i<NL;i++){if(i)h=(int)(h*.68f+.5f);Hh[i]=h;SC[i]=(float)h/h0;DRAW[i]=dsz(h)/h0;DRAWY[i]=DV==6?dsz(h)/h0:(int)((h+6)/12)*12.f/h0;LINE[i]=px(h)*75;UPB[i]=.85f*h;}

  if(air){static const float L0[4]={1125,750,525,375},U0[4]={953,640.5f,443,303.5f};for(int i=0;i<NL;i++){int j=i>3?3:i;SC[i]=SC1[j];DRAW[i]=DR1[j];LINE[i]=L0[j];UPB[i]=U0[j];}}}
static void sublevel(int h){keepEM=1;setsize(h);keepEM=0;}         // 크기 h에서 다시 시작하는 첨자 단계
static int adv(int u){int a=0,b=NADV-1;while(a<=b){int m=(a+b)/2;if(ADV[m].u==u)return ADV[m].a;if(ADV[m].u<u)a=m+1;else b=m-1;}return 0;}
static float gw(int u,int h){                     // 글자 폭. 높이가 짝수 픽셀이면 힌팅된 폭, 아니면 단순 반올림
  int A=adv(u);if(!A)return 0;int p=ppem(h),w=(A*p+512)/1024;
  if(px(h)==p){int a=0,b=NHIN-1;while(a<=b){int m=(a+b)/2;int c=HIN[m].u!=u?HIN[m].u-u:HIN[m].p-p;if(!c){w=HIN[m].w;break;}if(c<0)a=m+1;else b=m-1;}}
  return w*75;}
static int lv(int l){int m=air?3:NL-1;return l>m?m:l;}
static int lv3(int l){return l>3?3:l;}
static float fmx(float a,float b){return a>b?a:b;}
static int sl(const char*a){int n=0;while(a[n])n++;return n;}
static int eqn(const char*a,const char*b,int n){for(int i=0;i<n;i++)if(a[i]!=b[i])return 0;return b[n]==0;}
static int seq(const char*a,const char*b){int n=sl(b);return eqn(a,b,sl(a)>n?n+1:sl(a))&&sl(a)==n;}
static int al(int c){return (c>='a'&&c<='z')||(c>='A'&&c<='Z');}
static int dg(int c){return c>='0'&&c<='9';}
static int T(int i,const char*s){if(i>=nt||TQ[i])return 0;int n=sl(s);return n==TL[i]&&eqn(S+TK[i],s,n);}
static int Tci(int i,const char*s){if(i>=nt||TQ[i])return 0;int n=sl(s);if(n!=TL[i])return 0;for(int k=0;k<n;k++){int c=S[TK[i]+k];if(c>='A'&&c<='Z')c+=32;if(c!=s[k])return 0;}return 1;}
static const Uni*uni(int u){int a=0,b=NUNI-1;while(a<=b){int m=(a+b)/2;if(UNI[m].u==u)return UNI+m;if(UNI[m].u<u)a=m+1;else b=m-1;}return 0;}
static const BB*bb(int u){for(const BB*b=BBS;b->u;b++)if(b->u==u)return b;return 0;}
static const Ent*find(const char*s,int n){
  for(int i=0;ALIAS[i][0];i++)if(sl(ALIAS[i][0])==n&&eqn(s,ALIAS[i][0],n)){s=ALIAS[i][1];n=sl(s);break;}
  for(const Ent*e=ENT;e->k;e++)if(sl(e->k)==n&&eqn(s,e->k,n))return e;
  if(n>1&&n<23)for(int i=0;HWN[i].n;i++){int ok=sl(HWN[i].n)==n;for(int k=0;ok&&k<n;k++){int c=s[k];if(c>='a'&&c<='z')c-=32;if(c!=HWN[i].n[k])ok=0;}if(ok){
    int u=HWN[i].u;char b[5];int m=0;if(u<0x800){b[m++]=0xc0|u>>6;b[m++]=0x80|(u&63);}else{b[m++]=0xe0|u>>12;b[m++]=0x80|(u>>6&63);b[m++]=0x80|(u&63);}b[m]=0;
    const Ent*q=0;for(int j=0;ALIAS[j][0];j++)if(sl(ALIAS[j][0])==m&&eqn(b,ALIAS[j][0],m)){for(const Ent*e=ENT;e->k;e++)if(seq(e->k,ALIAS[j][1])){q=e;break;}break;}
    if(q)return q;const Uni*v=uni(u);HE.k=HK;for(int k=0;k<n;k++)HK[k]=s[k];HK[n]=0;HE.g=u;HE.kind=v&&v->k==1?K_BIN:v&&v->k==2?K_REL:K_SYM;for(int j=0;j<4;j++)HE.w[j]=(v?v->a*1.1f:1050)*SC[j];return&HE;}}
  return 0;}
// 기호, 괄호, 선, 근호는 위끝을 맞춰 그린다. 위끝에서 기준선까지는 글꼴의 820/1024를 600dpi 칸으로 반올림한 값
#define ASC .80078125f
static int topg(int g){return g>=0xe044&&g<=0xe04f||g>=0xe052&&g<=0xe084&&g!=0xe05d&&g!=0||g>=0xe100&&g<=0xe110;}
static float asc(int n){return DV*(float)(int)(n*ASC+.5f);}
static void snap(Prim*p,float H){int n=(int)(H/DV+.5f);p->y+=ASC*H-asc(n);p->sy=(float)DV*n/EM;}
static Prim*put(int g,float x,float y,float sx,float sy){if(np>=MAXP)np=MAXP-1;Prim*p=&P[np++];p->g=g;p->o=p->ol=0;p->x=x;p->y=y;p->sx=sx;float H=sy*EM;if(!air&&sx==sy)for(int i=0;i<NL;i++)if(sx==DRAW[i]){sy=DRAWY[i];H=Hh[i];break;}p->sy=sy;p->sk=0;p->w=p->h=0;if(!air&&topg(g))snap(p,H);return p;}
static float hq_(float h){int n=(int)(dsz((int)(h+.5f))/DV+.5f);return n&1?(n-1.f)/n:1;}   // 가로로 늘인 획의 폭: 홀수 크기에서는 한 칸 모자란다
static float xw(float W,float h){if(DV==6)return 12.f*(int)(W/12+.5f);int n=(int)(h/DV+.5f);return (float)DV*n*(int)(W/(2*DV)+.5f)/((n+1)/2);}   // 너비 W(HWPUNIT)로 늘인 글자의 실제 너비
static void seg(float x,float y,float dx,float dy,float th){Prim*p=put(-1,x,y,th,0);p->w=dx;p->h=dy;}
static const float kry=1;   // 1200dpi 줄 자리의 치우침
static void rule(float x,float yc,float w,float h){if(!air&&h!=12)w=xw(2*w,h/A_줄굵기)/2;if(!air)for(int i=0;i<NL;i++)if(h>A_줄굵기*Hh[i]-.2f&&h<A_줄굵기*Hh[i]+.2f){int n=(int)((float)Hh[i]/DV+.5f);yc+=(ASC-.60400390625f)*Hh[i]-asc(n)+.60400390625f*DV*n;h=.0400390625f*DV*n;break;}if(DV==6)yc+=kry;Prim*p=put(0,x,yc,1,1);p->w=w;p->h=h;}
static void mv(It*a,float dx,float dy){for(int i=a->p0;i<a->p1;i++){P[i].x+=dx;P[i].y+=dy;}}
static It mk(int k,float w,int l){It a;a.kind=k;a.scr=a.cap=a.isfunc=a.islim=a.low=a.lean=a.ends=0;a.room=0;a.fk=a.mi=a.gp=a.pc=a.exw=0;a.w=w;l=lv(l);a.up=UPB[l];a.dn=LINE[l]-UPB[l];a.sup=a.sub=0;a.p0=a.p1=np;return a;}
static float tall(It*a){return a->up+a->dn;}
static float mid(int l){l=lv(l);return UPB[l]-LINE[l]/2;}
static float bsz(int l){if(!air)return Hh[lv(l)];static const float z[4]={1100,748,509,346};return z[lv(l)];}
static float gk(int l,int k){return 7.f*(int)(k*Hh[lv(l)]/100.f+.5f);}   // 간격은 7 HWPUNIT의 배수: 쉼표와 괄호 1, 연산자 2, 관계 기호 3
static float g7(int l){return gk(l,1);}
static float unit(int l){if(!air)return Hh[lv(l)];static const float z[4]={1100,750,500,350};return z[lv(l)];}

// ---- 토큰 ----
static const char*const FUN[]={"arcsin","arccos","arctan","sinh","cosh","tanh","coth","sin","cos","tan","cot","sec","csc","cosec","log","ln","lg","exp","det","dim","gcd","lcm","max","min","mod","arg","ker","hom","Exp","Ln",0};
static const char*const KW[]={"over","atop","choose","binom","sqrt","root","of","LEFT","RIGHT","left","right","lim","Lim","limsup","liminf","from","to","rm","it","bold","matrix","pmatrix","bmatrix","dmatrix","vmatrix","Bmatrix","cases","pile","lpile","rpile","eqalign","bar","vec","dyad","hat","tilde","dot","ddot","acute","grave","check","breve","arch","under","overline","underline","widehat","widetilde","box","not","lfloor","rfloor","lceil","rceil","langle","rangle","rel","buildrel","smallover","LSUP","LSUB","lsup","lsub","sup","sub","overbrace","underbrace","phantom","text","bigg","BIGG","UNDEROVER","color","longdiv","ladder","sladder","slad","XARROW","DSIZE","DSIZEL","DSIZER","cancel","bcancel","xcancel","augment","lmatrix","rmatrix","lvec","uarch","mathring","overbracket","underbracket","hphantom","vphantom","benzene",0};
static int isfun(const char*s,int n){for(int i=0;FUN[i];i++)if(sl(FUN[i])==n&&eqn(s,FUN[i],n))return 1;return 0;}
static int iskw(const char*s,int n){for(int i=0;KW[i];i++)if(sl(KW[i])==n&&eqn(s,KW[i],n))return 1;return 0;}
static void tk(int a,int n,int q){if(nt<MAXT){TK[nt]=a;TL[nt]=n;TQ[nt]=q;TR[nt]=run_;TG[nt]=0;nt++;}}
static int u8(const char*s,int*c){unsigned char a=s[0];if(a<0x80){*c=a;return 1;}if(a<0xe0){*c=(a&31)<<6|(s[1]&63);return 2;}if(a<0xf0){*c=(a&15)<<12|(s[1]&63)<<6|(s[2]&63);return 3;}*c=(a&7)<<18|(s[1]&63)<<12|(s[2]&63)<<6|(s[3]&63);return 4;}
static int kc;                   // 1이면 평가원 시험지 모양: 적분 아래끝의 자리
static int tx;                   // 1이면 LaTeX에서 옮긴 식. 한/글이 식을 잘못 읽어 깨지는 버릇은 따르지 않는다
static int hw;                   // 1이면 한/글이 읽는 방식 그대로
static int low2(int c){return c>='A'&&c<='Z'?c+32:c;}
static int upp(int c){return c>='a'&&c<='z'?c-32:c;}
static int inl(const char*const*L,const char*s,int n){for(int i=0;L[i];i++)if(sl(L[i])==n&&eqn(s,L[i],n))return 1;return 0;}
static const char*const FUNH[]={"asin","acos","atan","arc","if","for","and","Pr","deg","EXP","col","lcol","rcol",0};
static const char*const NOTH[]={"limsup","liminf","forall","models","lnot","ll","gg","imag","Imag","angstrom","minusplus","smallcoprod","smalldint","smalltint","smallodint","smallotint","smallover","lfloor2","Pile","Lnot","Angstrom","GG","LL","Prec","PRIME","Prime","Prod","Propto","VAREPSILON","VARPHI","VARPI","VARSIGMA","VARTHETA","Varepsilon","Varphi","Varpi","Varsigma","Vartheta","VARRHO","Varrho","VARUPSILON","Varupsilon","Gg","Ll","widehat","widetilde","cancel","bcancel","xcancel","EXP","IMAGE",0};
static int known(const char*s,int n){if(n<2&&!(n==1))return 0;
  if(tx&&(n==6&&(eqn(s,"cancel",6)||eqn(s,"limsup",6)||eqn(s,"liminf",6))||n==7&&(eqn(s,"bcancel",7)||eqn(s,"xcancel",7))))return 1;if(inl(NOTH,s,n))return 0;return isfun(s,n)||inl(FUNH,s,n)||iskw(s,n)||(n>1&&find(s,n));}
static int cmpn(const char*k,const char*s,int n){for(int i=0;i<n;i++){int d=(unsigned char)k[i]-(unsigned char)s[i];if(d||!k[i])return d?d:-1;}return k[n]?1:0;}
static const Hs*hsym(const char*s,int n){int a=0,b=NHS-1;while(a<=b){int m=(a+b)/2,c=cmpn(HS[m].k,s,n);if(!c)return HS+m;if(c<0)a=m+1;else b=m-1;}return 0;}
static int canon(int a,int n){                    // S[a..a+n]가 명령이면 표준 이름으로 고쳐 쓰고 1. 첫 글자만 대문자면 대문자 명령으로 읽는다
  if(n<2||n>22)return 0;if(hw&&!tx&&n==2&&low2(S[a])=='o'&&low2(S[a+1])=='f')return 1;if(n==3&&(eqn(S+a,"EXP",3)||eqn(S+a,"LIM",3)))return 1;if(hsym(S+a,n)||known(S+a,n))return 1;if(S[a]<'A'||S[a]>'Z')return 0;char L[24],U[24];int all=1,cap=1;
  if(inl(NOTH,S+a,n))return 0;
  for(int i=0;i<n;i++){int c=S[a+i];L[i]=low2(c);U[i]=upp(c);if(c>='a')all=0;if(i&&c<'a')cap=0;}L[n]=U[n]=0;if(!all&&!cap)return 0;
  const char*t=0;if(isfun(L,n)||inl(FUNH,L,n))if(!inl(FUNH+10,L,n))return 0;
  if(cap&&known(U,n))t=U;else if(known(L,n)||iskw(L,n)||(find(L,n)&&!eqn(L,"lnot",n)))t=L;
  if(!t)return 0;for(int i=0;i<n;i++)S[a+i]=t[i];return 1;}
static int simple(int p){                         // 구조가 아닌 홑 항목인가
  if(TQ[p])return 0;if(T(p,"{")||T(p,"}")||T(p,"#")||T(p,"&"))return 0;if(p>0&&(Tci(p-1,"left")||Tci(p-1,"right")))return 0;if(iskw(S+TK[p],TL[p])&&!T(p,"lim"))return 0;
  const Ent*e=find(S+TK[p],TL[p]);return !(e&&(e->kind==K_BIG||e->kind==K_INT));}
static int symcmd(int p){return !TQ[p]&&TL[p]>1&&al(S[TK[p]])&&(hsym(S+TK[p],TL[p])||find(S+TK[p],TL[p]));}
static void word_hw(int a,int n){                 // 앞에서부터 가장 긴 명령을 떼고, 명령이 아니면 나머지를 모두 글자로 읽는다
  while(n>0){int m=0;for(int k=n;k>=2;k--)if(canon(a,k)){m=k;break;}
    if(!m){while(n-->0)tk(a++,1,0);return;}
    int fn=isfun(S+a,m)||inl(FUNH,S+a,m)&&!inl(FUNH+10,S+a,m);
    if(fn){int it=0,p=nt-1;
      if(nt>0&&simple(p)){int g=T(p,"|")||T(p,"'")||(!TQ[p]&&TL[p]>1&&al(S[TK[p]])&&(hsym(S+TK[p],TL[p])||find(S+TK[p],TL[p])));
        if(g&&p>0&&simple(p-1))it=1;if(m==3&&(eqn(S+a,"det",3)||eqn(S+a,"arc",3)))it=1;}
      if(it&&!tx){for(int i=0;i<m;i++)tk(a+i,1,0);a+=m;n-=m;continue;}}
    int gp=0;if(fn&&nt>0){if(simple(nt-1)&&symcmd(nt-1))gp=2;else if(nt>1&&!TQ[nt-1]&&TL[nt-1]==1&&al(S[TK[nt-1]])&&simple(nt-2)&&symcmd(nt-2))gp=1;}
    tk(a,m,0);TG[nt-1]=gp;a+=m;n-=m;}}
static void word(int a,int n){
  if(hw){word_hw(a,n);return;}       // 이어 쓴 글자: 앞에서부터 가장 긴 명령을 뗀다
  while(n>0){
    if(n<24&&(isfun(S+a,n)||iskw(S+a,n)||(n>1&&find(S+a,n)))){tk(a,n,0);return;}
    { // 대소문자를 가리지 않는 명령
      char b[24];if(n<23){for(int i=0;i<n;i++){int c=S[a+i];b[i]=c>='A'&&c<='Z'?c+32:c;}b[n]=0;
        int up=1;for(int i=0;i<n;i++)if(S[a+i]>='a')up=0;
        if(n>2&&up&&iskw(b,n)&&!seq(b,"lim")){for(int i=0;i<n;i++)S[a+i]=b[i];tk(a,n,0);return;}
        if(n>2&&up&&find(b,n)&&!isfun(b,n)&&find(b,n)->kind!=K_ORD){for(int i=0;i<n;i++)S[a+i]=b[i];tk(a,n,0);return;}}}
    int m=0;for(int k=n-1<8?n-1:8;k>=2;k--)if(isfun(S+a,k)&&k>2){m=k;break;}
    if(m){tk(a,m,0);a+=m;n-=m;continue;}
    tk(a,1,0);a++;n--;
  }}
static void lex(int len){
  static const char*const OP[]={"<->","!=","+-","-+","->","<-","<=","==","=>",">=","<<<",">>>","<<",">>","||",0};
  nt=0;run_=1;int i=0;
  while(i<len){int c=S[i];
    if(c==' '||c=='\n'||c=='\t'||c=='\r'){i++;run_++;continue;}
    if(c=='{'||c=='}'||c=='#'||c=='&'||c=='^'||c=='_'||c=='~'||c=='`'||c=='"'||i&&(S[i-1]=='{'||S[i-1]=='}'||S[i-1]=='#'||S[i-1]=='&'||S[i-1]=='^'||S[i-1]=='_'||S[i-1]=='~'||S[i-1]=='`'||S[i-1]=='"'))run_++;
    if(c=='"'){int j=i+1;while(j<len&&S[j]!='"')j++;tk(i+1,j-i-1,1);i=j+1;continue;}
    if(al(c)){int j=i;while(j<len&&al(S[j]))j++;word(i,j-i);i=j;continue;}
    if(hw&&c=='\\'){i++;if(i<len&&S[i]=='#'){tk(i,1,3);i++;}continue;}
    int h=0;for(int k=0;OP[k];k++){int n=sl(OP[k]);if(hw&&n==2&&(c=='|'||c=='='&&OP[k][1]=='>'))continue;if(i+n<=len&&eqn(S+i,OP[k],n)){tk(i,n,0);i+=n;h=1;break;}}
    if(h)continue;
    if(c=='\''&&i+1<len&&S[i+1]=='\''){tk(i,2,2);i+=2;continue;}
    int u;int n=u8(S+i,&u);tk(i,n,0);i+=n;
  }
  if(hw&&!tx)for(int k=0;k<nt;k++)if(Tci(k,"of")){int j=k-1,ok=0;     // of는 근호 번호 바로 뒤에서만 명령이다. rm bar OF의 OF는 글자
    if(j>=0&&T(j,"}")){int d=0;for(;j>=0;j--){if(T(j,"}"))d++;if(T(j,"{")&&!--d)break;}ok=j>0&&(T(j-1,"root")||T(j-1,"sqrt"));}
    else if(j>=0){while(j>0&&TR[j-1]==TR[j]&&!T(j,"root")&&!T(j,"sqrt"))j--;ok=T(j,"root")||T(j,"sqrt")||j>0&&(T(j-1,"root")||T(j-1,"sqrt"));}
    if(ok){S[TK[k]]='o';S[TK[k]+1]='f';}
    else if(nt<MAXT-1){for(int q=nt;q>k+1;q--){TK[q]=TK[q-1];TL[q]=TL[q-1];TQ[q]=TQ[q-1];TR[q]=TR[q-1];TG[q]=TG[q-1];}nt++;TL[k]=1;TK[k+1]=TK[k]+1;TL[k+1]=1;TQ[k+1]=0;TR[k+1]=TR[k];TG[k+1]=0;}}}

// ---- 줄 ----
#define HT(x) (!air&&!kc?(x):0.f)                 // 한/글 견본 v4로 맞춘 값: 한/글 배치에만 더한다
static It row(int l,int stop);
static It item(int l);
static void split2(void){if(!air&&T(pos,"||")&&nt<MAXT-1){for(int i=nt;i>pos+1;i--){TK[i]=TK[i-1];TL[i]=TL[i-1];TQ[i]=TQ[i-1];TR[i]=TR[i-1];TG[i]=TG[i-1];}nt++;TL[pos]=1;TK[pos+1]=TK[pos]+1;TL[pos+1]=1;TQ[pos+1]=0;TR[pos+1]=TR[pos];}}
static It operand(int l);
static void push(It a){if(ns<MAXI){SR[ns]=0;ST[ns++]=a;}}
// ---- 고른 간격 (air) ---- 글자 칸이 아니라 획의 끝에서 재어 앞뒤를 같게 띄운다
static const Ink*ink(int u){int a=0,b=NINK-1;while(a<=b){int m=(a+b)/2;if(INK[m].u==u)return INK+m;if(INK[m].u<u)a=m+1;else b=m-1;}return 0;}
static const Opt*opt(int g){int a=0,b=NOPT-1;if(!air)return 0;while(a<=b){int m=(a+b)/2;if(OPT[m].g==g)return OPT+m;if(OPT[m].g<g)a=m+1;else b=m-1;}return 0;}
static void small(Prim*p,int l){                  // 글자와 숫자를 수식 서체의 글자로 바꾼다. 지수와 첨자는 작은 크기용
  const Opt*o=p->w?0:opt(p->g);if(o){p->o=o->u;p->ol=l>1?2:l;p->y=0;}}
static void bear(It*c,float*lo,float*hi){          // 칸의 왼쪽 끝과 오른쪽 끝에서 획까지의 빈 폭. 넘치면 음수
  float a=1e9f,b=-1e9f;
  for(int i=c->p0;i<c->p1;i++){Prim*p=&P[i];float x0=p->x,x1=p->x+p->w;
    if(p->o){const Opt*o=opt(p->g);x0=p->x+o->x0[p->ol]*1.1f*p->sx;x1=p->x+o->x1[p->ol]*1.1f*p->sx;}
    else if(p->g>0){const Ink*k=ink(p->g);x0=p->x+(k?k->x0:40)*1.1f*p->sx;x1=p->x+(k?k->x1:p->g>=0x2e80?830:460)*1.1f*p->sx;}
    if(x0<a)a=x0;if(x1>b)b=x1;}
  if(a>b)a=b=0,*lo=*hi=0;else *lo=a,*hi=c->w-b;}
// 두 덩이의 획이 가장 가까운 곳의 거리. 높이마다 앞 덩이의 오른쪽 끝과 뒤 덩이의 왼쪽 끝을 견준다
#define NB 120
#define FAR 1e8f
static const Shape*shape(int u){int a=0,b=NSHAPE-1;while(a<=b){int m=(a+b)/2;if(SHAPE[m].u==u)return SHAPE+m;if(SHAPE[m].u<u)a=m+1;else b=m-1;}return 0;}
static void edge(float*E,int p0,int p1,int right){  // 높이 -2400부터 50씩 나눈 칸마다 가장 바깥 획
  for(int i=0;i<NB;i++)E[i]=right?-FAR:FAR;
  for(int i=p0;i<p1;i++){Prim*p=&P[i];float y0,y1,x;const Shape*s=p->g>0?shape(p->g):0;const Opt*o=p->o?opt(p->g):0;int n=s?14:1;
    for(int k=0;k<n;k++){
      if(s){int v=right?s->R[k]:s->L[k];if(v==32000||v==-32000)continue;x=v;
        if(o)x=o->x0[p->ol]+(x-o->x0[0])*(o->x1[p->ol]-o->x0[p->ol])/fmx(1,o->x1[0]-o->x0[0]);   // 작은 크기용 글자는 폭만 다르다
        x=p->x+x*1.1f*p->sx;y0=p->y+(-300+100*k)*1.1f*p->sy;y1=y0+110*p->sy;}
      else if(p->g==0){x=right?p->x+p->w:p->x;y0=p->y-p->h/2;y1=p->y+p->h/2;}
      else if(p->g>0){const Ink*q=ink(p->g);x=p->x+(right?(q?q->x1:830):(q?q->x0:40))*1.1f*p->sx;y0=p->y-100*p->sy;y1=p->y+850*p->sy;}
      else{x=right?p->x+p->w:p->x;y0=p->y;y1=p->y+p->h;}
      int a=(int)((y0+2400)/50),b=(int)((y1+2400)/50);if(a<0)a=0;if(b>=NB)b=NB-1;for(;a<=b;a++)E[a]=right?fmx(E[a],x):-fmx(-E[a],-x);}}}
static float apart(int a0,int a1,int b0,int b1){static float A[NB],B[NB];float m=FAR;edge(A,a0,a1,1);edge(B,b0,b1,0);
  for(int i=0;i<NB;i++)for(int j=i-1;j<=i+1;j++)if(j>=0&&j<NB&&A[i]>-FAR&&B[j]<FAR&&B[j]-A[i]<m)m=B[j]-A[i];
  return m;}
static int isdots(int g){return g==0x22ef||g==0xe053||(g>=0x22ee&&g<=0x22f1);}
static int oper(It*c){                            // 0 아님, 1 이항 연산자, 2 관계 기호와 화살표
  if(c->kind!=K_BIN&&c->kind!=K_REL&&c->kind!=K_SYM)return 0;
  if(c->p1<=c->p0)return 0;
  if(c->p1>c->p0+1)return c->kind==K_BIN?1:c->kind==K_REL&&!isdots(P[c->p0].g)?2:0;
  int g=P[c->p0].g;if(isdots(g)||(g>=0x25a0&&g<0x2700))return 0;
  if(g>=0xe000)return c->kind==K_BIN?1:c->kind==K_REL?2:0;
  if((g>=0x2190&&g<0x2200)||(g>=0x27f0&&g<0x2800)||g==0x22a5||g==0x27c2)return 2;
  const Uni*v=uni(g);return v&&(v->k==1||v->k==2)?v->k:c->kind==K_BIN?1:c->kind==K_REL?2:0;}
static int isgap(It*c){return c->kind==K_THIN||c->kind==K_SPACE||c->kind==K_SWITCH;}
static void snug(It*r){                           // 홀로 쓰는 기호(△, ∠, ∞, °)의 칸을 획에 맞춘다
  if(!air)return;
  if(r->kind==K_PRIME&&r->p1>r->p0){float a,b,u=EM*P[r->p0].sx,q=.03f*u;bear(r,&a,&b);for(int i=r->p0;i<r->p1;i++)P[i].x+=q-a;r->w+=2*q-a-b;return;}
  if(r->kind==K_REL||oper(r)||r->p1!=r->p0+1)return;
  int g=P[r->p0].g;if(g!=0xe0c8&&(g<0x2190||g>=0x2c00)||isdots(g))return;
  float lo,hi,m=A_홀로*EM*P[r->p0].sx;bear(r,&lo,&hi);P[r->p0].x+=m-lo;r->w+=2*m-lo-hi;}
static int ismark(It*c){return c&&c->p1==c->p0+1&&(P[c->p0].g==0x25cb||P[c->p0].g==0xd7);}   // ○, ×
static int after(It*c){return c->kind==K_FUNC||c->isfunc?1:(c->kind==K_LIM||c->kind==K_BIG||c->kind==K_INT)&&c->lean!=2?2:0;}   // 뒤의 항을 띄워야 하는 것: 1 sin, log  2 lim, ∑, ∫
static int takes(It*c){                           // sin, ∑ 뒤에 와서 그 항이 되는 것
  if(oper(c)||isgap(c)||c->kind==K_OPEN||c->kind==K_CLOSE||c->kind==K_COMMA||c->kind==K_PRIME||c->p1<=c->p0)return 0;
  if(c->kind==K_LR){for(int i=c->p0;i<c->p1;i++)if(P[i].g==0xe101)return 1;return 0;}
  return 1;}
static float BL[MAXI],BH[MAXI];                    // 줄에 놓인 덩이마다 bear로 잰 값. 덩이를 옮기기 전에 잰다
static void even(It*a,int i,int n,int l,float*left,float*right){   // c가 연산자나 괄호이면 앞뒤 간격을 고쳐 정한다
  It*c=a+i,*b=i?c-1:0,*d=i+1<n?c+1:0;float u=EM*SC[lv(l)],lo=BL[i],hi=BH[i];int o=oper(c),bo=b?oper(b):0,dn=d?oper(d):0;
  if(o==1&&(ismark(b)||ismark(d))&&P[c->p0].g==0xd7){     // ○×○처럼 늘어놓은 표시
    *left=b&&b->kind!=K_OPEN&&b->kind!=K_COMMA?2*A_홀로*u-lo-BH[i-1]:0;*right=d&&ismark(d)&&P[d->p0].g!=0xd7?2*A_홀로*u-hi-BL[i+1]:0;return;}
  if(o){
    int arrow=l&&P[c->p0].g>=0x2190&&P[c->p0].g<0x2200;   // lim 밑의 x→0은 좁게 띄운다
    float G=(arrow?A_화살표틈첨자:o==1?(l?A_연산자틈첨자:A_연산자틈):(l?A_관계틈첨자:A_관계틈))*u;
    int two=b&&!bo&&b->kind!=K_OPEN&&b->kind!=K_COMMA&&!(o==1&&b->kind==K_SPACE&&(P[c->p0].g==0xe046||P[c->p0].g==0xe048));                // 앞에 항이 있다
    if(two)*left=G-lo-(isgap(b)?0:BH[i-1])+(!l&&o==1&&b->kind==K_SYM&&P[b->p0].g==0xe04d?.125f*u:0);   // { y | -1 < y }의 세로줄 뒤
    if(d&&d->kind!=K_CLOSE&&d->kind!=K_COMMA&&(two||o==2)&&!(o==2&&dn==2))*right=G-hi-(isgap(d)?0:BL[i+1]);
    else if(o==1&&!two&&d&&takes(d)+(d->kind==K_OPEN)+(d->kind==K_LR)&&d->kind!=K_FUNC)*right=(d->kind==K_STRUCT&&d->ends==4?A_부호틈근호:A_부호틈)*u-hi-BL[i+1];   // -3의 부호
    return;}
  if(bo&&c->kind!=K_COMMA)*left=0;                                 // 연산자가 이미 띄웠다
  if(dn&&c->kind!=K_COMMA)*right=0;
  if(b&&after(b)&&takes(c))*left=0;                               // 앞의 함수나 큰 기호가 이미 띄웠다
  else if((c->kind==K_FUNC||c->isfunc)&&b&&takes(b))*left=A_함수틈*u-lo-BH[i-1];
  if(after(c)&&d&&takes(d))*right=(after(c)==1?A_함수틈+(c->scr||d->kind==K_FRAC?.05f:0):A_큰기호틈)*u-hi-BL[i+1];
  if(after(c)==2&&d&&d->kind==K_OPEN)*right=A_큰기호틈*u-hi-BL[i+1];
  if(b&&after(b)==2&&c->kind==K_OPEN)*left=0;
  if(c->kind==K_PRIME&&b&&!isgap(b)){int g=b->p1==b->p0+1?P[b->p0].g:0;   // f와 A, L이 아닌 대문자는 오른쪽 위가 프라임에 닿을 듯해 더 띄운다
    *left=(g==0xe0ea||(g>0xe000&&g<=0xe019&&g!=0xe00b)?A_프라임틈높은글자:A_프라임틈)*u-lo-BH[i-1];}
  if(c->kind==K_OPEN&&b&&takes(b)&&!after(b))*left=b->kind==K_ORD?.10f*u-lo-BH[i-1]:fmx(*left,.07f*u-lo-BH[i-1]);   // F(처럼 윗부분이 넘어온 글자
  if(c->kind==K_OPEN&&b&&b->kind==K_PRIME)*left=.08f*u-lo-BH[i-1];
  if(c->kind==K_OPEN&&d&&!isgap(d)&&d->kind!=K_CLOSE)*right=A_괄호틈*u-hi-BL[i+1];
  if(c->kind==K_SYM&&c->p1==c->p0+1&&P[c->p0].g==0xe04d&&!l&&b&&d&&!isgap(b)&&!isgap(d)){*left=A_조건막대틈*u-lo-BH[i-1];if(!dn&&d->kind!=K_BIN)*right=A_조건막대틈*u-hi-BL[i+1];}   // P(B|A)
  if(c->kind==K_CLOSE&&b&&!isgap(b)&&b->kind!=K_OPEN&&!bo)*left=A_괄호틈*u-lo-BH[i-1];
}
static float jw(It*a,int n,int l){                // 이웃 사이 간격 (한/글 규칙)
  float u=unit(l),pb=air?.14f*u:gk(l,2),pr=air?(l?.14f*EM:.21f*u):gk(l,3),gap=air?.07f*(l==0?EM:l==1?700:500):g7(l),t=0;
  if(air)for(int i=0;i<n;i++)bear(a+i,BL+i,BH+i);
  for(int i=0;i<n;i++){It*c=a+i,*b=i?a+i-1:0,*d=i+1<n?a+i+1:0;float left=0,right=0;int ew=!air&&b&&b->scr?b->exw&0xfffff:0;
    int opk=hw&&c->kind==K_SCR&&c->mi&&(MG[c->mi-1].b.kind==K_BIN||MG[c->mi-1].b.kind==K_REL)?MG[c->mi-1].b.kind:0;   // = _{6} C 처럼 첨자가 붙은 연산자
    if(!opk&&!air&&b&&(c->kind==K_GROUP||c->kind==K_SCR)&&(c->fk==K_BIN||c->fk==K_REL||c->fk==K_OPEN||c->fk==K_CLOSE||c->fk==K_FUNC)&&b->kind!=K_BIN&&b->kind!=K_REL&&b->kind!=K_OPEN&&b->kind!=K_COMMA&&b->kind!=K_SWITCH){
      int s1=b->scr,bg=b->kind==K_FRAC||b->kind==K_LR||b->kind==K_STRUCT||b->kind==K_BIG||b->kind==K_INT||b->kind==K_LIM||b->islim;
      if(c->fk==K_BIN||c->fk==K_REL)left=bg?0:s1?fmx(c->fk==K_BIN?pb:pr,(c->fk==K_BIN?.2f:.3f)*u)-ew:c->fk==K_BIN?pb:pr;
      else if(c->fk==K_OPEN||c->fk==K_CLOSE)left=s1?.1f*u-ew:bg?0:gap;
      else if((b->kind==K_ORD&&!s1)||b->kind==K_FUNC)left=(int)(EM*SC[lv(l)]/8);
    }else if(c->kind==K_BIN||c->kind==K_REL||opk){float p=(opk?opk:c->kind)==K_BIN?pb:pr;
      if(b&&b->kind!=K_BIN&&b->kind!=K_REL&&b->kind!=K_OPEN&&b->kind!=K_COMMA&&b->kind!=K_SWITCH){
        if(b->kind==K_FRAC||b->kind==K_LR||b->kind==K_STRUCT||b->kind==K_BIG||b->kind==K_INT||b->kind==K_LIM||b->islim)left=0;
        else if(b->scr)left=fmx(p,((opk?opk:c->kind)==K_BIN?.2f:.3f)*u)-ew;
        else left=p;}
      if(d&&d->kind!=K_BIN&&d->kind!=K_REL&&d->kind!=K_CLOSE&&d->kind!=K_COMMA)right=p;
    }else if((c->kind==K_OPEN||c->kind==K_CLOSE)&&b){
      if(b->scr)left=.1f*u-ew;
      else if(b->kind==K_ORD||b->kind==K_DIGIT||b->kind==K_FUNC||b->kind==K_PRIME||b->kind==K_THIN||b->kind==K_SPACE||b->kind==K_SYM||!air&&b->kind==K_WORD)left=gap;
    }else if((c->kind==K_FUNC||c->isfunc)&&b){if(!air&&c->gp==2)left=(int)(EM*SC[lv(l)]/8);else if(!air&&c->gp==1)left=0;else if((b->kind==K_ORD&&!b->scr)||b->kind==K_FUNC||!air&&b->p1==b->p0+1&&P[b->p0].g==0xe04d)left=(int)(EM*SC[lv(l)]/8);}
    else if(c->kind==K_COMMA&&d&&d->kind!=K_BIN)right=gap;
    if(!air&&d&&c->p1==c->p0+1&&P[c->p0].g==0xe043&&(d->kind==K_ORD||d->kind==K_DIGIT))right=gap;
    if(air&&l==0){int g=c->p1>c->p0?P[c->p0].g:0,nb=b&&b->kind!=K_BIN&&b->kind!=K_REL&&b->kind!=K_OPEN&&b->kind!=K_COMMA&&b->kind!=K_SWITCH&&b->kind!=K_THIN&&b->kind!=K_SPACE;float h=.125f*EM;
      if(c->kind==K_BIN){if(nb){if(left<1)left=pb;if(g==0xe048||g==0xe046||g==0xb1||g==0x2213)left+=h;}}
      else if(c->kind==K_REL&&g!=0x22ef&&g!=0xe053&&g!=0x22ee&&g!=0x22f1){if(nb&&left<1)left=pr;if(right>0)right+=h;else if(d&&d->kind==K_BIN)right=.07f*EM+h;}
      else if(c->kind==K_SYM&&((g>=0x2190&&g<0x2200)||g==0x2208||g==0x220b||g==0x2225||(g>=0x27f0&&g<0x2800))){if(nb)left=pr;if(d&&d->kind!=K_CLOSE&&d->kind!=K_COMMA)right=pr;}
      else if(c->kind==K_COMMA&&d&&d->kind!=K_THIN&&d->kind!=K_SPACE)right=gap+h;
      else if(g==0xe04d&&c->kind==K_SYM&&b&&d&&c->p1==c->p0+1)left=right=h;
      else if(c->kind==K_LIM&&d&&(d->kind==K_ORD||d->kind==K_DIGIT||d->kind==K_FUNC))right=h;
      if(c->kind==K_LIM&&c->lean==2){if(nb)left=pr;if(d)right=pr+h;}
      if(b&&b->lean==1&&b->kind==K_STRUCT&&left<1&&c->kind!=K_CLOSE&&c->kind!=K_COMMA)left=h;}
    if(air)even(a,i,n,l,&left,&right);
    if(!air&&c->exw>>20&1&&c->kind==K_REL&&left>0)left-=.01f*u;
    if(!air&&c->kind==K_WORD&&c->p1>c->p0+1&&(P[c->p0].g==0xe044||P[c->p0].g==0xe049)&&b&&(b->kind==K_ORD||b->kind==K_DIGIT)&&!b->scr)left=gap;
    t+=left;mv(c,t,0);
    if(air&&b&&!isgap(b)&&!isgap(c)&&b->p1>b->p0&&c->p1>c->p0&&!isdots(P[c->p0].g)&&!isdots(P[b->p1-1].g)){   // 획이 붙어 보이지 않을 최소 틈
      float q=apart(b->p0,b->p1,c->p0,c->p1),x=A_글자틈*EM*SC[lv(l)]-q;if(q<FAR/2&&x>0){mv(c,x,0);t+=x;}}
    t+=c->w+right;}
  return t;}
static int amark=-1;static float amx;
static It joined(int s0,int p0,int l,int k){
  It r=mk(k,0,l);int n=ns-s0;r.w=jw(ST+s0,n,l);
  if(n){r.up=-1e9f;r.dn=-1e9f;for(int i=s0;i<ns;i++){r.up=fmx(r.up,ST[i].up);r.dn=fmx(r.dn,ST[i].dn);}
    r.sup=ST[ns-1].sup;r.sub=ST[ns-1].sub;r.fk=ST[s0].fk?ST[s0].fk:ST[s0].kind==K_FUNC||ST[s0].isfunc?K_FUNC:ST[s0].kind;if(n==1)r.mi=ST[s0].mi,r.pc=ST[s0].pc;r.lean=ST[ns-1].cap==1&&!ST[ns-1].scr;r.low=1;for(int i=s0;i<ns;i++)if(!ST[i].low)r.low=0;if(n==1){r.cap=ST[s0].cap&&!ST[s0].scr;r.room=ST[s0].room;}}
  if(n==1&&ST[s0].kind==K_FRAC)r.ends=8;else if(n)r.ends=(ST[s0].kind==K_LR||ST[s0].kind==K_OPEN)+2*(ST[ns-1].kind==K_LR||ST[ns-1].kind==K_CLOSE);
  r.p0=p0;r.p1=np;ns=s0;return r;}
static It frac(It a,It b,int l,int line){
  float u=EM*SC[lv(l)];It r=mk(K_FRAC,line==1?fmx(fmx(a.w,b.w)+(air?.36f:.5f)*u,air?.7f*u:u):fmx(a.w,b.w)+(!air&&line==0?.5f*u:0),l);if(!air&&line==0)r.w=fmx(r.w,gw(0xe05b,Hh[lv(l)])+.5f*u);
  float rd=line==1&&!air?1:0,room=line==1?.15f*u-rd:line==2?(air?.07f:.075f)*u:.05f*u;
  float ax=air?.361f*u:mid(l);mv(&a,(r.w-a.w)/2,ax+room+a.dn);mv(&b,(r.w-b.w)/2,ax-room-b.up);
  if(line==1)rule((air?.07f:.1f)*u,air?A_분수줄*u:ax+(.15f-ASC+.60400390625f)*u,r.w-(air?.14f:.2f)*u,A_줄굵기*u);
  r.up=tall(&a)+room+rd+ax;r.dn=tall(&b)+room+rd-ax;r.p0=a.p0;r.p1=np;return r;}
// 세로로 늘이는 기호: 위 끝 up, 아래 끝 -dn
static void piece(int g,float x,float y,int l){put(g,x,y,DRAW[lv(l)],DRAW[lv(l)]);}
static void ext(int g,float x,float y0,float y1,int l){const BB*b=bb(g);float h=(b->y1-b->y0)*EM;if(y1<=y0)return;float sy=(y1-y0)/h;put(g,x,y0-b->y0*EM*sy,DRAW[lv(l)],sy);}
static void inkp(int g,float x,float y,int l){put(g,x,y,DRAW[lv(l)],DRAW[lv(l)]);}
static void bar_ext(int g,float x,float y0,float y1,float g0,float g1,int l){float sy=(y1-y0)/(g1-g0);put(g,x,y0-g0*sy,DRAW[lv(l)],sy/EM);}
static int in_bare;static float fwp(int w,int l);
static float delim2(int t,float x,float up,float dn,int l,int right){   // 한/글: 상자 높이에 맞춰 한 글자를 늘이거나 조각을 잇는다
  float h=Hh[lv(l)],H=up+dn,z=DRAW[lv(l)],w=gw(0xe101,(int)h),a=.80078f;if(t=='.')return 0;if(t!='('&&t!=')'&&t!='{'&&t!='}'&&t!='['&&t!=']'&&t!='|')w=fmx(t=='/'||t=='\\'?gw(0x2f,(int)h):t=='<'||t=='>'?(h<1800?ppem((int)h)*25.f:.35f*h):t=='L'||t=='l'?gw(0xe04b,(int)h):h>=2000?.2806f*h:w,.25f*H);
  if(t=='L'||t=='l'){put(t=='L'?0xe04b:0xe04c,x,up-a*H,z,H/EM);return w;}
  if(t=='('||t==')'||t=='{'||t=='}'){
    int g=t=='('?0xe044:t==')'?0xe045:t=='{'?0xe04b:0xe04c;if(t=='('||t==')')w=gw(0xe07c,(int)h);
    if(H<=A_괄호조립*h){put(g,x,up-a*H,z,H/EM);return w;}
    float yt=up-a*h,yb=-dn+LINE[lv(l)]-ASC*h-.0008f*h;
    if(t=='('||t==')'){int k=t=='('?0xe07c:0xe07f;inkp(k,x,yt,l);inkp(k+2,x,yb,l);
      float y1=up-.94f*h,y0=-dn+.955f*h,t0=yt+bb(k)->y0*h+.006f*h+10,b1=yb+bb(k+2)->y1*h-.006f*h-10;if(y1<t0)y1=t0;if(y0>b1)y0=b1;while(y1-y0>4978){bar_ext(k+1,x,y1-4978,y1,.7021f,.8018f,l);y1-=4901.5f;}if(y1>y0)bar_ext(k+1,x,y0,y1,.7021f,.8018f,l);return w;}
    int k=t=='{'?0xe078:0xe082;float ym=(up-dn)/2+LINE[lv(l)]/2-ASC*h;inkp(k,x,yt,l);inkp(k+1,x,ym,l);inkp(k+2,x,yb,l);
    float half=.2505f*(1.0476f*H-3.1f*h)+.0134f*h-.93f*(LINE[lv(l)]-h),q=.0527f;{float g1=(yt+bb(k)->y0*h-ym-bb(k+1)->y1*h)/2+.006f*h+10,g2=(ym+bb(k+1)->y0*h-yb-bb(k+2)->y1*h)/2+.006f*h+10;half=fmx(half,fmx(g1,g2));}if(half<0)half=0;(void)q;
    float m1=(yt-.1982f*h+ym+.8018f*h)/2,m2=(ym-.1982f*h+yb+.8018f*h)/2;
    if(kc){m1-=.013f*h;m2-=.013f*h;half+=.0035f*h;}
    bar_ext(0xe07b,x,m1-half,m1+half,.0527f,.5537f,l);bar_ext(0xe07b,x,m2-half,m2+half,.0527f,.5537f,l);return w;}
  if(t=='['||t==']'){
    if(H<=A_대괄호조립*h){put(t=='['?0xe049:0xe04a,x+.125f*h,up-a*H,z,H/EM);return w;}
    int k=t=='['?0xe100:0xe102;inkp(k,x,up-a*h,l);inkp(k==0xe100?0xe103:0xe104,x,-dn+LINE[lv(l)]-ASC*h-.0008f*h,l);
    float sy=H-.05f*h-1.1f*LINE[lv(l)];put(k==0xe100?0xe101:0xe105,x,up-.2f*h-a*sy,z,sy/EM);return w;}
  if(t=='|'){float q=1;put(0xe101,x,up-a*H*q,z,H*q/EM);return w;}
  if(t=='/'||t=='\\'){put(t,x,up-.85f*H,z,H/EM);return w;}
  int g=t=='<'?0x2329:t=='>'?0x232a:t=='F'?0x230a:t=='f'?0x230b:t=='C'?0x2308:t=='c'?0x2309:t=='N'?0x2225:t;
  float sx=.7f*z;if((t=='<'||t=='>')&&.2333f*H/EM>sx)sx=.2333f*H/EM;if(t=='N'&&in_bare){put(g,x,.115f*h,.7f*z,.7f*z);return fwp(7,l);}put(g,x-(t=='<'||t=='>'?.125f*h:0),up-.85f*H,sx,.7f*H/EM);return w;}
static float delim(int t,float x,float up,float dn,int l,int right){
  if(!air)return delim2(t,x,up,dn,l,right);   // 폭을 돌려준다
  float z=DRAW[lv(l)],H=(up+dn)/EM,s=EM*z;float w=air?525*(l?SC[lv(l)]*1.02f:1):gw(0xe101,Hh[lv(l)]);
  if(t=='.')return 0;
  if(t>=0x80||t=='/'||t=='\\'){int g=t=='/'?0xe054:t;const Uni*v=uni(t);float a=t=='/'?.5f:v?v->a/1000.f:.5f;float d0=t=='/'||t=='\\'?.2f:.25f;put(g,x,-dn+d0*H*EM,z,H);return a*s;}
  int one=t=='('?0xe044:t==')'?0xe045:t=='{'?0xe04b:t=='}'?0xe04c:t=='|'?0xe101:0;
  if(t=='('||t==')')w=air?375*(l?.75f:1):gw(0xe044,Hh[lv(l)]);
  if(t=='N'||t=='<'||t=='>'){float k=l?SC[lv(l)]:1,ww=t=='N'?fmx(w,.25f*H*EM):fmx(.32f*EM*k,.25f*H*EM);int g=t=='N'?0x2225:t=='<'?0x27e8:0x27e9;
    put(g,x+(ww-(t=='N'?.5f:.389f)*s)/2,up-.76f*H*EM,z,H);return ww;}
  if(t=='F'||t=='f'||t=='C'||t=='c'){float ww=fmx(w,.25f*H*EM);x+=(ww-w)/2;w=ww;}
  int big=0;
  if(t=='('||t==')'||t=='{'||t=='}')big=H>A_괄호조립*SC[lv(l)];
  if(one&&!big){float sy=H*A_괄호늘임;put(one,x,up-(air?A_괄호위:.80078f)*EM*sy,z,sy);return w;}
  int a,m=0,b,e;
  switch(t){case'(':a=0xe07c;b=0xe07e;e=0xe07d;break;case')':a=0xe07f;b=0xe081;e=0xe080;break;
    case'{':a=0xe078;m=0xe079;b=0xe07a;e=0xe07b;break;case'}':a=0xe082;m=0xe083;b=0xe084;e=0xe07b;break;
    case'[':a=0xe100;b=0xe103;e=0xe101;break;case']':a=0xe102;b=0xe104;e=0xe105;break;
    case'F':a=0;b=0xe103;e=0xe101;break;case'f':a=0;b=0xe104;e=0xe105;break;   // 바닥
    case'C':a=0xe100;b=0;e=0xe101;break;case'c':a=0xe102;b=0;e=0xe105;break;   // 천장
    default:return 0;}
  const BB*A=a?bb(a):0,*B=b?bb(b):0;int br=t=='{'||t=='}',pa=t=='('||t==')';float T0=up-(br?.230f:pa?.215f:.089f)*s,B0=-dn+(br?.212f:pa?.195f:.048f)*s;
  if(!m&&H<1.7f*SC[lv(l)]&&(t=='['||t==']')){float sy=H*A_괄호늘임;put(t=='['?0xe049:0xe04a,x+.128f*s,up-A_괄호위*EM*sy,z,sy);return w;}
  float y1=T0,y0=B0;
  if(A){piece(a,x,T0-A->y1*s,l);y1=T0-(A->y1-A->y0)*s;}
  if(B){piece(b,x,B0-B->y0*s,l);y0=B0+(B->y1-B->y0)*s;}
  if(m){const BB*M=bb(m);float c=(T0+B0)/2,h=(M->y1-M->y0)*s/2;piece(m,x,c-(M->y1+M->y0)/2*s,l);
    ext(e,x,c+h-28*z,y1+14*z,l);ext(e,x,y0-14*z,c-h+28*z,l);
  }else if(t=='('||t==')')ext(e,x,y0-65*z,y1+50*z,l);
  else if(A&&B){float sy=H-1.179f*z;if(sy>0)put(e,x,up-.25f*s-.792f*sy*EM,z,sy);}
  else ext(e,x,B?y0-60*z:-dn+.03f*s,A?y1+60*z:up-.03f*s,l);
  (void)right;return w;}
static int dcode(int i,int close){
  if(T(i,"("))return'(';if(T(i,")"))return')';if(T(i,"["))return'[';if(T(i,"]"))return']';
  if(hw&&(T(i,"lbrace")||T(i,"LBRACE")))return'L';if(hw&&(T(i,"rbrace")||T(i,"RBRACE")))return'l';if(T(i,"{")||T(i,"lbrace")||T(i,"LBRACE"))return'{';if(T(i,"}")||T(i,"rbrace")||T(i,"RBRACE"))return'}';
  if(T(i,"||")||T(i,"VERT"))return'N';if(T(i,"|")||T(i,"vert")||T(i,"LINE"))return'|';if(T(i,"<")||T(i,"langle"))return'<';if(T(i,">")||T(i,"rangle"))return'>';
  if(Tci(i,"lfloor"))return'F';if(Tci(i,"rfloor"))return'f';if(Tci(i,"lceil"))return'C';if(Tci(i,"rceil"))return'c';(void)close;if(i<nt&&!TQ[i]){int u;u8(S+TK[i],&u);if(u>=0x80||u=='/')return u==0x2016||u==0x2225?'N':u==0x27e8?'<':u==0x27e9?'>':u==0x230a?'F':u==0x230b?'f':u==0x2308?'C':u==0x2309?'c':u;}if(i<nt&&TQ[i]==1&&S[TK[i]]=='\\')return'\\';return'.';}
static void center(It*a,int l){float H=tall(a),d=mid(l)+H/2-a->up;mv(a,0,d);a->up+=d;a->dn-=d;}
static It fence(int o,It in,int c,int l){
  It r=mk(K_LR,0,l);
  if(air){                                        // 안쪽 틈을 획에서 재어 양쪽을 같게, 바깥 빈칸은 조금만 남긴다
    float u=EM*SC[lv(l)],a,b,q=(o=='|'||o=='N'?A_막대틈:A_괄호틈)*u,m=(o=='|'||o=='N'?A_막대틈-.04f:A_홀로)*u;bear(&in,&a,&b);int e0=in.p1;
    It O=mk(K_LR,0,l),C;O.w=delim(o,0,in.up,in.dn,l,0);O.p0=e0;O.p1=np;C=mk(K_LR,0,l);C.w=delim(c,0,in.up,in.dn,l,1);C.p1=np;
    float x=0,y,z;if(O.p1>O.p0){bear(&O,&y,&z);mv(&O,m-y,0);x=m-y+O.w-z+q-a+(in.ends&1?A_겹괄호틈*u:0);}
    mv(&in,x,0);x+=in.w;if(C.p1>C.p0){bear(&C,&y,&z);x+=q-b-y+(in.ends&2?A_겹괄호틈*u:0);mv(&C,x,0);x+=C.w-z+m;}
    r.w=x;r.up=in.up;r.dn=in.dn;r.room=in.room;r.p0=in.p0;r.p1=np;return r;}
  if(!air&&in.w==0&&in.p0==in.p1)in.w=.5f*Hh[lv(l)];float w=delim(o,0,in.up,in.dn,l,0);mv(&in,w,0);w+=in.w+(air&&in.lean?.07f*EM*SC[lv(l)]:0);w+=delim(c,w,in.up,in.dn,l,1);
  r.w=w;r.up=in.up;r.dn=in.dn;r.room=in.room;r.p0=in.p0;r.p1=np;return r;}
static const float H11[4]={1100,748,509,346};
static int special(int g){return g==0xe050||g==0xe051;}
static float bdr(int l){return hw&&bold?24/EM:0;}          // 굵은 글자는 600dpi 두 칸 작게 그린다
static float letterw(const Ent*e,int l){const Opt*o=opt(e->g);if(o&&!bold)return o->w[l>1?2:l]*1.1f*SC[lv(l)];
  if(air)return l>1?e->w[0]*SC[lv(l)]:e->w[lv3(l)];
  float w=e->g>0?gw(e->g,Hh[lv(l)]):0;if(w>0&&!special(e->g))return w;
  return (int)(e->w[lv3(l)]/75.f*Hh[lv(l)]/H11[lv3(l)]+.5f)*75.f;}
static float fwp(int w,int l){                    // 11pt에서 잰 픽셀 폭 w를 다른 크기로
  float f=w==3?.179f:w==4?.26f:w==7?.52f:w/14.f;return (int)(f*ppem((int)Hh[lv(l)])+.5f)*75.f;}
static float fbw(int g,int l){if(g==0x2026)return (int)(.513f*ppem((int)Hh[lv(l)])+.5f)*75.f+3*75.f*Hh[lv(l)]/1100;                    // 수식 글꼴에 없는 글자의 폭
  static const short F[][2]={{0x2032,3},{0x2033,4},{0x2208,7},{0x220b,7},{0x2225,7},{0x21c4,7},{0x2206,7},{0x2126,7},{0x2211,7},{0x222b,7},{0x222e,7},{0x2026,10},{0x2135,4},{0x2020,4},{0x2021,3},{0,0}};
  int w=7;for(int i=0;F[i][0];i++)if(F[i][0]==g)w=F[i][1];return fwp(w==10?7:w,l)+(w==10?3*75.f*Hh[lv(l)]/1100:0);}
static float pad1(int l){return (int)(.1155f*LINE[lv(l)]/37.5f+.5f)*37.5f;}   // 한글 상자가 위아래로 더 차지하는 높이
static It fallback(int g,int kind,int l){          // 0.7배 크기로 0.1em 올려 그리고, 상자는 위아래로 0.1em씩 크다
  float u=EM*SC[lv(l)];It r=mk(kind,fbw(g,l),l);r.up+=pad1(l);r.dn+=pad1(l);put(g,0,g==0x2026?-.24f*u:air?.115f*u:pad1(l),.7f*SC[lv(l)],.7f*SC[lv(l)]);r.p1=np;return r;}
static int lowg(int g){if(g>=97&&g<=122)g+=0xe0e5-97;if(g>=0xe0e5&&g<=0xe0fe)return !((1<<(g-0xe0e5))&(1<<1|1<<3|1<<5|1<<7|1<<10|1<<11));
  if(g>=0xe09d&&g<=0xe0b4){int k=g-0xe09d;return !((1<<k)&(1<<1|1<<3|1<<5|1<<7|1<<10|1<<13|1<<20|1<<22));}return 0;}
static It glyph(const Ent*e,int l){
  if(!air){int g=e->g==0xe050?0x2032:e->g==0xe051?0x2033:e->g==0x25b3&&e->k[0]=='t'?0x2206:e->g==0x3a9?0x2126:e->g==-3?0x2026:e->g==0xe0b5?0x2135:e->g==0x3d2?0xe0c1:e->g==0x131?0xe0b7:e->g==0x237?0xe0b8:e->g==0x2127?0xe0b9:e->g;
    if(hw){static const struct{const char*k;int g;}X[]={{"IDENTICAL",0x2237},{"HLEFT",0x2524},{"MSANGLE",0x2221},{"SANGLE",0x2222},{"TRIANGLED",0x2207},{"LLL",0x22d8},{"varrho",0x3f1},{"varupsilon",0xe0c1},{0,0}};for(int i=0;X[i].k;i++)if(seq(e->k,X[i].k))g=X[i].g;}if(g>=0x2000&&!adv(g))return fallback(g,e->kind,l);if(e->g==0xe050||e->g==0xe051)return fallback(g,e->kind,l);}
  float z=DRAW[lv(l)];It r=mk(e->kind,letterw(e,l),l);if(!e->g)unknown=1;
  if(e->g==-3){for(int i=0;i<3;i++)put(0xe053,i*r.w/3,0,z,z);r.p1=np;return r;}
  if(e->g){float dy=0;int g=e->g;
    if((g>=0xe044&&g<=0xe04f)||g==0xe052||g==0xe053||g==0xe055||g==0xe056||!air&&g==0xe057)dy=(air?A_연산자올림:.85f-ASC)*EM*SC[lv(l)];
    if(g<128)dy=(air?A_로만올림:(1/15.f))*EM*SC[lv(l)];
    float dx=0;if(g==0xe050){dy=.1f*EM*SC[lv(l)];dx=.08f*EM*SC[lv(l)];if(air){dy=A_프라임높이*EM*SC[lv(l)];z*=A_프라임크기;}}
    if(g==0x2208||g==0x220b||g==0x2225||g==0x21c4||g==0x2135||g==0x2020||g==0x2021||g==0x3a9||g==0x2211||g==0x222b||g==0x222e){dy=.1f*EM*SC[lv(l)];r.up+=dy;r.dn+=dy;}
    Prim*p=put(g,dx,dy,z,z);if(g>=0xe000&&g<=0xe019)p->sk=A_기울기;small(p,l);
    if(bold){p->w=1;p->o=0;if(hw){p->sx-=bdr(l);r.w+=75;}else if((g>=0xe0e5&&g<=0xe0fe)||(g>=0xe000&&g<=0xe03d))r.w+=75*SC[lv(l)];}
    r.low=(g>=0xe0e5&&g<=0xe0fe);if(hw)r.low=lowg(g);}
  int c=e->k[0];r.cap=(c>='A'&&c<='Z')||e->g==0xe0c4||!air&&c=='r'&&e->k[1]=='m'&&e->k[2]==' '&&e->k[3]<='Z';if(e->kind!=K_ORD&&e->kind!=K_SYM)r.cap=0;if(c=='s'&&e->k[1]=='m')r.cap=1;if(e->g==0x2207)r.cap=2;r.p1=np;return r;}
static It text(int i,int l){           // 따옴표 글과 함수 이름
  It r=mk(TQ[i]==1?K_WORD:K_FUNC,0,l);r.gp=TG[i];float z=DRAW[lv(l)],zb=bdr(l);int up1=TQ[i]!=1||upright;int a=TK[i],e=a+TL[i];float x=0;int pk=0;
  while(a<e){int u;a+=u8(S+a,&u);float pad=0;
    if(hw&&TQ[i]==1){int k=u=='+'||u=='-'?1:u=='='||u=='<'||u=='>'?2:u==','?3:u=='('||u=='['?4:u==')'||u==']'?5:6;     // 1 연산자 2 관계 3 쉼표 4 여는 5 닫는 6 그 밖
      float p=k<3?gk(l,k+1):0;if(pk){if(k<3&&pk>4)x+=p;if(k>3&&k<6&&pk==6)x+=g7(l);}
      if(a<e){if(k<3)pad=p;if(k==3)pad=g7(l);}pk=k;}
    if(u<128&&al(u)&&!up1){char b[2]={(char)u,0};const Ent*q=find(b,1);Prim*p=put(q->g,x,0,z,z);if(q->g<=0xe019)p->sk=A_기울기;small(p,l);x+=letterw(q,l);}
    else if(u<128&&al(u)){char b[5]={'r','m',' ',(char)u,0};const Ent*q=find(b,4);small(put(u,x,(air?A_로만올림:(1/15.f))*EM*SC[lv(l)],z,z),l);x+=letterw(q,l);}
    else if(u==' ')x+=(hw?.125f:.25f)*EM*SC[lv(l)];
    else{char b[2]={(char)u,0};const Ent*q=u<128?find(b,1):0;if(q&&q->g>0){small(put(q->g,x,hw&&(q->g>=0xe044&&q->g<=0xe04f||q->g==0xe052||q->g>=0xe055&&q->g<=0xe057)?(.85f-ASC)*Hh[lv(l)]:0,z,z),l);x+=letterw(q,l);}else if(!air){put(u,x,pad1(l),.7f*SC[lv(l)],.7f*SC[lv(l)]);x+=fwp(7,l);r.up=fmx(r.up,UPB[lv(l)]+pad1(l));r.dn=fmx(r.dn,LINE[lv(l)]-UPB[lv(l)]+pad1(l));}else{put(u,x,0,z,z);x+=1050*SC[lv(l)];}}x+=pad;}
  if(hw){r.low=np>r.p0;for(int k=r.p0;k<np;k++)if(!lowg(P[k].g))r.low=0;}
  if(hw&&bold)for(int k=r.p0;k<np;k++){static float ad;if(k==r.p0)ad=0;P[k].x+=ad;if(P[k].g<0x2e80||P[k].g>=0xe000&&P[k].g<0xe200){int c=75;P[k].w=1;ad+=c;x+=c;}}
  if(zb>0)for(int k=r.p0;k<np;k++)P[k].sx-=zb;
  r.w=x;r.p1=np;return r;}
static float beside(It*b,It*s,float tuck,float U){  // 첨자 s를 본글자 b에서 A_첨자틈만큼 띄우려면 옮길 거리. tuck: 본글자의 오른쪽 끝 안으로 들어갈 수 있는 한도
  float a,e,lo,hi,q;It t=*b;t.w=0;if(b->p1<=b->p0||s->p1<=s->p0)return 0;bear(&t,&a,&e);hi=-e;t=*s;bear(&t,&lo,&e);
  q=apart(b->p0,b->p1,s->p0,s->p1);return q>FAR/2?hi-tuck-lo:fmx((s->ends==8?A_첨자틈분수:A_첨자틈)*U-q,hi-tuck-lo);}
static It scripts(It b,It*u,It*d,int l){
  float s=bsz(l+1),um=mid(l+1);It r=b;r.p1=np;
  if(b.kind==K_LIM||b.kind==K_BIG){float w=b.w;if(u)w=fmx(w,u->w);if(d)w=fmx(w,d->w);
    mv(&b,(w-b.w)/2,0);if(u){mv(u,(w-u->w)/2,b.up+u->dn+(air?A_첨자내림*EM:0));r.up+=tall(u);}if(d){mv(d,(w-d->w)/2,-b.dn-d->up+(air?A_한계아래*EM:0));r.dn+=tall(d);}
    r.w=w;return r;}
  if(b.kind==K_INT&&hw){float h=Hh[lv(l)],w=b.w,y,m=mid(l),h2=px(2*h)*75.f/2;   // 위끝과 아래끝은 적분 상자의 끝에 놓이고, 키가 크면 가운데 선에서 밀려난다
    if(u){y=fmx(m+h2-.1142f*h-um,m+u->dn);mv(u,b.w-.01f*h,y);r.up=fmx(b.up,y+u->up);w=fmx(w,b.w+u->w);}
    if(d){y=-fmx(h2-m+um,d->up-m);float dx=kc&&!l?.26f:.56f;mv(d,b.w-dx*h,y);r.dn=fmx(b.dn,d->dn-y);w=fmx(w,b.w-(dx-.01f)*h+d->w);}
    r.w=w;return r;}
  if(b.kind==K_INT){float h=LINE[lv(l+1)]/2;float w=b.w;
    if(u){mv(u,b.w-A_적분위왼*EM*SC[lv(l)],b.up-h+u->dn+A_첨자내림*EM);r.up+=tall(u)-h;w=fmx(w,b.w+u->w);}
    if(d){float x=b.w-605*(l?SC[lv(l)]:1);mv(d,x,-b.dn+h-d->up+A_첨자내림*EM);r.dn+=tall(d)-h;w=fmx(w,x+d->w);}
    r.w=w;return r;}
  float md=(b.up-b.room-b.dn)/2,nsub=d?d->sub:0;if(u&&d)nsub=u->sup;float ex=0,w=0;
  if(!air){float ctr=(b.up-b.room-b.dn)/2;if(b.p0==b.p1&&b.w==0)b.up=ctr,b.dn=b.kind==K_SWITCH?LINE[lv(l)]/2-.35f*Hh[lv(l)]:-ctr;
    float su=0,sd=0,ux=0,uy=0,dx=0,dy=0;It b0=b,u0,d0;if(u)u0=*u;if(d)d0=*d;                              // 첨자 안에서 가장 작은 첨자의 크기
    if(u){su=u->sup?u->sup:u->sub?u->sub:s;float rise=fmx(b.up-.25f*su-um,ctr+u->dn);r.up=fmx(r.up,rise+u->up);if(b.cap&&!b.scr&&!(d&&b.p1==b.p0+1&&P[b.p0].g==0x221e))ex=.15f*unit(l);if(b.pc?b.pc==1:b.cap==2){mv(u,b.w,rise);ux=b.w;}else{mv(u,b.w+ex,rise);ux=b.w+ex;}uy=rise;w=u->w;}
    if(d){sd=u?su:d->sub?d->sub:d->sup?d->sup:s;float drop=fmx(b.dn-.2f*sd+um,d->up-ctr);r.dn=fmx(r.dn,drop+d->dn);mv(d,b.w,-drop);dx=b.w;dy=-drop;w=fmx(w,d->w);}
    if(hw&&nmg<2000){Mg*m=MG+nmg++;m->b=b0;m->hu=!!u;m->hd=!!d;if(u)m->u=u0;if(d)m->d=d0;m->ux=ux;m->uy=uy;m->dx=dx;m->dy=dy;r.mi=nmg;}
    r.w=b.w+ex+w;r.exw=(int)ex;r.scr=1;r.low=0;r.room=u?b.room+r.up-b.up:b.room;r.isfunc=b.kind==K_FUNC;r.cap=0;if(b.kind!=K_CLOSE)r.kind=K_SCR;r.sup=su;r.sub=sd;return r;}
  if(u){float rise=b.up-(u->sup?.25f*u->sup+um:u->sub?.373f*unit(l):.605f*s);rise=fmx(rise,md-(air&&!b.room&&b.kind!=K_LR&&b.kind!=K_FRAC?.12f*unit(l):0)+u->dn);r.up=fmx(r.up,rise+u->up);
    if(b.cap&&!b.scr&&!air)ex=.15f*unit(l);{mv(u,b.w+ex,0);if(b.cap==2)ex=0;}mv(u,0,rise+A_첨자내림*EM);w=u->w;}
  if(d){float drop=b.dn+(nsub?um-.2f*nsub:d->sup?.145f*unit(l):.15505f*s);drop=fmx(drop,d->up-md);r.dn=fmx(r.dn,drop+d->dn);mv(d,b.w,-drop+A_첨자내림*EM);w=fmx(w,d->w);}
  if(air){float U=EM*SC[lv(l)],xu=u?beside(&b,u,A_위첨자물림*U,U):0,xd=d?beside(&b,d,A_아래첨자물림*U,U):0;   // 획의 모양을 따라 모든 글자에서 같은 틈
    if(u&&d&&xu-xd<A_첨자맞춤*U&&xd-xu<A_첨자맞춤*U)xu=xd=fmx(xu,xd);                       // 거의 같은 자리면 세로로 맞춘다
    w=0;if(u){mv(u,xu,0);w=fmx(w,xu+u->w);}if(d){mv(d,xd,0);w=fmx(w,xd+d->w);}}
  r.w=b.w+ex+w;r.scr=1;r.low=0;r.room=u?b.room+r.up-b.up:b.room;r.isfunc=b.kind==K_FUNC;r.cap=0;
  if(b.kind!=K_CLOSE)r.kind=K_SCR;
  r.sup=u?(u->sup?u->sup:s):0;r.sub=d?(d->sub?d->sub:s):0;return r;}
static int isup(int i){return T(i,"^")||Tci(i,"sup");}
static int isdn(int i){return T(i,"_")||Tci(i,"sub");}
static int morerun(void){return pos>0&&pos<nt&&TR[pos]==TR[pos-1]&&!T(pos,"over")&&!T(pos,"atop")&&!T(pos,"choose")&&!T(pos,"smallover")&&!Tci(pos,"right")&&!T(pos,"from")&&!T(pos,"to")&&!isup(pos)&&!isdn(pos);}
static It attach(It b,int l);
static It arg(int l){                                 // 첨자 한 덩이
  if(hw&&T(pos,"}"))return mk(K_GROUP,0,l);
  if(pos>=nt)return mk(K_GROUP,0,l);
  if(T(pos,"{")){pos++;It r=row(l,'}');if(T(pos,"}"))pos++;r.kind=K_GROUP;return r;}
  if(!hw)return item(l);
  int s0=ns,p0=np;It a=item(l);
  if(!morerun())return a;
  push(a);while(morerun())push(item(l));
  return joined(s0,p0,l,K_GROUP);}
static It swq;static int swh;
static It attach(It b,int l){
  while(pos<nt){int up=isup(pos),dn=isdn(pos),fr=T(pos,"from")&&(!hw||b.kind==K_BIG||b.kind==K_INT||b.kind==K_LIM),to=(b.kind==K_BIG||b.kind==K_INT||b.kind==K_LIM)&&T(pos,"to");
    if(!up&&!dn&&!fr&&!to)break;
    It U,D;int hu=0,hd=0;if(hw&&!tx&&to&&b.kind==K_LIM){pos=nt;break;}
    for(int k=0;k<2&&pos<nt;k++){
      int a=isup(pos)||((fr||hd)&&T(pos,"to")),c=isdn(pos)||T(pos,"from");if(!hd&&!a&&to&&T(pos,"to"))a=1;
      if(a&&!hu){pos++;if(hw&&!tx&&T(pos-1,"sup")&&(T(pos,"_")||T(pos,"^"))){pos=nt;break;}if(hw&&!tx&&b.kind==K_LIM&&(T(pos,"_")||T(pos,"^"))){pos=nt;break;}int n0=np;U=arg(l+1);if(hw&&isup(pos))U=attach(U,l+1);hu=1;if(hw&&!tx&&b.kind==K_LIM&&P[b.p0].g<128){np=n0;U=mk(K_GROUP,0,l+1);U.up=U.dn=0;}}else if(c&&!hd){pos++;D=arg(l+1);if(hw&&isdn(pos))D=attach(D,l+1);hd=1;}else break;}
    int p0=b.p0;
    if(hw&&b.mi&&hu!=hd&&b.kind==K_GROUP&&MG[b.mi-1].hu==hd&&MG[b.mi-1].hd==hu){Mg*m=MG+b.mi-1;b=m->b;
      if(hu){D=m->d;hd=1;mv(&D,-m->dx,-m->dy);
        if(!tx&&pos<nt&&!T(pos,"}")&&!T(pos,"#")&&!T(pos,"&")&&!T(pos,"over")&&!T(pos,"atop")&&!T(pos,"choose")&&!Tci(pos,"right")&&!isup(pos)&&!isdn(pos)){int k=D.p0;It q=item(l+1);q.kind=q.kind;mv(&D,q.w,0);D.w+=q.w;D.up=fmx(D.up,q.up);D.dn=fmx(D.dn,q.dn);U.p1=U.p1;D.p0=k;mv(&q,0,0);It e=D;e.p0=q.p0;e.p1=q.p1;swq=q;swh=1;}}
      else{U=m->u;hu=1;mv(&U,-m->ux,-m->uy);}}
    if(hw&&!tx){if(hu&&U.p0==U.p1&&U.w==0)hu=0;if(hd&&D.p0==D.p1&&D.w==0)hd=0;if(!hu&&!hd){b.p0=p0;b.p1=np;continue;}}
    b=scripts(b,hu?&U:0,hd?&D:0,l);if(swh){swh=0;mv(&swq,MG[nmg-1].dx,MG[nmg-1].dy);}b.p0=p0;b.p1=np;}
  return b;}
static It operand(int l){It a=arg(l);return attach(a,l);}
static float ixh;                                 // 근호 첨자의 글자 키
static int allxh(It*c){                           // n, m처럼 키 작은 소문자로만 되어 있는가
  if(c->p1<=c->p0)return 0;
  for(int i=c->p0;i<c->p1;i++){int k=P[i].g-0xe0e5;if(k<0||k>25||((1<<k)&((1<<1)|(1<<3)|(1<<5)|(1<<7)|(1<<8)|(1<<9)|(1<<10)|(1<<11)|(1<<19))))return 0;}   // b d f h i j k l t
  return 1;}
static It root2(It in,It*ix,int l){                // 근호 기호의 폭은 픽셀, 근호 안의 뒤쪽 여백은 0.17em
  np=in.p1;for(int i=np-1;i>=in.p0;i--);float k=SC[lv(l)],u=EM*k;It r=mk(K_STRUCT,0,l);r.up=0;float top=in.up+.15f*u,ht=in.up+.1f*u,lr=LINE[lv(l)]/Hh[lv(l)]-1,sy=tall(&in)/(1+lr)+(lr*u>10?fmn(.1f*u-(u==1100?8.1f:.426f*lr*u),.0932f*u):lr<0?.1f*u-2:.1f*u),y=ht-ASC*sy,z=DRAW[lv(l)],x0=0,g=gw(0xe05c,Hh[lv(l)]);
  if(ix){float re=px(u/2)*75;if(ix->w>re)x0=ix->w-re;{float y=(top-in.dn)/2+ix->dn+(tall(ix)>.573f*tall(&in)?-.0225f:.0255f)*u-.021f*tall(&in);mv(ix,x0+re-ix->w,y);r.up=y+ix->up;}}
  put(0xe05c,x0,y,z,sy/EM);mv(&in,x0+g,0);rule(x0+g-.02f*u,in.up+(.28f-ASC+.60400390625f)*u,in.w+.17f*u,A_줄굵기*u);
  r.w=x0+g+in.w+.17f*u;r.up=fmx(r.up,top);r.dn=in.dn-(lr>0?.0102f*u:0);r.room=.15f*u;return r;}
static It root(It in,It*ix,int l){
  if(!air)return root2(in,ix,l);
  float k=SC[lv(l)],u=EM*k;It r=mk(K_STRUCT,0,l);float top=in.up+.15f*u,ht=top-A_근호위*u,hb=-in.dn+(l?-.018f:in.dn>.25f*u?.048f:.018f)*u;
  const BB*b=bb(0xe05c);float sy=(ht-hb)/((b->y1-b->y0)*EM),y=ht-b->y1*EM*sy,z=l?DRAW[lv(l)]*.985f:DRAW[0],x0=0;
  if(air){float s=l?z/DRAW[0]:1,hook=y+.3171f*EM*sy;x0=-(.2246f*EM*s-A_근호앞*u);   // 근호 앞의 빈칸을 줄인다
    if(ix&&ix->p1>ix->p0){float a,b;bear(ix,&a,&b);float half=(ix->w-a-b)/2,tp=ht<hook+A_근호첨자높이*u?ht:hook+A_근호첨자높이*u,by=tp-ixh;   // 숫자든 문자든 윗끝을 근호의 윗선에 맞춘다. 키 큰 근호에서는 꺾인 끝을 따라 내려온다
      float c=.42f*EM*s,wall=(.54f+((by-y)/(sy*EM)+.0806f)*.4807f)*EM*s-A_근호첨자벽*u-half;if(c>wall)c=wall;   // 꺾인 끝 위 가운데. 넓으면 오른쪽 빗금에서 물러난다
      x0=fmx(x0,A_근호첨자앞*u-(c-half));mv(ix,x0+c-half-a,by);}
    else ix=0;}
  else if(ix){float re=.413f*u;if(ix->w>re)x0=ix->w-re;mv(ix,x0+re-ix->w,(top-in.dn)/2+.036f*u);}
  float kk=l?k*1.053f:1,sw=1237*kk;put(0xe05c,x0,y,z,sy);
  mv(&in,x0+A_근호안*EM*kk,0);rule(x0+A_근호줄*EM*kk,ht-A_줄굵기*u/2,sw+in.w-(A_근호줄+.02f)*EM*kk,A_줄굵기*u);
  r.w=x0+sw+in.w;r.up=top;r.dn=in.dn;r.room=.15f*u;if(air&&ix)r.ends=4;return r;}
static It accent2(int kind,It in,int l){
  float u=Hh[lv(l)],room=.2f*LINE[lv(l)],z=DRAW[lv(l)],lh=LINE[lv(l)],ep=ppem((int)u)*75.f,low=in.low||in.w==0?.1f*lh:0,gw7=gw(0xe101,(int)u);if(in.w==0)in.w=.5f*u;It r=mk(K_STRUCT,in.w,l);r.up=in.up;r.dn=in.dn;r.sup=in.sup;r.sub=in.sub;r.lean=in.cap==1;
  if(kind<=3){float w=fmx(in.w,kind==1?1.3f*u-.9f*LINE[lv(l)]:gw7),mg=kind==1?.0455f*u+.21f*(lh-u):.05f*u-.06f*(lh-u),off=(w-in.w)/2;r.w=kind==1?w+.1f*u-.13f*(lh-u):w+2*mg;w=in.w;
    if(kind==3){mv(&in,mg+off,0);rule(mg,-in.dn-.036f*u,w,A_줄굵기*u);r.dn+=room;return r;}
    float y=in.up+(kind==1?.4f*lh:.3f*lh-low)-ASC*u,x0=mg-(kind==1?.021f*u:0);mv(&in,mg+off,0);
    rule(x0,y+.604f*u,w,A_줄굵기*u);
    if(kind==1)put(0xe06e,x0+w-(.776f*u-LINE[lv(l)]/2),y,z,z);
    if(kind==2){put(0xe06e,x0+w-.2965f*ep,y,z,z);put(0xe06c,x0-.1965f*ep,y,z,z);}
    r.up+=room;r.room=room;return r;}
  static const int g[]={0xe063,0xe066,0xe05f,0xe060,0xe05d,0xe05e,0xe064,0xe065};int c=g[kind-4];if(kind==11&&low)low=.066f*u;float y=in.up+.3f*lh-low-ASC*u-(kind==11?.012f*u:0);
  float w=fmx(in.w,gw(c,(int)u)),mx=(kind==4||kind==10?8:6)*u,sx=fmn(2*w,mx);r.w=w;mv(&in,(w-in.w)/2,0);
  if(kind==4||kind==5||kind>=10)put(c,w/2+(kind==5?.05f*u-.35f*sx:.047f*u-.2988f*sx),y,xw(sx,u)/EM,z);
  else{float q=kind<8?.35f:kind==8?.1985f:.225f;put(c,w/2-q*ep,y,z,z);}
  if(kind==11)r.dn+=.08f*u;r.up+=room;r.room=room;return r;}
static It accent(int kind,It in,int l){
  if(!air)return accent2(kind,in,l);
  float k=SC[lv(l)],u=EM*k,room=.2f*LINE[lv(l)],z=DRAW[lv(l)],low=in.low?(air&&kind>=4?.26f:.1f)*u:0;It r=mk(K_STRUCT,in.w,l);r.up=in.up;r.dn=in.dn;r.lean=in.cap==1;
  if(kind<=3){float w=fmx(in.w,(kind==1?.36f:.477f)*u),mg=.046f*u,rw=in.w,off=(w-in.w)/2;r.w=w+2*mg;
    if(kind==3){mv(&in,mg+off,0);rule(mg,-in.dn-.06f*u,rw,A_줄굵기*u);r.dn+=room;return r;}
    float y=in.up-(kind==1?A_화살위*u:A_바위*u+low),x0=mg-(kind==1?A_장식안*u:0);mv(&in,mg+(kind==1?off/2:off),0);
    rule(x0,y+.604f*u,rw,A_줄굵기*u);
    if(kind==1)put(0xe06e,x0+rw-A_화살촉*u,y,z,z);
    if(kind==2){put(0xe06e,x0+rw-.29f*u,y,z,z);put(0xe06c,x0-.19f*u,y,z,z);}
    r.up+=room;r.room=room;return r;}
  static const int g[]={0xe063,0xe066,0xe05f,0xe060,0xe05d,0xe05e,0xe064,0xe065};int c=g[kind-4];float y=in.up-A_바위*u-low;
  if(kind==4||kind==5||kind>=10){float w=fmx(in.w,.545f*u);r.w=w;mv(&in,(w-in.w)/2,0);
    put(c,kind==5?-(.2f*w-.045f*u):-.107f*(w-.49f*u),y,w/EM*2,z);}
  else{float q=kind<8?.343f:kind==8?.193f:.22f;put(c,in.w/2-q*u,y,z,z);r.w=fmx(in.w,.4f*u);}
  r.up+=room;r.room=room;return r;}
// ---- 표 ----
#define MR 24
#define MC 16
static int eqtop;
static const float kgap=.138f,kcol=.205f;   // 평가원 시험지의 행 간격, 조건 앞 간격
static It table(int l,int align,float cgap){if(kc&&align==0)cgap=kcol;float rgap=align==3?(air||eqtop?.1f:0):air?.143f:kc&&align<3?kgap:A_행간격;eqtop=0;int tops=align>=4;if(tops)align-=4;int ag=aug;aug=0;            // 여는 { 다음부터
  static It C[8][MR][MC];static int dep=0;if(dep>7){unknown=1;return mk(K_GROUP,0,l);}
  It (*c)[MC]=C[dep];dep++;static int NCs[8][MR];int*nc=NCs[dep-1];int nr=0,mc=0,p0=np;float u=EM*SC[lv(l)];
  while(nr<MR){nc[nr]=0;for(;;){It a=row(l,'&');if(hw&&align<3&&a.p0==a.p1&&a.w==0&&(T(pos,"&")||nc[nr]||!tx))a.w=tx?gw(0xe101,(int)Hh[lv(l)]):px(Hh[lv(l)]*.5f)*75;if(nc[nr]<MC)c[nr][nc[nr]++]=a;if(T(pos,"&")){pos++;continue;}break;}
    if(nc[nr]>mc)mc=nc[nr];nr++;if(T(pos,"#")){pos++;continue;}break;}
  if(T(pos,"}"))pos++;
  if((!hw||tx)&&nr>1&&nc[nr-1]==1&&c[nr-1][0].w==0&&c[nr-1][0].p0==c[nr-1][0].p1)nr--;
  float cw[MC]={0},up[MR],dn[MR],mu[MR]={0},md[MR]={0},H=0;
  for(int i=0;i<nr;i++){up[i]=dn[i]=LINE[lv(l)]/2;for(int j=0;j<nc[i];j++){cw[j]=fmx(cw[j],c[i][j].w);mu[i]=fmx(mu[i],c[i][j].up);md[i]=fmx(md[i],c[i][j].dn);float t=tall(&c[i][j])/2;up[i]=fmx(up[i],t);dn[i]=up[i];}if(align==3){up[i]=dn[i]=(mu[i]+md[i])/2;if(!air&&2*up[i]<LINE[lv(l)])up[i]=dn[i]=LINE[lv(l)]/2;}H+=up[i]+dn[i]+(i?rgap*u:0);}
  float ax=mid(l),y=ax+H/2,W=0;for(int j=0;j<mc;j++)W+=cw[j]+(j?cgap*u:0);
  for(int i=0;i<nr;i++){y-=up[i];float x=0;for(int j=0;j<nc[i];j++){float o=cw[j]-c[i][j].w;int al2=align==3?(j%2?0:2):align;mv(&c[i][j],x+(al2==0?0:al2==1?o/2:o),align==3||tops?y+up[i]-(tops?c[i][j].up:mu[i]):y-(c[i][j].up-c[i][j].dn)/2);x+=cw[j]+cgap*u;}y-=dn[i]+rgap*u;}
  if(ag&&ag<mc){float x=0;for(int j=0;j<ag;j++)x+=cw[j]+cgap*u;rule(x-cgap*u/2,ax,A_줄굵기*u,H);}
  It r=mk(K_STRUCT,W,l);r.up=ax+H/2;r.dn=H/2-ax;r.p0=p0;r.p1=np;dep--;return r;}
static int eqsk,eqat,eqst;
static It eqtab(int l){int p0=np,nr=0;float u=EM*SC[lv(l)],H=0,W=0,M=0,rg=(eqtop?.1f:0)*u;static It C[4][MR];static int dep=0;eqtop=0;if(dep>3){unknown=1;return mk(K_GROUP,0,l);}It*c=C[dep++];float rel[MR];int eg[MR],ek[MR],k0=eqsk,a0=eqat;
  while(nr<MR){eqsk=1;eqat=-1;It a=row(l,'&');int e=eqat;eqsk=0;if(a.w==0&&a.p0==a.p1&&(!nr||1))a.w=px(Hh[lv(l)]*.5f)*75;
    rel[nr]=e>=0&&e<a.p1?P[e].x:-1;eg[nr]=e;ek[nr]=e>a.p0&&e<a.p1&&!eqst&&P[e].g==0xe047?2:0;if(ek[nr])rel[nr]-=gk(l,3)-.2f*Hh[lv(l)];M=fmx(M,rel[nr]);if(tall(&a)<LINE[lv(l)]){a.up=LINE[lv(l)]/2+mid(l);a.dn=LINE[lv(l)]-a.up;}H+=tall(&a)+(nr?rg:0);c[nr++]=a;if(T(pos,"#")){pos++;continue;}break;}
  if(T(pos,"}"))pos++;float y=mid(l)+H/2;for(int i=0;i<nr;i++){float x=rel[i]<0?0:M-rel[i];mv(&c[i],x,y-c[i].up);if(eg[i]>c[i].p0&&eg[i]<c[i].p1&&ek[i]){It t=c[i];t.p0=eg[i];mv(&t,-(gk(l,ek[i]+1)-.2f*Hh[lv(l)]),0);}W=fmx(W,x+c[i].w);y-=tall(&c[i])+rg;}
  dep--;eqsk=k0;eqat=a0;It r=mk(K_STRUCT,W,l);r.up=mid(l)+H/2;r.dn=H/2-mid(l);r.p0=p0;r.p1=np;return r;}
static It bigsign(const Ent*e,int l,int small){
  float k=SC[lv(l)];int I=e->kind==K_INT;It r=mk(e->kind,air?e->w[0]*k:I?gw(e->g,2*Hh[lv(l)])+.06f*Hh[lv(l)]:gw(e->g,(int)(1.8f*Hh[lv(l)]+.5f)),l);
  if(small){r.kind=K_SYM;put(e->g,0,0,DRAW[lv(l)],DRAW[lv(l)]);r.w=.7f*EM*k;r.p1=np;return r;}
  if(I){float h=2050*k;r.up=h/2+.305f*EM*k;r.dn=h-r.up;if(hw){{float h2=px(2*Hh[lv(l)])*75.f/2;r.up=mid(l)+h2-.1142f*Hh[lv(l)];r.dn=h2-mid(l);}int g2=2*Hh[lv(l)];put(e->g,0,mid(l)+px(g2)*37.5f-ASC*g2,dsz(g2)/EM-bdr(l),g2/EM);if(bold){P[np-1].w=1;r.w+=75;}}else put(e->g,0,A_적분자리*EM*k,A_적분크기*k,A_적분크기*k);}
  else{float h=1462.5f*k;if(hw)h=.75f*px(1.8f*Hh[lv(l)])*75;r.up=mid(l)+h/2;r.dn=h-r.up;if(hw){int g2=(int)(1.8f*Hh[lv(l)]+.5f);put(e->g,0,mid(l)+px(g2)*37.5f-ASC*g2-.09f*Hh[lv(l)],dsz(g2)/EM-bdr(l),g2/EM);if(bold){P[np-1].w=1;r.w+=75;}}else put(e->g,0,A_합자리*EM*k,A_합크기*k,A_합크기*k);}
  r.p1=np;return r;}
static It limword(const char*w,int l){float k=SC[lv(l)];It r=mk(K_LIM,0,l);float h=air?1350*k:px(1.2f*Hh[lv(l)])*75,x=0;r.up=h/2+(air?.361f*EM*k:mid(l));r.dn=h-r.up;
  for(;*w;w++){put(*w,x,air?A_극한자리*EM*k:r.up-.85f*(int)(1.2f*Hh[lv(l)]+.5f),air?A_극한크기*k:dsz((int)(1.2f*Hh[lv(l)]+.5f))/EM,air?A_극한크기*k:dsz((int)(1.2f*Hh[lv(l)]+.5f))/EM);x+=(*w=='m'?1.0065f*EM:*w=='L'?.75f*EM:*w=='s'?.572f*EM:*w=='u'||*w=='p'||*w=='n'?.655f*EM:*w=='f'?.41f*EM:.349f*EM)*k;}
  if(!air){int h=1.2f*Hh[lv(l)]+.5f;x=0;float W=0;const char*q="";(void)q;for(int i=r.p0;i<np;i++){P[i].x=x;x+=adv(P[i].g)/1024.f*h;W+=gw(P[i].g,h);}x=W;}
  r.w=x;r.p1=np;return r;}
static It item0(int l){
  int i=pos++;int p0=np;
  if(TQ[i]==1)return text(i,l);
  if(TQ[i]==3){const Ent*e=find("#",1);return glyph(e,l);}
  if(TQ[i]==2&&!air)return fallback(0x2033,K_PRIME,l);
  if(TQ[i]==2){const Ent*e=find("'",1);It a=glyph(e,l),b=glyph(e,l);mv(&b,.139f*(air?A_프라임크기:1)*EM*SC[lv(l)],0);a.w=300*SC[lv(l)];a.p1=np;return a;}
  if(T(i,"{")){It r=row(l,'}');if(T(pos,"}"))pos++;r.kind=K_GROUP;return r;}
  if(Tci(i,"rm")){upright=1;return mk(K_SWITCH,0,l);}
  if(Tci(i,"it")){upright=0;bold=0;return mk(K_SWITCH,0,l);}
  if(hw&&Tci(i,"bold")){int o=bold;bold=1;It r=arg(l);bold=o;return r;}
  if(Tci(i,"bold")){bold=1;return mk(K_SWITCH,0,l);}
  if(T(i,"`"))return mk(K_THIN,(int)(EM*SC[lv(l)]/8),l);
  if(T(i,"~"))return mk(K_SPACE,EM*SC[lv(l)]/2,l);
  if(hw&&!TQ[i]&&TL[i]==3&&S[TK[i]]=='L'&&S[TK[i]+1]=='I'&&S[TK[i]+2]=='M'){It r=mk(K_ORD,0,l);for(const char*q="LIM";*q;q++){char b[2]={*q,0};const Ent*e=find(b,1);if(!e)break;Prim*p=put(e->g,r.w,0,DRAW[lv(l)],DRAW[lv(l)]);small(p,l);r.w+=letterw(e,l);}r.p1=np;return r;}
  if(T(i,"lim")||T(i,"Lim")){int L=T(i,"Lim");It r=limword(L?"Lim":"lim",l);return r;}
  if(T(i,"limsup")||T(i,"liminf")){It r=limword("lim",l);It b=limword(T(i,"limsup")?"sup":"inf",l);r.w+=b.w;mv(&b,r.w-b.w,0);r.p1=np;return r;}
  if(hw&&!air&&(T(i,"sqrt")||T(i,"root"))){int k=pos,d=0,of=0;
    if(T(k,"{")){for(;k<nt;k++){if(T(k,"{"))d++;if(T(k,"}")&&!--d){k++;break;}}of=T(k,"of");}
    else if(k<nt){k++;while(k<nt&&TR[k]==TR[k-1]&&!T(k,"of"))k++;of=T(k,"of");}
    if(!of){It a=operand(l);if(a.w==0&&a.p0==a.p1){a.w=px(Hh[lv(l)]*.5f)*75;a.up=LINE[lv(l)]/2+mid(l);a.dn=LINE[lv(l)]-a.up;}return root(a,0,l);}}
  if(T(i,"sqrt")&&(air||!hw))return root(operand(l),0,l);
  if((T(i,"root")||T(i,"sqrt"))&&!air){float sv[6][NL];memcpy(sv[5],DRAWY,sizeof SC);int hh=Hh[lv(l)];memcpy(sv[0],SC,sizeof SC);memcpy(sv[1],DRAW,sizeof SC);memcpy(sv[2],LINE,sizeof SC);memcpy(sv[3],UPB,sizeof SC);memcpy(sv[4],Hh,sizeof SC);
    sublevel((int)(hh*.5f+.5f));It a=operand(0);memcpy(SC,sv[0],sizeof SC);memcpy(DRAW,sv[1],sizeof SC);memcpy(LINE,sv[2],sizeof SC);memcpy(UPB,sv[3],sizeof SC);memcpy(Hh,sv[4],sizeof SC);memcpy(DRAWY,sv[5],sizeof SC);
    if(T(pos,"of"))pos++;else return root(a,0,l);It b=operand(l);return root(b,&a,l);}
  if(T(i,"root")){int li=air?l+1:l;It a=operand(li);if(T(pos,"of")){pos++;
      float f=DRAW[lv(l+1)],lo=allxh(&a),g=(air?lo?A_근호첨자문자:A_근호첨자크기:A_색인크기)*SC[lv(l)];ixh=(lo?.443f:.668f)*g*EM;                          // 색인은 반 크기
      for(int q=a.p0;q<a.p1;q++){P[q].x*=g/SC[lv(li)];P[q].y*=g/SC[lv(li)];P[q].sx*=g/SC[lv(li)];P[q].sy*=g/SC[lv(li)];P[q].w*=P[q].g?1:g;P[q].h*=g;}
      a.w*=g/SC[lv(li)];(void)f;It b=operand(l);return root(b,&a,l);}
    return root(a,0,l);}
  if(T(i,"binom")){It a=operand(l),b=operand(l);It f=frac(a,b,l,2);f.p0=p0;if(!air)center(&f,l);return fence('(',f,')',l);}
  if(Tci(i,"left")){if(hw&&(T(pos,"}")||T(pos,")")||T(pos,"]"))&&T(pos,"}")){pos=nt;return mk(K_GROUP,0,l);}split2();int o=dcode(pos,0);pos++;It in=row(l,'R');while(hw&&T(pos,"#")){pos++;It b2=row(l,'R');float H=tall(&in)+tall(&b2),t=mid(l)+H/2;mv(&in,0,t-in.up);mv(&b2,0,t-tall(&in)-b2.up);in.w=fmx(in.w,b2.w);in.up=t;in.dn=H-t;in.p1=np;}int c='.';if(Tci(pos,"right")){pos++;split2();c=dcode(pos,1);pos++;}in.p0=p0;return fence(o,in,c,l);}
  if(hw&&T(i,"breve"))return operand(l);
  {static const char*const A[]={"bar","vec","dyad","under","hat","tilde","dot","ddot","acute","grave","check","arch","overline","underline","widehat","widetilde","breve",0};static const int K[]={0,1,2,3,4,5,6,7,8,9,10,11,0,3,4,5,10};
   for(int a=0;A[a];a++)if(T(i,A[a])){It in=operand(l);It r=accent(K[a],in,l);if(a>=14&&a<=15){}return r;}}
  if(hw&&T(i,"longdiv")){It a=arg(l),q=arg(l);float h=Hh[lv(l)],L=LINE[lv(l)],z=DRAW[lv(l)],cx=a.w+gw(0xe10f,(int)h),bot=0,W=0,dg=gw(0xe034,(int)h);
    It R[MR];int n=0,br=T(pos,"{"),num=1;if(br)pos++;for(int k=pos;k<nt&&!T(k,"#")&&!T(k,"}");k++)if(TQ[k]||S[TK[k]]<'0'||S[TK[k]]>'9')num=0;
    if(br){for(;n<MR;){R[n++]=row(l,'&');if(T(pos,"#")||T(pos,"&")){pos++;continue;}break;}if(T(pos,"}"))pos++;}else R[n++]=arg(l);
    float y=.85f*h;for(int k=0;k<n;k++){float x=cx+(num?k/2*dg:0);y-=R[k].up;mv(&R[k],x,y);y-=R[k].dn;if(k&&k%2)rule(x,y+L-.85f*h-.05f*h+(.15f-ASC+.60400390625f)*h-.1267f*h-.87f*(L-h),R[k].w,A_줄굵기*h);y-=.15f*h;if(!k)W=R[k].w;}
    float w=fmx(W,q.w);put(0xe10f,a.w+.0375f*h,.09f*h,z,1.1f*h/EM);put(0xe110,cx-.075f*h,.09f*h,xw(w+.107f*h,h)/EM,1.1f*h/EM);mv(&q,cx+w-q.w,1.05f*h+q.dn);
    It r=mk(K_STRUCT,cx+w+.2f*h,l);float H=2*L+.2f*h,d=mid(l)+H/2-(1.05f*h+L);(void)bot;r.p0=a.p0;r.p1=np;r.up=1.05f*h+tall(&q);r.dn=-(y+.15f*h);mv(&r,0,d);r.up+=d;r.dn-=d;return r;}
  if(T(i,"longdiv")){It a=arg(l),q=arg(l),b=arg(l);float u=EM*SC[lv(l)],z=DRAW[lv(l)],x=a.w+.034f*u,top=b.up+.084f*u,H=(top+b.dn+.018f*u)/(.991f*EM);
    put(0xe10f,x,top-.782f*H*EM,z,H);mv(&b,a.w+.34f*u,0);float e=a.w+.34f*u+b.w;rule(x+.23f*u,top-A_줄굵기*u/2,e+.05f*u-x-.23f*u,A_줄굵기*u);mv(&q,e-q.w,b.up+.198f*u+q.dn);
    It r=mk(K_STRUCT,fmx(e+.05f*u,e),l);r.up=b.up+.198f*u+tall(&q);r.dn=fmx(a.dn,b.dn);return r;}
  if(T(i,"ladder")||T(i,"sladder")||T(i,"slad")){if(!T(pos,"{"))return mk(K_GROUP,0,l);pos++;int LP0=np;static It C[MR][MC];int nc[MR],nr=0,mc=0;float u=EM*SC[lv(l)],h=LINE[lv(l)],w0=0,cw[MC]={0};
    while(nr<MR){nc[nr]=0;for(;;){It a=row(l,'&');if(nc[nr]<MC)C[nr][nc[nr]++]=a;if(T(pos,"&")){pos++;continue;}break;}nr++;if(T(pos,"#")){pos++;continue;}break;}if(T(pos,"}"))pos++;
    if(hw){float h2=Hh[lv(l)],z=DRAW[lv(l)];int k=nr-1;np=nc[k]>1&&k?C[k][nc[k]-1].p0:np;if(k&&nc[k]>1){for(int j=nc[k]-1;j>0;j--)C[k][j]=C[k][j-1];C[k][0].w=0;C[k][0].p0=C[k][0].p1=0;}
      for(int q=0;q<nr;q++){w0=fmx(w0,C[q][0].w);for(int j=1;j<nc[q];j++){cw[j]=fmx(cw[j],C[q][j].w);if(j>=mc)mc=j+1;}}
      float W=0,D=LINE[lv(l)]-h2,x0=w0+(.447f+HT(0.0039723f))*h2+(.13f+HT(-0.0600000f))*D,cg=(.2015f+HT(0.0008991f))*h2+(.37f+HT(-0.0600000f))*D,rp=LINE[lv(l)]+(.15f+HT(0.0030726f))*h2-2;for(int j=1;j<mc;j++)W+=cw[j]+(j>1?cg:0);
      for(int q=0;q<nr;q++){float y=-q*rp,x=x0;mv(&C[q][0],w0-C[q][0].w,y);for(int j=1;j<nc[q];j++){mv(&C[q][j],x+(cw[j]-C[q][j].w)/2,y);x+=cw[j]+cg;}
        if(q<nr-1){put(0xe101,w0,y-.0106f*h2-.85f*D,z,1.1f*SC[lv(l)]);rule(w0+.2269f*h2-.27f*D,y-.2113f*h2-.93f*D,x0-w0+W-.2239f*h2+.27f*D,.05f*h2);}}
      It r=mk(K_STRUCT,x0+W+.2f*h2,l);r.p0=LP0;r.dn+=(nr-1)*rp;center(&r,l);mv(&r,(.2467f+HT(0.0039794f))*h2-.42f*D,(.0765f+HT(-0.0005696f))*h2-.15f*D);r.w+=(.2467f+HT(0.0034748f))*h2;r.up+=.0765f*h2;r.dn+=.085f*h2;return r;}
    {int k=nr-1;if(nc[k]>1&&C[k][nc[k]-1].w==0){for(int j=nc[k]-1;j>0;j--)C[k][j]=C[k][j-1];C[k][0]=mk(K_GROUP,0,l);C[k][0].p0=C[k][0].p1;}}
    for(int k=0;k<nr;k++){w0=fmx(w0,C[k][0].w);for(int j=1;j<nc[k];j++){cw[j]=fmx(cw[j],C[k][j].w);if(j>=mc)mc=j+1;}}
    float W=0;for(int j=1;j<mc;j++)W+=cw[j]+(j>1?.4f*u:0);float x0=w0+.448f*u;
    for(int k=0;k<nr;k++){float y=-k*1.17f*u,x=x0;mv(&C[k][0],w0-C[k][0].w,y);for(int j=1;j<nc[k];j++){mv(&C[k][j],x+(cw[j]-C[k][j].w)/2,y);x+=cw[j]+.4f*u;}
      if(k<nr-1){rule(w0+.25f*u,y+.32f*u,.05f*u,1.09f*u);rule(w0+.225f*u,y-.225f*u,W+.26f*u,.05f*u);}}
    It r=mk(K_STRUCT,x0+W+.1f*u,l);float all=(nr-1)*1.17f*u;for(int q=0;q<1;q++){r.up=UPB[lv(l)];r.dn=h-r.up+all;}return r;}
  if(T(i,"DSIZE")||T(i,"DSIZEL")||T(i,"DSIZER")){int n=pos<nt?S[TK[pos]]-'0':1;pos++;static const float Z[]={1.2f,1.2f,1.8f,2.4f,3.f};float H=Z[n<1||n>4?1:n]*EM*SC[lv(l)];int c=dcode(pos++,0);It r=mk(T(i,"DSIZEL")?K_OPEN:T(i,"DSIZER")?K_CLOSE:K_SYM,0,l);r.up=mid(l)+H/2;r.dn=H/2-mid(l);r.w=delim(c,0,r.up,r.dn,l,0);return r;}
  if(T(i,"cancel")||T(i,"bcancel")||T(i,"xcancel")){It a=arg(l);float u=EM*SC[lv(l)],h=tall(&a)-.12f*u;if(!T(i,"bcancel"))seg(0,-a.dn+.06f*u,a.w,h,.045f*u);if(!T(i,"cancel"))seg(0,a.up-.06f*u,a.w,-h,.045f*u);return a;}
  if(T(i,"augment")){aug=pos<nt?S[TK[pos]]-'0':0;pos++;return item(l);}
  if(T(i,"hphantom")){It a=arg(l);np=a.p0;a.p1=np;a.up=UPB[lv(l)];a.dn=LINE[lv(l)]-a.up;return a;}
  if(T(i,"vphantom")){It a=arg(l);np=a.p0;a.p1=np;a.w=0;return a;}
  if(T(i,"lvec")){It in=operand(l);float u=EM*SC[lv(l)],z=DRAW[lv(l)],w=fmx(in.w,.36f*u),m=.046f*u,y=in.up-A_화살위*u;It r=mk(K_STRUCT,w+2*m,l);mv(&in,m+(w-in.w)/2,0);rule(m,y+.604f*u,w,A_줄굵기*u);put(0xe06c,m-.115f*u,y,z,z);r.up=in.up+.2f*LINE[lv(l)];r.dn=in.dn;r.room=r.up-in.up;return r;}
  if(T(i,"uarch")){It in=operand(l);float u=EM*SC[lv(l)],z=DRAW[lv(l)];It r=mk(K_STRUCT,in.w,l);put(0xe065,-.107f*(in.w-.49f*u),-in.dn+.55f*u,in.w/EM*2,-z);r.up=in.up;r.dn=in.dn+.15f*u;return r;}
  if(T(i,"mathring")){It in=operand(l);float u=EM*SC[lv(l)],z=DRAW[lv(l)]*.8f;It r=mk(K_STRUCT,in.w,l);put(0xe0c8,in.w/2-.18f*u,in.up-.36f*u-(in.low?.1f*u:0),z,z);r.up=in.up+.2f*u;r.dn=in.dn;r.room=.2f*u;return r;}
  if(T(i,"overbracket")||T(i,"underbracket")){int o=T(i,"overbracket");It in=arg(l);float u=EM*SC[lv(l)],h=.045f*u,y=o?in.up+.12f*u:-in.dn-.12f*u,s=o?-1:1;It r=mk(K_LIM,in.w,l);rule(0,y,in.w,h);rule(0,y+s*.06f*u,h,.15f*u);rule(in.w-h,y+s*.06f*u,h,.15f*u);r.up=in.up+(o?.2f*u:0);r.dn=in.dn+(o?0:.2f*u);return r;}
  if(T(i,"XARROW")){int g=0x2192;if(pos<nt)u8(S+TK[pos],&g);pos++;It a=arg(l+1),b=arg(l+1);float u=EM*SC[lv(l)],z=DRAW[lv(l)],w=fmx(fmx(a.w,b.w)+.5f*u,1.1f*u),y=.09f*u,yc=y+.2525f*u;It r=mk(K_REL,w,l);int L=g==0x2190||g==0x2194||g==0x21d0||g==0x21d4,R=g==0x2192||g==0x2194||g==0x21d2||g==0x21d4,D=g==0x21d0||g==0x21d2||g==0x21d4||g=='=';
    if(L||R||D){float x0=L?(D?.09f:.02f)*u:0,x1=w-(R?(D?.09f:.02f)*u:0);if(D){rule(x0,yc+.04f*u,x1-x0,.035f*u);rule(x0,yc-.04f*u,x1-x0,.035f*u);}else rule(x0,yc,x1-x0,A_줄굵기*u);
      if(R)put(D?0xe071:0xe05a,w-.404f*u,y,z,z);if(L)put(D?0xe06f:0xe058,-.096f*u,y,z,z);}
    else{const Uni*v=uni(g);float ad=v?v->a/1000.f:1;put(g,0,y,w/EM/ad,z);}
    mv(&a,(w-a.w)/2,yc+.17f*u+a.dn);mv(&b,(w-b.w)/2,yc-.17f*u-b.up);r.up=fmx(UPB[lv(l)],a.w>0?yc+.17f*u+tall(&a):0);r.dn=fmx(LINE[lv(l)]-UPB[lv(l)],b.w>0?tall(&b)+.17f*u-yc:0);return r;}
  if(T(i,"UNDEROVER")){It r=arg(l);r.kind=K_LIM;r.lean=0;if(r.p1==r.p0+1){int g=P[r.p0].g;const Uni*v=uni(g);if(g==0xe047||(v&&v->k==2))r.lean=2;}return r;}
  if(T(i,"color")){It c=arg(l);np=c.p0;c=arg(l);if(hw){c.kind=K_STRUCT;c.fk=0;}return c;}
  if(Tci(i,"bigg")){int o=pos++;if(hw&&o<nt){int c=dcode(o,0);if(c=='F'||c=='f'||c=='C'||c=='c'){It r=fallback(c=='F'?0x230a:c=='f'?0x230b:c=='C'?0x2308:0x2309,K_ORD,l);P[r.p0].y=-.85f*(LINE[lv(l)]-Hh[lv(l)]);return r;}}const Ent*e=o<nt?find(S+TK[o],TL[o]):0;if(hw&&o<nt&&(T(o,"langle")||T(o,"rangle")))e=find(T(o,"langle")?"<":">",1);if(!e)return mk(K_GROUP,0,l);It r=glyph(e,l);if(hw&&r.p1>r.p0){P[r.p0].sx=2*r.w/EM;P[r.p0].y=mid(l)-.30078f*tall(&r);if(topg(P[r.p0].g))snap(&P[r.p0],tall(&r));else P[r.p0].sy=tall(&r)/EM;}r.cap=0;r.kind=K_WORD;r.room=-1;return r;}
  if(hw&&T(i,"box")){It in=operand(l);float h=Hh[lv(l)],w=fmx(in.w>0?in.w:.5f*h,gw(0xe101,(int)h));It r=mk(K_STRUCT,w+.1f*h-.35f*(LINE[lv(l)]-h),l);mv(&in,.05f*h-.18f*(LINE[lv(l)]-h)+(w-in.w)/2,0);{float D=LINE[lv(l)]-h;r.up=in.up+.075f*h-.4f*D;r.dn=in.dn+.125f*h+.35f*D;}rule(0,r.up,r.w,12);rule(0,-r.dn,r.w,12);rule(0,(r.up-r.dn)/2,12,tall(&r));rule(r.w-12,(r.up-r.dn)/2,12,tall(&r));return r;}
  if(T(i,"box")){It in=operand(l);float u=EM*SC[lv(l)],h=A_줄굵기*u;It r=mk(K_STRUCT,in.w+.195f*u,l);mv(&in,.0975f*u,0);r.up=in.up+.1f*u;r.dn=in.dn+.1f*u;rule(0,r.up,r.w,h);rule(0,-r.dn,r.w,h);rule(0,(r.up-r.dn)/2,h,tall(&r));rule(r.w-h,(r.up-r.dn)/2,h,tall(&r));return r;}
  if(hw&&T(i,"not")){It in;if(pos>=nt)return mk(K_GROUP,0,l);if(T(pos,"{")){pos++;in=glyph(find("lbrace",6),l);}else{in=item(l);if(isup(pos)||isdn(pos))in=attach(in,l);}float q=in.p1==in.p0+1&&(P[in.p0].g==0xe047||P[in.p0].g==0xe0e5)?2.f:A_빗금폭;float H=tall(&in);put(0xe054,0,in.up-.80078f*H,xw(in.w*q,Hh[lv(l)])/EM,H/EM);in.kind=K_STRUCT;in.p1=np;return in;}
  if(T(i,"not")){It in=pos<nt&&T(pos,"{")?arg(l):item(l);if(isup(pos)||isdn(pos))in=attach(in,l);float H=tall(&in)/EM;put(0xe054,0,in.up-A_괄호위*H*EM,(in.w/EM+(in.cap?.155f:0))*2,H);in.kind=K_STRUCT;return in;}
  if(T(i,"phantom")){It in=operand(l);np=in.p0;in.p1=np;return in;}
  if(hw&&(T(i,"overbrace")||T(i,"underbrace"))){int o=T(i,"overbrace");It a=arg(o?l:l+1),b=arg(o?l+1:l);It*X=o?&a:&b,*N=o?&b:&a;if(!o&&X->p0==X->p1&&X->w==0)X->up=mid(l),X->dn=-mid(l);float h=Hh[lv(l)],z=DRAW[lv(l)],n3=3*gw(0xe106,(int)h);
    float w=fmx(fmx(X->w,N->w),n3),W=o?fmx(X->w,n3):n3,x0=o||N->w<=fmx(X->w,n3)?(w-W)/2:(w-X->w)/2,lh=LINE[lv(l)]-h,low=o&&X->low?.149f*h:0,y=o?X->up-.185f*h-low:-X->dn-.5505f*h,g1=n3/3,sx=xw(g1+.0615f*h,h)/EM,st1=g1-.029f*h,last=W>n3+1?W-g1+.080f*h:2*st1;int g=o?0xe106:0xe10a;float zy=h/EM;if(o)y=X->up-1.15f*h+.95f*LINE[lv(l)]-low;else y+=.6f*lh;
    {float hp=h;if(l&&i>1&&T(i-1,"{")&&(isup(i-2)||isdn(i-2)))hp=Hh[lv(l-1)];else if(!l&&!i&&!o)hp=Hh[lv(1)];if(hp!=h){zy=hp/EM;y-=.85f*(hp-h);}}
    if(W>n3+1){float e=1.04f*(last/2-st1)+.088f*h;put(g+2,x0+st1,y,e/EM,zy);put(g+2,x0+last/2+st1,y,e/EM,zy);}
    put(g,x0,y,sx,zy);put(g+1,x0+last/2,y,sx,zy);put(g+3,x0+last,y,sx,zy);mv(X,(w-X->w)/2,0);
    It r=mk(K_STRUCT,w,l);r.up=X->up;r.dn=X->dn;mv(N,(w-N->w)/2,o?X->up+.35f*(h+lh)-low+N->dn:-X->dn-.35f*(h+lh)-N->up+(N->low?.048f*h:0));if(o)r.up+=.355f*h-low+tall(N);else r.dn+=.355f*h+tall(N);r.p1=np;return r;}
  if(T(i,"overbrace")||T(i,"underbrace")){int o=T(i,"overbrace");It a=arg(o?l:l+1),b;int two=T(pos,"{");float u=EM*SC[lv(l)],z=DRAW[lv(l)];
    if(two)b=arg(o?l+1:l);else{b=mk(K_GROUP,0,l+1);if(!o){It c=a;a=b;b=c;a.p0=a.p1=b.p0;}}
    It*X=o?&a:&b,*N=o?&b:&a;int hasN=N->w>0;float w=X->w+.95f*u,sy=hasN&&!o?z*.676f:z,y=o?X->up-.206f*u:-X->dn-(hasN?.30f:.554f)*u;
    int g=o?0xe106:0xe10a;mv(X,.475f*u,0);float e=1.02f*u,yc=y+.2925f*sy*EM;
    if(w>3*e){rule(e-.03f*u,yc,w/2-e*1.5f+.06f*u,.059f*sy*EM);rule(w/2+e/2-.03f*u,yc,w/2-e*1.5f+.06f*u,.059f*sy*EM);}
    put(g,0,y,z*1.017f,sy);put(g+1,w/2-e/2,y,z*1.017f,sy);put(g+3,w-e,y,z*1.017f,sy);
    It r=mk(K_STRUCT,w,l);r.up=X->up;r.dn=X->dn;
    if(hasN){mv(N,(w-N->w)/2,o?X->up+.354f*u+N->dn:-X->dn-.32f*u-N->up);if(o)r.up+=.354f*u+tall(N);else r.dn+=.32f*u+tall(N);}else if(o)r.up+=.3f*u;else r.dn+=.45f*u;
    return r;}
  if(hw&&(T(i,"rel")||T(i,"buildrel"))){int two=T(i,"rel"),k=pos<nt?pos++:pos-1;float h=Hh[lv(l)],z=DRAW[lv(l)],ax=mid(l);It a=arg(l),b=mk(K_GROUP,0,l);if(two)b=arg(l);
    int L=T(k,"larrow")||T(k,"<-")||T(k,"LARROW"),B=T(k,"lrarrow")||T(k,"<->")||T(k,"LRARROW"),D=T(k,"RARROW")||T(k,"LARROW")||T(k,"LRARROW"),Rr=T(k,"rarrow")||T(k,"->")||T(k,"RARROW"),X=T(k,"EXARROW");
    float ln=fmx(a.w>0?a.w:.5f*h,b.w>0||!two?b.w:.5f*h)+(.3134f+HT(0.0188949f))*h+(.89f+HT(-0.0600000f))*(LINE[lv(l)]-h),w=ln+(.19f+HT(-0.0219079f))*h,Dl=LINE[lv(l)]-h,y=(.0983f+HT(0.0007841f))*h,hf=(.1762f+HT(-0.0013641f))*h+(.2f+HT(-0.0221134f))*Dl,hx=ln-(.205f+HT(0.0214730f))*h+(.8f+HT(-0.0600000f))*Dl;It r=mk(K_STRUCT,w,l);
    if(L||B||Rr||X){int m=D?0xe070:0xe059,hl=D?0xe06f:0xe058,hr=D?0xe071:0xe05a;
      if(X){hf=.36f*h;put(m,.2f*h,y-.152f*h,xw(2*ln,h)/EM,z);put(m,0,y+.152f*h,xw(2*ln,h)/EM,z);put(hl,-.096f*h,y-.152f*h,z,z);put(hr,hx,y+.152f*h,z,z);}
      else{put(m,L||B?.2f*h:0,y,xw(2*(B?hx:ln),h)/EM,z);if(L||B)put(hl,-.096f*h+.35f*Dl,y,z,z);if(!L)put(hr,hx,y,z,z);}}
    else{hf=LINE[lv(l)]/2;int g;const Hs*q=hsym(S+TK[k],TL[k]);if(q)g=q->g;else u8(S+TK[k],&g);if(T(k,"="))g=0x3d;float gwd=adv(g)?gw(g,(int)h):w;put(g,(w-gwd)/2,0,z,z);}
    mv(&a,(w-a.w)/2,ax+hf+a.dn);if(two)mv(&b,(w-b.w)/2,ax-hf-b.up);r.up=ax+hf+tall(&a);r.dn=fmx(hf-ax+(two?tall(&b):0),0);r.p1=np;return r;}
  if(T(i,"rel")||T(i,"buildrel")){int two=T(i,"rel"),left=T(pos,"larrow"),both=T(pos,"lrarrow");pos++;float u=EM*SC[lv(l)],z=DRAW[lv(l)];It a=arg(l),b=mk(K_GROUP,0,l);if(two)b=arg(l);
    float ln=fmx(a.w,b.w)+.305f*u,h=.2f*u,x0=left||both?h:0,w=x0+ln+(left?0:h),y=.09f*u;It r=mk(K_STRUCT,w,l);
    mv(&a,(w-a.w)/2,y+.6f*u);if(two)mv(&b,(w-b.w)/2,y-.78f*u);rule(x0,y+.2825f*u,ln,A_줄굵기*u);
    if(!left)put(0xe05a,x0+ln-.185f*u,y,z,z);if(left||both)put(0xe058,x0-.29f*u,y,z,z);
    r.up=y+.6f*u+a.up;if(two)r.dn=.78f*u-y+b.dn;return r;}
  eqtop=i==0;
  {static const char*const M[]={"matrix","pmatrix","bmatrix","dmatrix","vmatrix","Bmatrix","cases","pile","lpile","rpile","eqalign","lmatrix","rmatrix",0};
   for(int m=0;M[m];m++)if(T(i,M[m])){if(!T(pos,"{"))return mk(K_GROUP,0,l);pos++;
     if(hw&&!tx&&m==10)return eqtab(l);
     if(hw&&m==5)m=2;
     if(hw&&m<4&&(T(pos,"col")||T(pos,"lcol")||T(pos,"rcol"))){It R0=mk(K_STRUCT,0,l);float x=0;R0.up=mid(l);R0.dn=-mid(l);while(T(pos,"col")||T(pos,"lcol")||T(pos,"rcol")){int A=T(pos,"lcol")?0:T(pos,"rcol")?2:1;pos++;if(T(pos,"{"))pos++;It t=table(l,A,0);mv(&t,x,0);x+=t.w;R0.up=fmx(R0.up,t.up);R0.dn=fmx(R0.dn,t.dn);}if(T(pos,"}"))pos++;R0.w=x;R0.p0=p0;R0.p1=np;static const char O2[]=".([|",C2[]=".)]|";return O2[m]=='.'?R0:fence(O2[m],R0,C2[m],l);}
     int al3=m==6?0:m==7?5:m==8?4:m==9?6:m==10?3:m==11?0:m==12?2:1;It t=table(l,al3,air&&(m<6||m>10)?.45f:air&&m==10?.26f:A_경우열);t.p0=p0;
     static const char O[]=".([||{{......",Cc[]=".)]||}.......";if(O[m]=='.')return t;
     return fence(O[m],t,Cc[m],l);}}
  if(hw&&(T(i,"langle")||T(i,"rangle")))return glyph(find(T(i,"langle")?"<":">",1),l);
  if(hw&&(T(i,"lfloor")||T(i,"rfloor")||T(i,"lceil")||T(i,"rceil")))return fallback(T(i,"lfloor")?0x230a:T(i,"rfloor")?0x230b:T(i,"lceil")?0x2308:0x2309,K_ORD,l);
  if(T(i,"lfloor")||T(i,"rfloor")||T(i,"lceil")||T(i,"rceil")||T(i,"langle")||T(i,"rangle")||T(i,"||")||T(i,"VERT")){It r=mk(K_STRUCT,0,l);in_bare=hw;r.w=delim(dcode(i,0),0,r.up,r.dn,l,0);in_bare=0;if(hw&&(T(i,"VERT")||T(i,"||")))r.up+=pad1(l),r.dn+=pad1(l);r.p1=np;return r;}
  if((isfun(S+TK[i],TL[i])||hw&&inl(FUNH,S+TK[i],TL[i])&&!inl(FUNH+10,S+TK[i],TL[i]))&&TL[i]>1){It r=text(i,l);r.kind=K_FUNC;return r;}
  if(hw&&!TQ[i]){const Hs*q=hsym(S+TK[i],TL[i]);if(q){float u=EM*SC[lv(l)];int kd=q->c==1?K_BIN:q->c==2?K_REL:K_SYM;const Ent*e=find(S+TK[i],TL[i]);
      if(!q->c&&e&&(e->kind==K_ORD||e->kind==K_PRIME))kd=e->kind;
      if(q->y==2){It r=fallback(q->g,kd,l);r.w=q->g==0x3f1?(int)(.287f*ppem((int)Hh[lv(l)])+.5f)*75.f:q->g==0x2026?(int)(.513f*ppem((int)Hh[lv(l)])+.5f)*75.f:fwp(q->w,l);if((!i||T(i-1,"{"))&&TL[i]>5&&low2(S[TK[i]])=='s'&&low2(S[TK[i]+1])=='m')r.cap=1;return r;}
      It r=mk(kd,gw(q->g,Hh[lv(l)]),l);Prim*p=put(q->g,0,q->y*(.85f-ASC)*u,DRAW[lv(l)],DRAW[lv(l)]);if(bold){p->w=1;p->sx-=bdr(l);r.w+=75;}r.p1=np;
      int c=S[TK[i]];r.cap=e&&kd==K_ORD&&c>='A'&&c<='Z'||q->g==0xe0c4||q->g==0x221e;if(q->g==0x2207)r.cap=2;r.low=lowg(q->g);if((!i||T(i-1,"{"))&&TL[i]>5&&low2(c)=='s'&&low2(S[TK[i]+1])=='m')r.cap=1;return r;}}
  if(hw&&!TQ[i]&&(S[TK[i]]&0x80)){int u;u8(S+TK[i],&u);if(u>=0x1100&&(u<0x2000||u>=0x3000)){It r=fallback(u,K_WORD,l);r.w=fwp(7,l);return r;}}
  const Ent*e=0;
  if(upright&&TL[i]==1&&al(S[TK[i]])){char b[5]={'r','m',' ',S[TK[i]],0};e=find(b,4);}
  if(!e)e=find(S+TK[i],TL[i]);
  if(e){if(e->kind==K_BIG||e->kind==K_INT)return bigsign(e,l,0);return glyph(e,l);}
  int u;u8(S+TK[i],&u);const Uni*v=uni(u);
  if(v){float k=SC[lv(l)],z=DRAW[lv(l)],a=v->a*1.1f*k;int c=v->k;
    if(c==6||c==7){float q=c==7?1.5f:1.35f;It r=mk(c==7?K_INT:K_BIG,a*q,l);float h=(c==7?2050:1462.5f)*k;r.up=mid(l)+h/2;r.dn=h-r.up;put(u,0,mid(l)-.25f*q*EM*k,q*k,q*k);r.p1=np;return r;}
    It r=mk(c==1?K_BIN:c==2?K_REL:c==4?K_OPEN:c==5?K_CLOSE:c==3?K_SYM:K_ORD,a,l);Prim*p=put(u,0,0,z,z);if(bold)p->w=1;r.p1=np;return r;}
  It r=mk(K_ORD,u>=0x2e80?1050*SC[lv(l)]:525*SC[lv(l)],l);put(u,0,0,DRAW[lv(l)],DRAW[lv(l)]);r.p1=np;return r;}
static int EQM[MR+1];static int EQT(int k){return k<=MR?EQM[k]:-1;}
static int eqline,eqc=-1;static char*eqam;
static It item(int l){int p0=np;int am=0;if(hw&&eqc>=0&&!depth&&pos<nt){if(EQM[0]<0&&TK[pos]>=eqc)EQM[0]=np;if(EQM[0]>=0&&eqam[pos]&&eqline<MR&&EQM[eqline+1]<0){EQM[eqline+1]=np;am=1;}}if(++depth>200){pos=nt;depth--;return mk(K_GROUP,0,l);}It r=item0(l);depth--;r.p0=p0;r.p1=np;snug(&r);if(am)r.exw|=1<<20;return r;}
static int stopat(int st){st&=255;if(st=='&'&&eqsk&&T(pos,"&")){pos++;if(eqat<0){eqat=np;int k=ns?ST[ns-1].kind:K_STRUCT;eqst=!ns||ST[ns-1].scr||k==K_FRAC||k==K_LR||k==K_STRUCT||k==K_BIG||k==K_INT||k==K_LIM;}return stopat(st);}return pos>=nt||(st=='}'&&T(pos,"}"))||(st=='R'&&Tci(pos,"right"))||(st=='&'&&(T(pos,"&")||T(pos,"#")||T(pos,"}")));}
static It row(int l,int st){
  int s0=ns,p0=np;
  while(!stopat(st)){
    if(hw&&!tx&&((st&255)=='}'&&T(pos,"#")||T(pos,"from")||T(pos,"to")||ns==s0&&s0==0&&(T(pos,"^")||T(pos,"_")))){pos=nt;break;}
    if(hw&&st=='R'&&T(pos,"#"))break;
    if(st!='&'&&(T(pos,"&"))){pos++;if(hw)continue;push(mk(K_SPACE,.2f*EM*SC[lv(l)],l));continue;}
    if(T(pos,"}")){pos++;continue;}
    if(isup(pos)||isdn(pos)){int k=ns>s0?SR[ns-1]:0;It b=ns>s0?ST[--ns]:mk(K_GROUP,0,l);push(attach(b,l));SR[ns-1]=k;continue;}
    if(Tci(pos,"lsup")||Tci(pos,"lsub")){It b;if(ns>s0)b=ST[--ns];else b=mk(K_GROUP,0,l);It U,D,e=mk(K_GROUP,0,l);int hu=0,hd=0;
      while(Tci(pos,"lsup")||Tci(pos,"lsub")){int up=Tci(pos,"lsup");pos++;if(up){U=arg(l+1);hu=1;}else{D=arg(l+1);hd=1;}}
      float ur=hu?U.w:0,dr=hd?D.w:0,m=fmx(ur,dr);int rs=0;if(hw){It q=!tx&&b.mi?MG[b.mi-1].b:b;e.up=q.up;e.dn=q.dn;e.room=q.room;e.w=1e-3f;if(!tx&&(isup(pos)||isdn(pos))){b=attach(b,l);rs=1;}}It g=scripts(e,hu?&U:0,hd?&D:0,l);if(!hw){if(hu)mv(&U,m-ur,0);if(hd)mv(&D,m-dr,0);}mv(&b,g.w,0);if(air&&g.p1>g.p0&&b.p1>b.p0){float q=apart(g.p0,g.p1,b.p0,b.p1),x=A_첨자틈*EM*SC[lv(l)]-q;if(q<FAR/2&&g.w+x>0){mv(&b,x,0);g.w+=x;}}if(rs){if(hu)mv(&U,-g.w,0);if(hd)mv(&D,-g.w,0);}
      b.w+=g.w;b.up=fmx(b.up,g.up);b.dn=fmx(b.dn,g.dn);b.p1=np;push(b);continue;}
    int ov=T(pos,"over")||T(pos,"smallover"),at=T(pos,"atop"),ch=T(pos,"choose");
    if(ov||at||ch){pos++;It a;if(ns>s0){a=ST[--ns];
        if(hw&&SR[ns]>0){int k=ns;while(k>s0&&SR[k-1]==SR[ns])k--;if(k<ns){ns++;a=joined(k,ST[k].p0,l,K_GROUP);}}}
      else a=mk(K_GROUP,0,l);int q=a.p0;It b=operand(l);It f=frac(a,b,l,ov?1:ch?2:0);f.p0=q;f.p1=np;if(ch){if(!air)center(&f,l);f=fence('(',f,')',l);f.p0=q;f.p1=np;}push(f);continue;}
    if(T(pos,"{")){                                    // 묶음은 첨자·분수가 붙을 때만 덩이가 된다
      int p1=np,s1=ns;pos++;int q0=pos;(void)q0;
      It g=row(l,'}'+256);if(T(pos,"}"))pos++;
      (void)g;
      if(hw&&ns==s1&&s1>s0&&(isup(pos)||isdn(pos))){It b=ST[--ns];if(b.kind==K_BIG||b.kind==K_INT||b.kind==K_LIM)b.kind=K_GROUP;push(attach(b,l));continue;}
      if(hw&&(ns-s1>1||ns-s1==1&&!tx&&s1>s0&&(ST[s1-1].kind==K_INT||ST[s1-1].kind==K_LIM))&&(T(pos,"^")||T(pos,"_"))){while(ns-s1>1&&ST[ns-1].kind==K_SWITCH){ns--;ST[ns-1].cap=0;}if(!tx&&s1>s0&&(ST[s1-1].kind==K_INT||ST[s1-1].kind==K_LIM)){int w=s1-1;It j=joined(w,ST[w].p0,l,K_GROUP);j.fk=0;push(j);continue;}It q=joined(ns-1,ST[ns-1].p0,l,K_GROUP);push(q);continue;}
      if(T(pos,"^")||T(pos,"_")||T(pos,"over")||T(pos,"atop")||T(pos,"choose")||T(pos,"smallover")||hw&&(Tci(pos,"bigg")||Tci(pos,"lsub")||Tci(pos,"lsup"))||s1==MAXI){It j=joined(s1,p1,l,K_GROUP);push(j);}
      else if(s1>s0&&ns>s1&&(ST[s1-1].kind==K_INT||ST[s1-1].kind==K_BIG||ST[s1-1].kind==K_LIM))ST[ns-1].islim=1;
      continue;}
    if(hw&&Tci(pos,"bold")&&T(pos+1,"{")){pos+=2;bold=1;int s1=ns;row(l,'}'+256);if(T(pos,"}"))pos++;bold=0;if(ns>s1&&T(pos,"over")){It j=joined(s1,ST[s1].p0,l,K_GROUP);push(j);}continue;}
    {int k=TR[pos];int cm=hw&&pos>0&&!TQ[pos-1]&&(symcmd(pos-1)||TL[pos-1]>1&&!al(S[TK[pos-1]])&&S[TK[pos-1]]>0);It q=item(l);q.pc=cm?1:2;if(air&&q.kind==K_SWITCH)continue;push(q);SR[ns-1]=k;}
    if(ST[ns-1].kind==K_WORD&&ST[ns-1].room==-1){It*q=&ST[ns-1];q->room=0;if(ns-1>s0&&tall(&ST[ns-2])>LINE[lv(l)]*1.01f){Prim*p=&P[q->p0];float H=tall(&ST[ns-2])/EM;q->up=ST[ns-2].up;q->dn=ST[ns-2].dn;p->sy=H;p->y=hw?mid(l)-.30078f*H*EM:q->up-A_괄호위*H*EM;if(hw&&topg(p->g))snap(p,H*EM);}}
    ST[ns-1]=attach(ST[ns-1],l);
  }
  if(st&256)return mk(K_GROUP,0,l);
  It r=joined(s0,p0,l,K_GROUP);return r;}

#include "라텍.h"
// ---- 출력 ----
static char O[900000];static int on;
static void oc(char c){if(on<(int)sizeof O-2)O[on++]=c;}
static void of(float v){int n=(int)(v*10000+(v<0?-.5f:.5f));if(n<0){oc('-');n=-n;}char b[12];int k=0;do{b[k++]='0'+n%10;n/=10;}while(n||k<5);while(k){oc(b[--k]);if(k==4)oc('.');}}
static void oi(int n){char b[12];int k=0;do{b[k++]='0'+n%10;n/=10;}while(n);while(k)oc(b[--k]);}
// 결과: 첫 줄 "폭 위 아래", 이어서 "g 코드 x y 가로배율 세로배율 기울기" 또는 "r x y(가운데) 폭 굵기". 단위 em.
static int go(int len);
int layout(int len){air=0;setsize(1100);return go(len);}
static int EQC=-1,EQP=-1;static It*eqfix(It*,int);
static int spread(int n){EQC=EQP=-1;                          // 묶음 밖의 eqalign { } 를 벗긴다
  int d=0;for(int i=0;i<n;i++){char c=S[i];if(c=='{')d++;else if(c=='}')d--;else if(!d&&(c=='e'||c=='E')&&i+7<=n){static const char W[]="eqalign";int k=0;while(k<7&&low2(S[i+k])==W[k])k++;if(k<7||i&&al(S[i-1]))continue;for(k=0;k<i&&S[k]==' ';k++);if(k==i)continue;
      int j=i+7;while(j<n&&S[j]==' ')j++;if(j>=n||S[j]!='{')continue;int e=j+1,q=1;if(EQC<0)EQC=e;for(;e<n&&q;e++)q+=S[e]=='{'?1:S[e]=='}'?-1:0;if(q)continue;for(k=i;k<=j;k++)S[k]=' ';S[e-1]=' ';i=e-1;}}return n;}
int layout_pt(int len,int h){air=0;hw=1;len=spread(len);setsize(h);int r=go(len);hw=0;return r;}
int layout_air(int len){air=1;setsize(1100);return go(len);}
int layout_tex(int len){len=latex(len);air=1;setsize(1100);return go(len);}
static int names(int len){on=0;        // 한/글 수식 편집기에 붙일 수 있게 기호를 명령어로 쓴다
  static const char*const H[][2]={{"+-","PLUSMINUS"},{"-+","MINUSPLUS"},{"forall","FORALL"},{"||","VERT"},{"imag","IMAG"},{"angstrom","ANGSTROM"},{"models","MODELS"},{"'","prime"},{0,0}};
  for(int i=0;i<len;){int u,n=u8(S+i,&u);if(u<0x80||u>=0x2e80){for(int k=0;k<n;k++)oc(S[i+k]);i+=n;continue;}
    const char*nm=0;for(int j=0;ALIAS[j][0];j++)if(sl(ALIAS[j][0])==n&&eqn(S+i,ALIAS[j][0],n)){nm=ALIAS[j][1];break;}
    if(nm&&nm[0]=='b'&&nm[1]=='b')nm=0;
    if(nm)for(int j=0;H[j][0];j++)if(seq(H[j][0],nm)){nm=H[j][1];break;}
    if(!nm)for(int j=0;HWN[j].n;j++)if(HWN[j].u==u){nm=HWN[j].n;break;}
    if(nm){oc(' ');for(;*nm;nm++)oc(*nm);oc(' ');}else for(int k=0;k<n;k++)oc(S[i+k]);i+=n;}
  O[on]=0;return on;}
static int zfix(int);
int script_tex(int len){len=names(latex(len));if(len>=(int)sizeof S)return len;for(int i=0;i<len;i++)S[i]=O[i];S[len]=0;return zfix(len);}
static char AM[MAXT];static float AX[MR];static int AI;   // & 바로 뒤 항목, 줄마다 그 항목의 x
static It*eqfix(It*L,int n){                    // 줄마다 첫 글자와 & 뒤 첫 기호의 x를 찾아 세로로 맞춘다
  float X0=0,rel[MR],M=0;for(int i=0;i<n;i++){int a=i?L[i].p0:EQT(0);if(a<0)a=L[i].p0;float x0=a<L[i].p1?P[a].x:0,x1=-1;int e=EQT(i+1);if(e>=0&&e<L[i].p1)x1=P[e].x;if(!i)X0=x0;rel[i]=x1<0?-1:x1-x0;M=fmx(M,rel[i]);}
  for(int i=0;i<n;i++){float s=rel[i]<0?0:M-rel[i];if(!i){for(int k=EQT(0)<0?L[0].p0:EQT(0);k<L[0].p1;k++)P[k].x+=s;L[0].w+=s;}else{mv(&L[i],X0+s,0);L[i].w+=X0+s;}}return L;}
static int go(int len){
  nmg=0;np=ns=pos=depth=upright=bold=unknown=aug=0;lex(len);
  static int rs[200],k;k=0;int p0=0;It r;
  // 맨 바깥 #은 줄바꿈
  {static It L[MR];int n=0;eqtop=0;for(int i=0;i<=nt&&i<MAXT;i++)AM[i]=0;      // 앞 식에서 남은 값이 다음 식에 섞이지 않게
   if(hw){int k=0,d=0;for(int i=0;i<nt;i++){if(T(i,"{"))d++;if(T(i,"}"))d--;if(!d&&T(i,"&")){if(k<MAXT)AM[k]=1;continue;}if(k<i)AM[k]=k>0&&AM[k]&&i&&T(i-1,"&")?1:AM[k];TK[k]=TK[i];TL[k]=TL[i];TQ[k]=TQ[i];TR[k]=TR[i];TG[k]=TG[i];k++;}nt=k;}eqc=hw?EQC:-1;eqam=AM;for(int q=0;q<=MR;q++)EQM[q]=-1;for(;n<MR;){eqline=n;L[n++]=row(0,'&');if(T(pos,"#")||T(pos,"&")||T(pos,"}")){int nl=T(pos,"#");pos++;if(nl)continue;n--;push(L[n]);push(mk(K_SPACE,hw?0:220,0));It q=row(0,'&');push(q);It j=joined(ns-3,L[n].p0,0,K_GROUP);L[n++]=j;if(T(pos,"#")){pos++;continue;}if(pos<nt)continue;}break;}
   if(n==1)r=L[0];else{float W=0,H=0,lg=.1f*EM-(hw?2:0);if(hw&&EQC>=0)eqfix(L,n);for(int i=0;i<n;i++){W=fmx(W,L[i].w);H+=tall(&L[i])+(i?lg:0);}float y=mid(0)+H/2;r=mk(K_GROUP,W,0);r.up=y;r.dn=H-y;for(int i=0;i<n;i++){y-=L[i].up;mv(&L[i],0,y);y-=L[i].dn+lg;}}}
  (void)rs;(void)p0;on=0;of(r.w/EM);oc(' ');of(r.up/EM);oc(' ');of(r.dn/EM);if(unknown){oc(' ');oc('?');}oc('\n');
  for(int i=0;i<np;i++){Prim*p=&P[i];if(p->g<0){oc('l');oc(' ');of(p->x/EM);oc(' ');of(p->y/EM);oc(' ');of((p->x+p->w)/EM);oc(' ');of((p->y+p->h)/EM);oc(' ');of(p->sx/EM);}else if(p->g){if(p->o){oc('o');oc(' ');oi(p->o);oc(' ');oi(p->ol);oc(' ');}oc('g');oc(' ');oi(p->g);oc(' ');of(p->x/EM);oc(' ');of(p->y/EM);oc(' ');of(p->sx);oc(' ');of(p->sy);oc(' ');of(p->sk);if(p->w){oc(' ');oc('b');}}
    else{oc('r');oc(' ');of(p->x/EM);oc(' ');of(p->y/EM);oc(' ');of(p->w/EM);oc(' ');of(p->h/EM);}oc('\n');}
  O[on]=0;return on;}
// LaTeX: 한/글 스크립트로 옮긴 뒤 그 스크립트를 한/글 방식으로 짠다. 같은 스크립트를 한/글 수식 편집기에 붙이면 같은 모양이 나온다
int layout_any_pt(int len,int h){len=names(len);for(int i=0;i<len;i++)S[i]=O[i];S[len]=0;air=0;hw=tx=1;setsize(h);EQC=-1;int r=go(len);hw=tx=0;return r;}
int layout_tex_pt(int len,int h){return layout_any_pt(latex(len),h);}
#include "평가원.h"
static int spaced(int len){                        // 이름으로 바꾼 뒤 평가원 간격을 넣어 S에 되돌린다. 넣을 수 없으면 그대로 둔다
  len=names(len);if(len>=(int)sizeof S)return 0;for(int i=0;i<len;i++)S[i]=O[i];S[len]=0;int n=kice(len);if(n<0||n>=(int)sizeof S)return len;for(int i=0;i<n;i++)S[i]=O[i];S[n]=0;return n;}
static int lay(int len,int h){air=0;hw=tx=kc=1;DV=6;setsize(h);EQC=-1;int r=go(len);hw=tx=kc=0;DV=12;return r;}
int layout_any_kice(int len,int h){return lay(spaced(len),h);}
int layout_raw_kice(int len,int h){return lay(len,h);}
int layout_raw_kice2(int len,int h){len=names(len);if(len>=(int)sizeof S)return 0;for(int i=0;i<len;i++)S[i]=O[i];S[len]=0;return lay(len,h);}   // 스크립트는 쓴 그대로, 모양만 시험지처럼
int layout_tex_kice(int len,int h){return layout_any_kice(latex(len),h);}
int script_spaced(int len){len=spaced(len);on=0;for(int i=0;i<len;i++)oc(S[i]);O[on]=0;return on;}
int script_spaced2(int len){len=spaced(latex(len));on=0;for(int i=0;i<len;i++)oc(S[i]);O[on]=0;return on;}
int script_kice(int len){zscript=1;len=spaced(latex(len));zscript=0;on=0;for(int i=0;i<len;i++)oc(S[i]);O[on]=0;return on;}
#ifdef __wasm__
__attribute__((import_module("typst_env"),import_name("wasm_minimal_protocol_send_result_to_host")))void send(const char*,int);
__attribute__((import_module("typst_env"),import_name("wasm_minimal_protocol_write_args_to_buffer")))void recv(char*);
__attribute__((export_name("math")))int math(int n){if(n>(int)sizeof S-1){send("input too long",14);return 1;}recv(S);S[n]=0;layout(n);send(O,on);return 0;}
#define EXP(a,f) __attribute__((export_name(#a)))int a(int n){if(n>(int)sizeof S-1){send("input too long",14);return 1;}recv(S);S[n]=0;f(n);send(O,on);return 0;}
// 크기를 받는 것: 첫 인수는 글자 크기(HWPUNIT, 1pt=100)를 적은 숫자, 둘째 인수는 식
#define EXP2(a,f) __attribute__((export_name(#a)))int a(int m,int n){if(m+n>(int)sizeof S-1){send("input too long",14);return 1;}recv(S);int h=0;for(int i=0;i<m;i++)h=h*10+S[i]-'0';for(int i=0;i<n;i++)S[i]=S[i+m];S[n]=0;f(n,h<100?100:h>50000?50000:h);send(O,on);return 0;}
EXP2(math_pt,layout_pt) EXP2(tex_pt,layout_tex_pt) EXP2(any_pt,layout_any_pt) EXP2(tex_kice,layout_tex_kice) EXP2(any_kice,layout_any_kice) EXP2(raw_kice,layout_raw_kice2) EXP(tex_script_kice,script_kice)
EXP(math_air,layout_air) EXP(tex,layout_tex) EXP(tex_script,script_tex)
void*memcpy(void*d,const void*s,__SIZE_TYPE__ n){char*a=d;const char*b=s;while(n--)*a++=*b++;return d;}
void*memset(void*d,int c,__SIZE_TYPE__ n){char*a=d;while(n--)*a++=c;return d;}
#else
char*pjh_in(void){return S;}char*pjh_out(void){return O;}
#endif
#ifndef __wasm__
float qgw(int g,int h){return gw(g,h);} int qppem(int h){return ppem(h);} float qdsz(int h){return dsz(h);}
#endif
