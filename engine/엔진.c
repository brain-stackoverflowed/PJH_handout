// PJH 수식 엔진: 한/글 수식 스크립트 -> 글자 좌표. 외부 라이브러리 없음.
// 규칙은 11pt에서 잰 값을 em으로 바꿔 쓴다. 좌표 단위는 내부 1100 = 1em, y는 위가 +.
enum{K_ORD,K_DIGIT,K_BIN,K_REL,K_OPEN,K_CLOSE,K_COMMA,K_PRIME,K_SYM,K_BIG,K_INT,K_LIM,K_FUNC,K_SWITCH,K_THIN,K_SPACE,K_FRAC,K_STRUCT,K_LR,K_GROUP,K_SCR,K_WORD};
#include "표.h"
#include "조정.h"
#include "기호.h"
#include "잉크.h"
#include "작은글자.h"
#include "윤곽.h"
typedef struct{int g,o,ol;float x,y,sx,sy,sk,w,h;}Prim;           // g=0: 줄(w,h)
typedef struct{unsigned char kind,scr,cap,isfunc,islim,low,lean,ends;float w,up,dn,sup,sub,room;int p0,p1;}It;
#define MAXP 20000
#define MAXT 12000
#define MAXI 6000
static Prim P[MAXP];static int np;
static char S[60000];static int TK[MAXT],TL[MAXT],nt,pos;static char TQ[MAXT];
static It ST[MAXI];static int ns;
static int upright,bold,full_line,depth,unknown,aug;
static Ent HE;static char HK[24];
#define EM 1100.f
static int air;                                   // 1이면 고른 간격과 읽기 좋은 크기, 0이면 한/글 그대로
static const float SC0[4]={1.f,.68f,.4624f,.314432f},SC1[4]={1.f,.68f,A_둘째첨자,A_셋째첨자};
static const float DR0[4]={1.003f,.676f,.458f,.311f},DR1[4]={1.003f,.676f,A_둘째첨자,A_셋째첨자};       // 실제로 그려지는 크기
#define SC (air?SC1:SC0)
#define DRAW (air?DR1:DR0)
static const float LINE[4]={1125,750,525,375};
static const float UPB[4]={953,640.5f,443,303.5f};
static int lv(int l){return l>3?3:l;}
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
static Prim*put(int g,float x,float y,float sx,float sy){if(np>=MAXP)np=MAXP-1;Prim*p=&P[np++];p->g=g;p->o=p->ol=0;p->x=x;p->y=y;p->sx=sx;p->sy=sy;p->sk=0;p->w=p->h=0;return p;}
static void seg(float x,float y,float dx,float dy,float th){Prim*p=put(-1,x,y,th,0);p->w=dx;p->h=dy;}
static void rule(float x,float yc,float w,float h){Prim*p=put(0,x,yc,1,1);p->w=w;p->h=h;}
static void mv(It*a,float dx,float dy){for(int i=a->p0;i<a->p1;i++){P[i].x+=dx;P[i].y+=dy;}}
static It mk(int k,float w,int l){It a;a.kind=k;a.scr=a.cap=a.isfunc=a.islim=a.low=a.lean=a.ends=0;a.room=0;a.w=w;l=lv(l);a.up=UPB[l];a.dn=LINE[l]-UPB[l];a.sup=a.sub=0;a.p0=a.p1=np;return a;}
static float tall(It*a){return a->up+a->dn;}
static float mid(int l){l=lv(l);return UPB[l]-LINE[l]/2;}
static float bsz(int l){static const float z[4]={1100,748,509,346};return z[lv(l)];}
static float unit(int l){static const float z[4]={1100,750,500,350};return z[lv(l)];}

// ---- 토큰 ----
static const char*const FUN[]={"arcsin","arccos","arctan","sinh","cosh","tanh","coth","sin","cos","tan","cot","sec","csc","cosec","log","ln","lg","exp","det","dim","gcd","lcm","max","min","mod","arg","ker","hom","Exp","Ln",0};
static const char*const KW[]={"over","atop","choose","binom","sqrt","root","of","LEFT","RIGHT","left","right","lim","Lim","limsup","liminf","from","to","rm","it","bold","matrix","pmatrix","bmatrix","dmatrix","vmatrix","Bmatrix","cases","pile","lpile","rpile","eqalign","bar","vec","dyad","hat","tilde","dot","ddot","acute","grave","check","breve","arch","under","overline","underline","widehat","widetilde","box","not","lfloor","rfloor","lceil","rceil","langle","rangle","rel","buildrel","smallover","LSUP","LSUB","lsup","lsub","sup","sub","overbrace","underbrace","phantom","text","bigg","BIGG","UNDEROVER","color","longdiv","ladder","sladder","slad","XARROW","DSIZE","DSIZEL","DSIZER","cancel","bcancel","xcancel","augment","lmatrix","rmatrix","lvec","uarch","mathring","overbracket","underbracket","hphantom","vphantom","benzene",0};
static int isfun(const char*s,int n){for(int i=0;FUN[i];i++)if(sl(FUN[i])==n&&eqn(s,FUN[i],n))return 1;return 0;}
static int iskw(const char*s,int n){for(int i=0;KW[i];i++)if(sl(KW[i])==n&&eqn(s,KW[i],n))return 1;return 0;}
static void tk(int a,int n,int q){if(nt<MAXT){TK[nt]=a;TL[nt]=n;TQ[nt]=q;nt++;}}
static int u8(const char*s,int*c){unsigned char a=s[0];if(a<0x80){*c=a;return 1;}if(a<0xe0){*c=(a&31)<<6|(s[1]&63);return 2;}if(a<0xf0){*c=(a&15)<<12|(s[1]&63)<<6|(s[2]&63);return 3;}*c=(a&7)<<18|(s[1]&63)<<12|(s[2]&63)<<6|(s[3]&63);return 4;}
static void word(int a,int n){       // 이어 쓴 글자: 앞에서부터 가장 긴 명령을 뗀다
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
  nt=0;int i=0;
  while(i<len){int c=S[i];
    if(c==' '||c=='\n'||c=='\t'||c=='\r'){i++;continue;}
    if(c=='"'){int j=i+1;while(j<len&&S[j]!='"')j++;tk(i+1,j-i-1,1);i=j+1;continue;}
    if(al(c)){int j=i;while(j<len&&al(S[j]))j++;word(i,j-i);i=j;continue;}
    int h=0;for(int k=0;OP[k];k++){int n=sl(OP[k]);if(i+n<=len&&eqn(S+i,OP[k],n)){tk(i,n,0);i+=n;h=1;break;}}
    if(h)continue;
    if(c=='\''&&i+1<len&&S[i+1]=='\''){tk(i,2,2);i+=2;continue;}
    int u;int n=u8(S+i,&u);tk(i,n,0);i+=n;
  }}

// ---- 줄 ----
static It row(int l,int stop);
static It item(int l);
static It operand(int l);
static void push(It a){if(ns<MAXI)ST[ns++]=a;}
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
  float u=unit(l),pb=.14f*u,pr=l?.14f*EM:.21f*u,gap=.07f*(l==0?EM:l==1?700:500),t=0;if(l==0){pb=154;pr=231;gap=77;}
  if(air)for(int i=0;i<n;i++)bear(a+i,BL+i,BH+i);
  for(int i=0;i<n;i++){It*c=a+i,*b=i?a+i-1:0,*d=i+1<n?a+i+1:0;float left=0,right=0;
    if(c->kind==K_BIN||c->kind==K_REL){float p=c->kind==K_BIN?pb:pr;
      if(b&&b->kind!=K_BIN&&b->kind!=K_REL&&b->kind!=K_OPEN&&b->kind!=K_COMMA&&b->kind!=K_SWITCH){
        if(b->kind==K_FRAC||b->kind==K_LR||b->kind==K_STRUCT||b->kind==K_BIG||b->kind==K_INT||b->kind==K_LIM||b->islim)left=0;
        else if(b->scr)left=fmx(p,(c->kind==K_BIN?.2f:.3f)*u);
        else left=p;}
      if(d&&d->kind!=K_BIN&&d->kind!=K_REL&&d->kind!=K_CLOSE&&d->kind!=K_COMMA)right=p;
    }else if((c->kind==K_OPEN||c->kind==K_CLOSE)&&b){
      if(b->scr)left=.1f*u;
      else if(b->kind==K_ORD||b->kind==K_DIGIT||b->kind==K_FUNC||b->kind==K_PRIME||b->kind==K_THIN||b->kind==K_SPACE||b->kind==K_SYM)left=gap;
    }else if((c->kind==K_FUNC||c->isfunc)&&b){if((b->kind==K_ORD&&!b->scr)||b->kind==K_FUNC)left=(int)(EM*SC[lv(l)]/8);}
    else if(c->kind==K_COMMA&&d&&d->kind!=K_BIN)right=gap;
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
    t+=left;mv(c,t,0);
    if(air&&b&&!isgap(b)&&!isgap(c)&&b->p1>b->p0&&c->p1>c->p0&&!isdots(P[c->p0].g)&&!isdots(P[b->p1-1].g)){   // 획이 붙어 보이지 않을 최소 틈
      float q=apart(b->p0,b->p1,c->p0,c->p1),x=A_글자틈*EM*SC[lv(l)]-q;if(q<FAR/2&&x>0){mv(c,x,0);t+=x;}}
    t+=c->w+right;}
  return t;}
static It joined(int s0,int p0,int l,int k){
  It r=mk(k,0,l);int n=ns-s0;r.w=jw(ST+s0,n,l);
  if(n){r.up=-1e9f;r.dn=-1e9f;for(int i=s0;i<ns;i++){r.up=fmx(r.up,ST[i].up);r.dn=fmx(r.dn,ST[i].dn);}
    r.sup=ST[ns-1].sup;r.sub=ST[ns-1].sub;r.lean=ST[ns-1].cap==1&&!ST[ns-1].scr;r.low=1;for(int i=s0;i<ns;i++)if(!ST[i].low)r.low=0;if(n==1){r.cap=ST[s0].cap&&!ST[s0].scr;r.room=ST[s0].room;}}
  if(n==1&&ST[s0].kind==K_FRAC)r.ends=8;else if(n)r.ends=(ST[s0].kind==K_LR||ST[s0].kind==K_OPEN)+2*(ST[ns-1].kind==K_LR||ST[ns-1].kind==K_CLOSE);
  r.p0=p0;r.p1=np;ns=s0;return r;}
static It frac(It a,It b,int l,int line){
  float u=EM*SC[lv(l)];It r=mk(K_FRAC,line==1?fmx(fmx(a.w,b.w)+(air?.36f:.5f)*u,air?.7f*u:u):fmx(a.w,b.w),l);
  float room=line==1?.15f*u:line==2?.07f*u:.05f*u;
  mv(&a,(r.w-a.w)/2,.361f*u+room+a.dn);mv(&b,(r.w-b.w)/2,.361f*u-room-b.up);
  if(line==1)rule((air?.07f:.1f)*u,A_분수줄*u,r.w-(air?.14f:.2f)*u,A_줄굵기*u);
  r.up=tall(&a)+room+.361f*u;r.dn=tall(&b)+room-.361f*u;r.p0=a.p0;r.p1=np;return r;}
// 세로로 늘이는 기호: 위 끝 up, 아래 끝 -dn
static void piece(int g,float x,float y,int l){put(g,x,y,DRAW[lv(l)],DRAW[lv(l)]);}
static void ext(int g,float x,float y0,float y1,int l){const BB*b=bb(g);float h=(b->y1-b->y0)*EM;if(y1<=y0)return;float sy=(y1-y0)/h;put(g,x,y0-b->y0*EM*sy,DRAW[lv(l)],sy);}
static float delim(int t,float x,float up,float dn,int l,int right){   // 폭을 돌려준다
  float z=DRAW[lv(l)],H=(up+dn)/EM,s=EM*z;float w=525*(l?SC[lv(l)]*1.02f:1);
  if(t=='.')return 0;
  if(t>=0x80||t=='/'||t=='\\'){int g=t=='/'?0xe054:t;const Uni*v=uni(t);float a=t=='/'?.5f:v?v->a/1000.f:.5f;float d0=t=='/'||t=='\\'?.2f:.25f;put(g,x,-dn+d0*H*EM,z,H);return a*s;}
  int one=t=='('?0xe044:t==')'?0xe045:t=='{'?0xe04b:t=='}'?0xe04c:t=='|'?0xe101:0;
  if(t=='('||t==')')w=375*(l?.75f:1);
  if(t=='N'||t=='<'||t=='>'){float k=l?SC[lv(l)]:1,ww=t=='N'?fmx(w,.25f*H*EM):fmx(.32f*EM*k,.25f*H*EM);int g=t=='N'?0x2225:t=='<'?0x27e8:0x27e9;
    put(g,x+(ww-(t=='N'?.5f:.389f)*s)/2,up-.76f*H*EM,z,H);return ww;}
  if(t=='F'||t=='f'||t=='C'||t=='c'){float ww=fmx(w,.25f*H*EM);x+=(ww-w)/2;w=ww;}
  int big=0;
  if(t=='('||t==')'||t=='{'||t=='}')big=H>A_괄호조립*SC[lv(l)];
  if(one&&!big){float sy=H*A_괄호늘임;put(one,x,up-A_괄호위*EM*sy,z,sy);return w;}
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
  if(T(i,"{")||T(i,"lbrace")||T(i,"LBRACE"))return'{';if(T(i,"}")||T(i,"rbrace")||T(i,"RBRACE"))return'}';
  if(T(i,"||")||T(i,"VERT"))return'N';if(T(i,"|")||T(i,"vert")||T(i,"LINE"))return'|';if(T(i,"<")||T(i,"langle"))return'<';if(T(i,">")||T(i,"rangle"))return'>';
  if(Tci(i,"lfloor"))return'F';if(Tci(i,"rfloor"))return'f';if(Tci(i,"lceil"))return'C';if(Tci(i,"rceil"))return'c';(void)close;if(i<nt&&!TQ[i]){int u;u8(S+TK[i],&u);if(u>=0x80||u=='/')return u==0x2016||u==0x2225?'N':u==0x27e8?'<':u==0x27e9?'>':u==0x230a?'F':u==0x230b?'f':u==0x2308?'C':u==0x2309?'c':u;}if(i<nt&&TQ[i]==1&&S[TK[i]]=='\\')return'\\';return'.';}
static It fence(int o,It in,int c,int l){
  It r=mk(K_LR,0,l);
  if(air){                                        // 안쪽 틈을 획에서 재어 양쪽을 같게, 바깥 빈칸은 조금만 남긴다
    float u=EM*SC[lv(l)],a,b,q=(o=='|'||o=='N'?A_막대틈:A_괄호틈)*u,m=(o=='|'||o=='N'?A_막대틈-.04f:A_홀로)*u;bear(&in,&a,&b);int e0=in.p1;
    It O=mk(K_LR,0,l),C;O.w=delim(o,0,in.up,in.dn,l,0);O.p0=e0;O.p1=np;C=mk(K_LR,0,l);C.w=delim(c,0,in.up,in.dn,l,1);C.p1=np;
    float x=0,y,z;if(O.p1>O.p0){bear(&O,&y,&z);mv(&O,m-y,0);x=m-y+O.w-z+q-a+(in.ends&1?A_겹괄호틈*u:0);}
    mv(&in,x,0);x+=in.w;if(C.p1>C.p0){bear(&C,&y,&z);x+=q-b-y+(in.ends&2?A_겹괄호틈*u:0);mv(&C,x,0);x+=C.w-z+m;}
    r.w=x;r.up=in.up;r.dn=in.dn;r.room=in.room;r.p0=in.p0;r.p1=np;return r;}
  float w=delim(o,0,in.up,in.dn,l,0);mv(&in,w,0);w+=in.w+(air&&in.lean?.07f*EM*SC[lv(l)]:0);w+=delim(c,w,in.up,in.dn,l,1);
  r.w=w;r.up=in.up;r.dn=in.dn;r.room=in.room;r.p0=in.p0;r.p1=np;return r;}
static float letterw(const Ent*e,int l){const Opt*o=opt(e->g);if(o&&!bold)return o->w[l>1?2:l]*1.1f*SC[lv(l)];
  return air&&l>1?e->w[0]*SC[lv(l)]:e->w[lv(l)];}
static It glyph(const Ent*e,int l){
  float z=DRAW[lv(l)];It r=mk(e->kind,letterw(e,l),l);if(!e->g)unknown=1;
  if(e->g==-3){for(int i=0;i<3;i++)put(0xe053,i*r.w/3,0,z,z);r.p1=np;return r;}
  if(e->g){float dy=0;int g=e->g;
    if((g>=0xe044&&g<=0xe04f)||g==0xe052||g==0xe053||g==0xe055||g==0xe056)dy=A_연산자올림*EM*SC[lv(l)];
    if(g<128)dy=A_로만올림*EM*SC[lv(l)];
    float dx=0;if(g==0xe050){dy=.1f*EM*SC[lv(l)];dx=.08f*EM*SC[lv(l)];if(air){dy=A_프라임높이*EM*SC[lv(l)];z*=A_프라임크기;}}
    if(g==0x2208||g==0x220b||g==0x2225||g==0x21c4||g==0x2135||g==0x2020||g==0x2021||g==0x3a9||g==0x2211||g==0x222b||g==0x222e){dy=.1f*EM*SC[lv(l)];r.up+=dy;r.dn+=dy;}
    Prim*p=put(g,dx,dy,z,z);if(g>=0xe000&&g<=0xe019)p->sk=A_기울기;small(p,l);
    if(bold){p->w=1;p->o=0;if((g>=0xe0e5&&g<=0xe0fe)||(g>=0xe000&&g<=0xe03d))r.w+=75*SC[lv(l)];}
    r.low=(g>=0xe0e5&&g<=0xe0fe);}
  int c=e->k[0];r.cap=(c>='A'&&c<='Z')||e->g==0xe0c4;if(e->kind!=K_ORD&&e->kind!=K_SYM)r.cap=0;if(c=='s'&&e->k[1]=='m')r.cap=1;if(e->g==0x2207)r.cap=2;r.p1=np;return r;}
static It text(int i,int l){           // 따옴표 글과 함수 이름
  It r=mk(TQ[i]==1?K_WORD:K_FUNC,0,l);float z=DRAW[lv(l)];int up1=TQ[i]!=1||upright;int a=TK[i],e=a+TL[i];float x=0;
  while(a<e){int u;a+=u8(S+a,&u);
    if(u<128&&al(u)&&!up1){char b[2]={(char)u,0};const Ent*q=find(b,1);Prim*p=put(q->g,x,0,z,z);if(q->g<=0xe019)p->sk=A_기울기;small(p,l);x+=letterw(q,l);}
    else if(u<128&&al(u)){char b[5]={'r','m',' ',(char)u,0};const Ent*q=find(b,4);small(put(u,x,A_로만올림*EM*SC[lv(l)],z,z),l);x+=letterw(q,l);}
    else if(u==' ')x+=.25f*EM*SC[lv(l)];
    else{char b[2]={(char)u,0};const Ent*q=u<128?find(b,1):0;if(q&&q->g>0){small(put(q->g,x,0,z,z),l);x+=letterw(q,l);}else{put(u,x,0,z,z);x+=1050*SC[lv(l)];}}}
  r.w=x;r.p1=np;return r;}
static float beside(It*b,It*s,float tuck,float U){  // 첨자 s를 본글자 b에서 A_첨자틈만큼 띄우려면 옮길 거리. tuck: 본글자의 오른쪽 끝 안으로 들어갈 수 있는 한도
  float a,e,lo,hi,q;It t=*b;t.w=0;if(b->p1<=b->p0||s->p1<=s->p0)return 0;bear(&t,&a,&e);hi=-e;t=*s;bear(&t,&lo,&e);
  q=apart(b->p0,b->p1,s->p0,s->p1);return q>FAR/2?hi-tuck-lo:fmx((s->ends==8?A_첨자틈분수:A_첨자틈)*U-q,hi-tuck-lo);}
static It scripts(It b,It*u,It*d,int l){
  float s=bsz(l+1),um=mid(l+1);It r=b;r.p1=np;
  if(b.kind==K_LIM||b.kind==K_BIG){float w=b.w;if(u)w=fmx(w,u->w);if(d)w=fmx(w,d->w);
    mv(&b,(w-b.w)/2,0);if(u){mv(u,(w-u->w)/2,b.up+u->dn+A_첨자내림*EM);r.up+=tall(u);}if(d){mv(d,(w-d->w)/2,-b.dn-d->up+A_한계아래*EM);r.dn+=tall(d);}
    r.w=w;return r;}
  if(b.kind==K_INT){float h=LINE[lv(l+1)]/2;float w=b.w;
    if(u){mv(u,b.w-A_적분위왼*EM*SC[lv(l)],b.up-h+u->dn+A_첨자내림*EM);r.up+=tall(u)-h;w=fmx(w,b.w+u->w);}
    if(d){float x=b.w-605*(l?SC[lv(l)]:1);mv(d,x,-b.dn+h-d->up+A_첨자내림*EM);r.dn+=tall(d)-h;w=fmx(w,x+d->w);}
    r.w=w;return r;}
  float md=(b.up-b.room-b.dn)/2,nsub=d?d->sub:0;if(u&&d)nsub=u->sup;float ex=0,w=0;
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
static It arg(int l){                                 // 첨자 한 덩이
  if(pos>=nt)return mk(K_GROUP,0,l);
  if(T(pos,"{")){pos++;It r=row(l,'}');if(T(pos,"}"))pos++;r.kind=K_GROUP;return r;}
  return item(l);}
static It attach(It b,int l){
  while(pos<nt){int up=isup(pos),dn=isdn(pos),fr=T(pos,"from"),to=(b.kind==K_BIG||b.kind==K_INT||b.kind==K_LIM)&&T(pos,"to");
    if(!up&&!dn&&!fr&&!to)break;
    It U,D;int hu=0,hd=0;
    for(int k=0;k<2&&pos<nt;k++){
      int a=isup(pos)||((fr||hd)&&T(pos,"to")),c=isdn(pos)||T(pos,"from");if(!hd&&!a&&to&&T(pos,"to"))a=1;
      if(a&&!hu){pos++;U=arg(l+1);hu=1;}else if(c&&!hd){pos++;D=arg(l+1);hd=1;}else break;}
    int p0=b.p0;b.p1=b.p1;b=scripts(b,hu?&U:0,hd?&D:0,l);b.p0=p0;b.p1=np;}
  return b;}
static It operand(int l){It a=arg(l);return attach(a,l);}
static float ixh;                                 // 근호 첨자의 글자 키
static int allxh(It*c){                           // n, m처럼 키 작은 소문자로만 되어 있는가
  if(c->p1<=c->p0)return 0;
  for(int i=c->p0;i<c->p1;i++){int k=P[i].g-0xe0e5;if(k<0||k>25||((1<<k)&((1<<1)|(1<<3)|(1<<5)|(1<<7)|(1<<8)|(1<<9)|(1<<10)|(1<<11)|(1<<19))))return 0;}   // b d f h i j k l t
  return 1;}
static It root(It in,It*ix,int l){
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
static It accent(int kind,It in,int l){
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
static It table(int l,int align,float cgap){float rgap=align==3?.1f:A_행간격;int tops=align>=4;if(tops)align-=4;int ag=aug;aug=0;            // 여는 { 다음부터
  static It C[8][MR][MC];static int dep=0;if(dep>7){unknown=1;return mk(K_GROUP,0,l);}
  It (*c)[MC]=C[dep];dep++;static int NCs[8][MR];int*nc=NCs[dep-1];int nr=0,mc=0,p0=np;float u=EM*SC[lv(l)];
  while(nr<MR){nc[nr]=0;for(;;){It a=row(l,'&');if(nc[nr]<MC)c[nr][nc[nr]++]=a;if(T(pos,"&")){pos++;continue;}break;}
    if(nc[nr]>mc)mc=nc[nr];nr++;if(T(pos,"#")){pos++;continue;}break;}
  if(T(pos,"}"))pos++;
  if(nr>1&&nc[nr-1]==1&&c[nr-1][0].w==0&&c[nr-1][0].p0==c[nr-1][0].p1)nr--;
  float cw[MC]={0},up[MR],dn[MR],mu[MR]={0},md[MR]={0},H=0;
  for(int i=0;i<nr;i++){up[i]=dn[i]=LINE[lv(l)]/2;for(int j=0;j<nc[i];j++){cw[j]=fmx(cw[j],c[i][j].w);mu[i]=fmx(mu[i],c[i][j].up);md[i]=fmx(md[i],c[i][j].dn);float t=tall(&c[i][j])/2;up[i]=fmx(up[i],t);dn[i]=up[i];}if(align==3)up[i]=dn[i]=(mu[i]+md[i])/2;H+=up[i]+dn[i]+(i?rgap*u:0);}
  float ax=mid(l),y=ax+H/2,W=0;for(int j=0;j<mc;j++)W+=cw[j]+(j?cgap*u:0);
  for(int i=0;i<nr;i++){y-=up[i];float x=0;for(int j=0;j<nc[i];j++){float o=cw[j]-c[i][j].w;int al2=align==3?(j%2?0:2):align;mv(&c[i][j],x+(al2==0?0:al2==1?o/2:o),align==3||tops?y+up[i]-(tops?c[i][j].up:mu[i]):y-(c[i][j].up-c[i][j].dn)/2);x+=cw[j]+cgap*u;}y-=dn[i]+rgap*u;}
  if(ag&&ag<mc){float x=0;for(int j=0;j<ag;j++)x+=cw[j]+cgap*u;rule(x-cgap*u/2,ax,A_줄굵기*u,H);}
  It r=mk(K_STRUCT,W,l);r.up=ax+H/2;r.dn=H/2-ax;r.p0=p0;r.p1=np;dep--;return r;}
static It bigsign(const Ent*e,int l,int small){
  float k=SC[lv(l)];int I=e->kind==K_INT;It r=mk(e->kind,e->w[0]*k,l);
  if(small){r.kind=K_SYM;put(e->g,0,0,DRAW[lv(l)],DRAW[lv(l)]);r.w=.7f*EM*k;r.p1=np;return r;}
  if(I){float h=2050*k;r.up=h/2+.305f*EM*k;r.dn=h-r.up;put(e->g,0,A_적분자리*EM*k,A_적분크기*k,A_적분크기*k);}
  else{float h=1462.5f*k;r.up=mid(l)+h/2;r.dn=h-r.up;put(e->g,0,A_합자리*EM*k,A_합크기*k,A_합크기*k);}
  r.p1=np;return r;}
static It limword(const char*w,int l){float k=SC[lv(l)];It r=mk(K_LIM,0,l);float h=1350*k,x=0;r.up=h/2+.361f*EM*k;r.dn=h-r.up;
  for(;*w;w++){put(*w,x,A_극한자리*EM*k,A_극한크기*k,A_극한크기*k);x+=(*w=='m'?1.0065f*EM:*w=='L'?.75f*EM:*w=='s'?.572f*EM:*w=='u'||*w=='p'||*w=='n'?.655f*EM:*w=='f'?.41f*EM:.349f*EM)*k;}
  r.w=x;r.p1=np;return r;}
static It item0(int l){
  int i=pos++;int p0=np;
  if(TQ[i]==1)return text(i,l);
  if(TQ[i]==2){const Ent*e=find("'",1);It a=glyph(e,l),b=glyph(e,l);mv(&b,.139f*(air?A_프라임크기:1)*EM*SC[lv(l)],0);a.w=300*SC[lv(l)];a.p1=np;return a;}
  if(T(i,"{")){It r=row(l,'}');if(T(pos,"}"))pos++;r.kind=K_GROUP;return r;}
  if(Tci(i,"rm")){upright=1;return mk(K_SWITCH,0,l);}
  if(Tci(i,"it")){upright=0;bold=0;return mk(K_SWITCH,0,l);}
  if(Tci(i,"bold")){bold=1;return mk(K_SWITCH,0,l);}
  if(T(i,"`"))return mk(K_THIN,(int)(EM*SC[lv(l)]/8),l);
  if(T(i,"~"))return mk(K_SPACE,EM*SC[lv(l)]/2,l);
  if(T(i,"lim")||T(i,"Lim")){int L=T(i,"Lim");It r=limword(L?"Lim":"lim",l);return r;}
  if(T(i,"limsup")||T(i,"liminf")){It r=limword("lim",l);It b=limword(T(i,"limsup")?"sup":"inf",l);r.w+=b.w;mv(&b,r.w-b.w,0);r.p1=np;return r;}
  if(T(i,"sqrt"))return root(operand(l),0,l);
  if(T(i,"root")){int li=air?l+1:l;It a=operand(li);if(T(pos,"of")){pos++;
      float f=DRAW[lv(l+1)],lo=allxh(&a),g=(air?lo?A_근호첨자문자:A_근호첨자크기:A_색인크기)*SC[lv(l)];ixh=(lo?.443f:.668f)*g*EM;                          // 색인은 반 크기
      for(int q=a.p0;q<a.p1;q++){P[q].x*=g/SC[lv(li)];P[q].y*=g/SC[lv(li)];P[q].sx*=g/SC[lv(li)];P[q].sy*=g/SC[lv(li)];P[q].w*=P[q].g?1:g;P[q].h*=g;}
      a.w*=g/SC[lv(li)];(void)f;It b=operand(l);return root(b,&a,l);}
    return root(a,0,l);}
  if(T(i,"binom")){It a=operand(l),b=operand(l);It f=frac(a,b,l,2);f.p0=p0;return fence('(',f,')',l);}
  if(Tci(i,"left")){int o=dcode(pos,0);pos++;It in=row(l,'R');int c='.';if(Tci(pos,"right")){pos++;c=dcode(pos,1);pos++;}in.p0=p0;return fence(o,in,c,l);}
  {static const char*const A[]={"bar","vec","dyad","under","hat","tilde","dot","ddot","acute","grave","check","arch","overline","underline","widehat","widetilde","breve",0};static const int K[]={0,1,2,3,4,5,6,7,8,9,10,11,0,3,4,5,10};
   for(int a=0;A[a];a++)if(T(i,A[a])){It in=operand(l);It r=accent(K[a],in,l);if(a>=14&&a<=15){}return r;}}
  if(T(i,"longdiv")){It a=arg(l),q=arg(l),b=arg(l);float u=EM*SC[lv(l)],z=DRAW[lv(l)],x=a.w+.034f*u,top=b.up+.084f*u,H=(top+b.dn+.018f*u)/(.991f*EM);
    put(0xe10f,x,top-.782f*H*EM,z,H);mv(&b,a.w+.34f*u,0);float e=a.w+.34f*u+b.w;rule(x+.23f*u,top-A_줄굵기*u/2,e+.05f*u-x-.23f*u,A_줄굵기*u);mv(&q,e-q.w,b.up+.198f*u+q.dn);
    It r=mk(K_STRUCT,fmx(e+.05f*u,e),l);r.up=b.up+.198f*u+tall(&q);r.dn=fmx(a.dn,b.dn);return r;}
  if(T(i,"ladder")||T(i,"sladder")||T(i,"slad")){if(!T(pos,"{"))return mk(K_GROUP,0,l);pos++;static It C[MR][MC];int nc[MR],nr=0,mc=0;float u=EM*SC[lv(l)],h=LINE[lv(l)],w0=0,cw[MC]={0};
    while(nr<MR){nc[nr]=0;for(;;){It a=row(l,'&');if(nc[nr]<MC)C[nr][nc[nr]++]=a;if(T(pos,"&")){pos++;continue;}break;}nr++;if(T(pos,"#")){pos++;continue;}break;}if(T(pos,"}"))pos++;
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
  if(T(i,"color")){It c=arg(l);np=c.p0;return arg(l);}
  if(Tci(i,"bigg")){int o=pos++;const Ent*e=o<nt?find(S+TK[o],TL[o]):0;if(!e)return mk(K_GROUP,0,l);It r=glyph(e,l);r.cap=0;r.kind=K_WORD;r.room=-1;return r;}
  if(T(i,"box")){It in=operand(l);float u=EM*SC[lv(l)],h=A_줄굵기*u;It r=mk(K_STRUCT,in.w+.195f*u,l);mv(&in,.0975f*u,0);r.up=in.up+.1f*u;r.dn=in.dn+.1f*u;rule(0,r.up,r.w,h);rule(0,-r.dn,r.w,h);rule(0,(r.up-r.dn)/2,h,tall(&r));rule(r.w-h,(r.up-r.dn)/2,h,tall(&r));return r;}
  if(T(i,"not")){It in=pos<nt&&T(pos,"{")?arg(l):item(l);if(isup(pos)||isdn(pos))in=attach(in,l);float H=tall(&in)/EM;put(0xe054,0,in.up-A_괄호위*H*EM,(in.w/EM+(in.cap?.155f:0))*2,H);in.kind=K_STRUCT;return in;}
  if(T(i,"phantom")){It in=operand(l);np=in.p0;in.p1=np;return in;}
  if(T(i,"overbrace")||T(i,"underbrace")){int o=T(i,"overbrace");It a=arg(o?l:l+1),b;int two=T(pos,"{");float u=EM*SC[lv(l)],z=DRAW[lv(l)];
    if(two)b=arg(o?l+1:l);else{b=mk(K_GROUP,0,l+1);if(!o){It c=a;a=b;b=c;a.p0=a.p1=b.p0;}}
    It*X=o?&a:&b,*N=o?&b:&a;int hasN=N->w>0;float w=X->w+.95f*u,sy=hasN&&!o?z*.676f:z,y=o?X->up-.206f*u:-X->dn-(hasN?.30f:.554f)*u;
    int g=o?0xe106:0xe10a;mv(X,.475f*u,0);float e=1.02f*u,yc=y+.2925f*sy*EM;
    if(w>3*e){rule(e-.03f*u,yc,w/2-e*1.5f+.06f*u,.059f*sy*EM);rule(w/2+e/2-.03f*u,yc,w/2-e*1.5f+.06f*u,.059f*sy*EM);}
    put(g,0,y,z*1.017f,sy);put(g+1,w/2-e/2,y,z*1.017f,sy);put(g+3,w-e,y,z*1.017f,sy);
    It r=mk(K_STRUCT,w,l);r.up=X->up;r.dn=X->dn;
    if(hasN){mv(N,(w-N->w)/2,o?X->up+.354f*u+N->dn:-X->dn-.32f*u-N->up);if(o)r.up+=.354f*u+tall(N);else r.dn+=.32f*u+tall(N);}else if(o)r.up+=.3f*u;else r.dn+=.45f*u;
    return r;}
  if(T(i,"rel")||T(i,"buildrel")){int two=T(i,"rel"),left=T(pos,"larrow"),both=T(pos,"lrarrow");pos++;float u=EM*SC[lv(l)],z=DRAW[lv(l)];It a=arg(l),b=mk(K_GROUP,0,l);if(two)b=arg(l);
    float ln=fmx(a.w,b.w)+.305f*u,h=.2f*u,x0=left||both?h:0,w=x0+ln+(left?0:h),y=.09f*u;It r=mk(K_STRUCT,w,l);
    mv(&a,(w-a.w)/2,y+.6f*u);if(two)mv(&b,(w-b.w)/2,y-.78f*u);rule(x0,y+.2825f*u,ln,A_줄굵기*u);
    if(!left)put(0xe05a,x0+ln-.185f*u,y,z,z);if(left||both)put(0xe058,x0-.29f*u,y,z,z);
    r.up=y+.6f*u+a.up;if(two)r.dn=.78f*u-y+b.dn;return r;}
  {static const char*const M[]={"matrix","pmatrix","bmatrix","dmatrix","vmatrix","Bmatrix","cases","pile","lpile","rpile","eqalign","lmatrix","rmatrix",0};
   for(int m=0;M[m];m++)if(T(i,M[m])){if(!T(pos,"{"))return mk(K_GROUP,0,l);pos++;
     int al3=m==6?0:m==7?5:m==8?4:m==9?6:m==10?3:m==11?0:m==12?2:1;It t=table(l,al3,air&&(m<6||m>10)?.45f:air&&m==10?.26f:A_경우열);t.p0=p0;
     static const char O[]=".([||{{......",Cc[]=".)]||}.......";if(O[m]=='.')return t;return fence(O[m],t,Cc[m],l);}}
  if(T(i,"lfloor")||T(i,"rfloor")||T(i,"lceil")||T(i,"rceil")||T(i,"langle")||T(i,"rangle")||T(i,"||")||T(i,"VERT")){It r=mk(K_STRUCT,0,l);r.w=delim(dcode(i,0),0,r.up,r.dn,l,0);r.p1=np;return r;}
  if(isfun(S+TK[i],TL[i])&&TL[i]>1){It r=text(i,l);r.kind=K_FUNC;return r;}
  const Ent*e=0;
  if(upright&&TL[i]==1&&al(S[TK[i]])){char b[5]={'r','m',' ',S[TK[i]],0};e=find(b,4);}
  if(!e)e=find(S+TK[i],TL[i]);
  if(e){if(e->kind==K_BIG||e->kind==K_INT)return bigsign(e,l,0);return glyph(e,l);}
  int u;u8(S+TK[i],&u);const Uni*v=uni(u);
  if(v){float k=SC[lv(l)],z=DRAW[lv(l)],a=v->a*1.1f*k;int c=v->k;
    if(c==6||c==7){float q=c==7?1.5f:1.35f;It r=mk(c==7?K_INT:K_BIG,a*q,l);float h=(c==7?2050:1462.5f)*k;r.up=mid(l)+h/2;r.dn=h-r.up;put(u,0,mid(l)-.25f*q*EM*k,q*k,q*k);r.p1=np;return r;}
    It r=mk(c==1?K_BIN:c==2?K_REL:c==4?K_OPEN:c==5?K_CLOSE:c==3?K_SYM:K_ORD,a,l);Prim*p=put(u,0,0,z,z);if(bold)p->w=1;r.p1=np;return r;}
  It r=mk(K_ORD,u>=0x2e80?1050*SC[lv(l)]:525*SC[lv(l)],l);put(u,0,0,DRAW[lv(l)],DRAW[lv(l)]);r.p1=np;return r;}
static It item(int l){int p0=np;if(++depth>200){pos=nt;depth--;return mk(K_GROUP,0,l);}It r=item0(l);depth--;r.p0=p0;r.p1=np;snug(&r);return r;}
static int stopat(int st){st&=255;return pos>=nt||(st=='}'&&T(pos,"}"))||(st=='R'&&Tci(pos,"right"))||(st=='&'&&(T(pos,"&")||T(pos,"#")||T(pos,"}")));}
static It row(int l,int st){
  int s0=ns,p0=np;
  while(!stopat(st)){
    if(st!='&'&&(T(pos,"&"))){pos++;push(mk(K_SPACE,.2f*EM*SC[lv(l)],l));continue;}
    if(T(pos,"}")){pos++;continue;}
    if(isup(pos)||isdn(pos)){It b=ns>s0?ST[--ns]:mk(K_GROUP,0,l);push(attach(b,l));continue;}
    if(Tci(pos,"lsup")||Tci(pos,"lsub")){It b;if(ns>s0)b=ST[--ns];else b=mk(K_GROUP,0,l);It U,D,e=mk(K_GROUP,0,l);int hu=0,hd=0;
      while(Tci(pos,"lsup")||Tci(pos,"lsub")){int up=Tci(pos,"lsup");pos++;if(up){U=arg(l+1);hu=1;}else{D=arg(l+1);hd=1;}}
      float ur=hu?U.w:0,dr=hd?D.w:0,m=fmx(ur,dr);It g=scripts(e,hu?&U:0,hd?&D:0,l);if(hu)mv(&U,m-ur,0);if(hd)mv(&D,m-dr,0);mv(&b,g.w,0);if(air&&g.p1>g.p0&&b.p1>b.p0){float q=apart(g.p0,g.p1,b.p0,b.p1),x=A_첨자틈*EM*SC[lv(l)]-q;if(q<FAR/2&&g.w+x>0){mv(&b,x,0);g.w+=x;}}
      b.w+=g.w;b.up=fmx(b.up,g.up);b.dn=fmx(b.dn,g.dn);b.p1=np;push(b);continue;}
    int ov=T(pos,"over")||T(pos,"smallover"),at=T(pos,"atop"),ch=T(pos,"choose");
    if(ov||at||ch){pos++;It a;if(ns>s0)a=ST[--ns];else a=mk(K_GROUP,0,l);int q=a.p0;It b=operand(l);It f=frac(a,b,l,ov?1:ch?2:0);f.p0=q;f.p1=np;if(ch){f=fence('(',f,')',l);f.p0=q;f.p1=np;}push(f);continue;}
    if(T(pos,"{")){                                    // 묶음은 첨자·분수가 붙을 때만 덩이가 된다
      int p1=np,s1=ns;pos++;int q0=pos;(void)q0;
      It g=row(l,'}'+256);if(T(pos,"}"))pos++;
      (void)g;
      if(T(pos,"^")||T(pos,"_")||T(pos,"over")||T(pos,"atop")||T(pos,"choose")||T(pos,"smallover")||s1==MAXI){It j=joined(s1,p1,l,K_GROUP);push(j);}
      else if(s1>s0&&ns>s1&&(ST[s1-1].kind==K_INT||ST[s1-1].kind==K_BIG||ST[s1-1].kind==K_LIM))ST[ns-1].islim=1;
      continue;}
    {It q=item(l);if(air&&q.kind==K_SWITCH)continue;push(q);}
    if(ST[ns-1].kind==K_WORD&&ST[ns-1].room==-1){It*q=&ST[ns-1];q->room=0;if(ns-1>s0&&tall(&ST[ns-2])>LINE[lv(l)]*1.01f){Prim*p=&P[q->p0];float H=tall(&ST[ns-2])/EM;q->up=ST[ns-2].up;q->dn=ST[ns-2].dn;p->sy=H;p->y=q->up-A_괄호위*H*EM;}}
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
int layout(int len){air=0;return go(len);}
int layout_air(int len){air=1;return go(len);}
int layout_tex(int len){len=latex(len);air=1;return go(len);}
int script_tex(int len){len=latex(len);on=0;        // 한/글 수식 편집기에 붙일 수 있게 기호를 명령어로 쓴다
  static const char*const H[][2]={{"+-","PLUSMINUS"},{"-+","MINUSPLUS"},{"forall","FORALL"},{"||","VERT"},{"imag","IMAG"},{"angstrom","ANGSTROM"},{"models","MODELS"},{"'","prime"},{0,0}};
  for(int i=0;i<len;){int u,n=u8(S+i,&u);if(u<0x80||u>=0x2e80){for(int k=0;k<n;k++)oc(S[i+k]);i+=n;continue;}
    const char*nm=0;for(int j=0;ALIAS[j][0];j++)if(sl(ALIAS[j][0])==n&&eqn(S+i,ALIAS[j][0],n)){nm=ALIAS[j][1];break;}
    if(nm&&nm[0]=='b'&&nm[1]=='b')nm=0;
    if(nm)for(int j=0;H[j][0];j++)if(seq(H[j][0],nm)){nm=H[j][1];break;}
    if(!nm)for(int j=0;HWN[j].n;j++)if(HWN[j].u==u){nm=HWN[j].n;break;}
    if(nm){oc(' ');for(;*nm;nm++)oc(*nm);oc(' ');}else for(int k=0;k<n;k++)oc(S[i+k]);i+=n;}
  O[on]=0;return on;}
static int go(int len){
  np=ns=pos=depth=upright=bold=unknown=aug=0;lex(len);
  static int rs[200],k;k=0;int p0=0;It r;
  // 맨 바깥 #은 줄바꿈
  {static It L[MR];int n=0;for(;n<MR;){L[n++]=row(0,'&');if(T(pos,"#")||T(pos,"&")||T(pos,"}")){int nl=T(pos,"#");pos++;if(nl)continue;n--;push(L[n]);push(mk(K_SPACE,220,0));It q=row(0,'&');push(q);It j=joined(ns-3,L[n].p0,0,K_GROUP);L[n++]=j;if(T(pos,"#")){pos++;continue;}if(pos<nt)continue;}break;}
   if(n==1)r=L[0];else{float W=0,H=0;for(int i=0;i<n;i++){W=fmx(W,L[i].w);H+=tall(&L[i])+(i?.1f*EM:0);}float y=mid(0)+H/2;r=mk(K_GROUP,W,0);r.up=y;r.dn=H-y;for(int i=0;i<n;i++){y-=L[i].up;mv(&L[i],0,y);y-=L[i].dn+.1f*EM;}}}
  (void)rs;(void)p0;on=0;of(r.w/EM);oc(' ');of(r.up/EM);oc(' ');of(r.dn/EM);if(unknown){oc(' ');oc('?');}oc('\n');
  for(int i=0;i<np;i++){Prim*p=&P[i];if(p->g<0){oc('l');oc(' ');of(p->x/EM);oc(' ');of(p->y/EM);oc(' ');of((p->x+p->w)/EM);oc(' ');of((p->y+p->h)/EM);oc(' ');of(p->sx/EM);}else if(p->g){if(p->o){oc('o');oc(' ');oi(p->o);oc(' ');oi(p->ol);oc(' ');}oc('g');oc(' ');oi(p->g);oc(' ');of(p->x/EM);oc(' ');of(p->y/EM);oc(' ');of(p->sx);oc(' ');of(p->sy);oc(' ');of(p->sk);if(p->w){oc(' ');oc('b');}}
    else{oc('r');oc(' ');of(p->x/EM);oc(' ');of(p->y/EM);oc(' ');of(p->w/EM);oc(' ');of(p->h/EM);}oc('\n');}
  O[on]=0;return on;}
#ifdef __wasm__
__attribute__((import_module("typst_env"),import_name("wasm_minimal_protocol_send_result_to_host")))void send(const char*,int);
__attribute__((import_module("typst_env"),import_name("wasm_minimal_protocol_write_args_to_buffer")))void recv(char*);
__attribute__((export_name("math")))int math(int n){if(n>(int)sizeof S-1){send("input too long",14);return 1;}recv(S);S[n]=0;layout(n);send(O,on);return 0;}
#define EXP(a,f) __attribute__((export_name(#a)))int a(int n){if(n>(int)sizeof S-1){send("input too long",14);return 1;}recv(S);S[n]=0;f(n);send(O,on);return 0;}
EXP(math_air,layout_air) EXP(tex,layout_tex) EXP(tex_script,script_tex)
void*memcpy(void*d,const void*s,__SIZE_TYPE__ n){char*a=d;const char*b=s;while(n--)*a++=*b++;return d;}
void*memset(void*d,int c,__SIZE_TYPE__ n){char*a=d;while(n--)*a++=c;return d;}
#else
char*pjh_in(void){return S;}char*pjh_out(void){return O;}
#endif
