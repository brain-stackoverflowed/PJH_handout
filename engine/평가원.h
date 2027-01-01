// 평가원 간격: 한/글 스크립트에 시험지의 입력 습관대로 빈칸(`)과 글꼴 명령(it)을 넣는다.
// 개수는 최근 시험(2026, 2025학년도 수능과 9월 모의평가)의 배치를 스크립트로 되돌려 찾은 규칙이다. 그 전 시험은 띄우는 방식이 다르다.
enum{Z_START,Z_LET,Z_NUM,Z_REL,Z_ARR,Z_COL,Z_PM,Z_COMMA,Z_OPEN,Z_CLOSE,Z_BARR,Z_FN,Z_FNSUP,Z_FNSUB,Z_FSUP,Z_BIG,Z_STRUCT,Z_SCR,Z_PRIME,Z_SP,Z_EMPTY,Z_ETC};
enum{ZT=9000,ZD=200};
static int za[ZT],zl[ZT],zm[ZT],zn;           // 토큰의 자리, 길이, LEFT/RIGHT로 바꿀 괄호 표시
static int zq(int i,const char*s){return i>=0&&i<zn&&sl(s)==zl[i]&&eqn(S+za[i],s,zl[i]);}
static int zin(int i,const char*const*L){for(;*L;L++)if(zq(i,*L))return 1;return 0;}
static void zlex(int len){
  static const char*const M[]={"<->","!=","+-","-+","->","<-","<=",">=","==","<<",">>","||",0};
  zn=0;for(int i=0;i<len&&zn<ZT-1;){char c=S[i];if(c==' '||c=='\n'||c=='\t'||c=='\r'){i++;continue;}
    int n=1;if(c=='"'){while(i+n<len&&S[i+n]!='"')n++;if(i+n<len)n++;}
    else if(al(c))while(i+n<len&&al(S[i+n]))n++;
    else if(c>='0'&&c<='9'||c=='.')while(i+n<len&&(S[i+n]>='0'&&S[i+n]<='9'||S[i+n]=='.'))n++;
    else{int h=0;for(int k=0;M[k];k++){int q=sl(M[k]);if(i+q<=len&&eqn(S+i,M[k],q)){n=q;h=1;break;}}if(!h){int u;n=u8(S+i,&u);if(i+n>len)n=len-i;}}
    za[zn]=i;zl[zn]=n;zm[zn]=0;zn++;i+=n;}}
static int zscript;                            // 1이면 한/글에 붙일 스크립트를 만드는 중
static void zs(const char*s){while(*s)oc(*s++);}
static int zone(int i){if(i>=zn)return 0;return zl[i]==1&&al(S[za[i]])||S[za[i]]>='0'&&S[za[i]]<='9'||(unsigned char)S[za[i]]>=0x80||zl[i]>2&&al(S[za[i]])&&!iskw(S+za[i],zl[i])&&(hsym(S+za[i],zl[i])||find(S+za[i],zl[i]));}
static int zend(int i){return i<0||i>=zn||zq(i,",")||zq(i,"&")||zq(i,"#")||zq(i,"}")||zq(i,"{")||zq(i,"`")||zq(i,"~")||zq(i,"(")||zq(i,")")||zq(i,"[")||zq(i,"]");}
static int ztight(int i){                        // i는 = 자리. x = 2, y = f(x) 꼴이면 1
  int a=i-1;if(a<0||!zone(a)||zl[a]!=1||!al(S[za[a]])||!zend(a-1))return 0;
  int b=i+1;if(zq(b,"-"))b++;if(b>=zn||!zone(b))return 0;if(zend(b+1))return 1;
  if(zl[b]!=1||!al(S[za[b]]))return 0;b++;if(zq(b,"LEFT"))b++;if(!zq(b,"(")||!zone(b+1))return 0;b+=2;if(zq(b,"RIGHT"))b++;return zq(b,")")&&zend(b+1);}
static int zcall(int i){return i+1<zn&&zl[i]==1&&al(S[za[i]])&&(S[za[i]]>='f'&&S[za[i]]<='h'||S[za[i]]>='F'&&S[za[i]]<='H')&&(zm[i+1]==1&&S[za[i+1]]=='('||zq(i+1,"LEFT")&&zq(i+2,"("));}   // f(x) 꼴의 시작
static int kice(int len){                      // S를 읽어 O에 쓴다. 길이를 돌려준다
  static const char*const REL[]={"=","<",">","<=",">=","!=","==","leq","geq","LEQ","GEQ","neq","equiv","approx","sim","in","notin","subset","SUBSET",0},*const ARR[]={"->","rarrow","RARROW","<-","larrow","<->",0},
   *const FN[]={"sin","cos","tan","cot","sec","csc","ln","log","exp",0},*const BIG[]={"sum","int","lim","prod","oint","dint","tint","Lim","UNDEROVER","XARROW","smallsum",0},
   *const DECO[]={"bar","vec","dyad","hat","tilde","dot","ddot","acute","grave","check","breve","arch","overline","underline","under","widehat","widetilde","sqrt","root","of","box","over","atop","binom","matrix","pmatrix","bmatrix","dmatrix","vmatrix","cases","pile","lpile","rpile","eqalign","overbrace","underbrace",0},
   *const TAB[]={"matrix","pmatrix","bmatrix","dmatrix","vmatrix","cases","pile","lpile","rpile","eqalign",0},*const OPS[]={"times","TIMES","div","DIVIDE","cdot","CDOT","cdots","CDOTS","cap","CAP","cup","CUP","SMALLINTER","SMALLUNION",0},*const SWI[]={"rm","it","bold",0};
  zlex(len);on=0;
  {static int st[ZD];int n=0;                   // 같은 칸 안에서 짝이 맞는 괄호를 찾는다
    for(int i=0;i<zn;i++){int lr=i>0&&(zq(i-1,"LEFT")||zq(i-1,"RIGHT")||zq(i-1,"left")||zq(i-1,"right"));
      if(zq(i,"{")&&!lr){if(n<ZD)st[n++]=-1;else return on=0,-1;}
      else if(zq(i,"}")&&!lr){while(n>0&&st[n-1]>=0)n--;if(n>0)n--;}
      else if(zq(i,"&")||zq(i,"#"))while(n>0&&st[n-1]>=0)n--;
      else if(!lr&&(zq(i,"(")||zq(i,"[")||zq(i,"lbrace"))){if(i>0&&zq(i-1,"'"))continue;if(n<ZD)st[n++]=i;else return on=0,-1;}
      else if(!lr&&(zq(i,")")||zq(i,"]")||zq(i,"rbrace"))){while(n>0&&st[n-1]>=ZT)n--;if(n>0&&st[n-1]>=0){zm[st[--n]]=1;zm[i]=2;}}
      else if(!lr&&zq(i,"|")){                  // 절댓값: 여닫는 짝이 분명할 때만 LEFT | RIGHT |
        int k=i-1,open=k<0||zq(k,"{")||zq(k,"(")||zq(k,"[")||zq(k,"|")||zq(k,"&")||zq(k,"#")||zq(k,",")||zq(k,"+")||zq(k,"-")||zq(k,"times")||zin(k,REL),later=0,d=0;
        for(int q=i+1;q<zn;q++){if(zq(q,"{")||zq(q,"("))d++;else if(zq(q,"}")||zq(q,")")){if(--d<0)break;}else if(!d&&(zq(q,"&")||zq(q,"#")))break;else if(!d&&zq(q,"|")&&!zq(q-1,"LEFT")&&!zq(q-1,"RIGHT"))later++;}
        if(n>0&&st[n-1]>=ZT&&!open){int o=st[--n]-ZT;if(o+1<i){zm[o]=1;zm[i]=2;}}
        else if((open?later>0:later%2)&&n<ZD)st[n++]=i+ZT;}}}
  static struct{int scr,base,up,deco,rm,tab,cas,call;}G[ZD];int g=0,p=Z_START,rm=0,seenint=0,deco=0,tab=0,scr=0,cas=0,bigint=0,eq=0,limp=0;G[0].scr=0;
  for(int i=0;i<zn;i++){
    int c=Z_ETC;char f=S[za[i]];
    int left=(zq(i,"LEFT")||zq(i,"left"))&&i+1<zn,right=(zq(i,"RIGHT")||zq(i,"right"))&&i+1<zn;
    if(zin(i,SWI)){if(zq(i,"rm"))rm=1;else if(zq(i,"it"))rm=0;oc(' ');for(int k=0;k<zl[i];k++)oc(S[za[i]+k]);oc(' ');continue;}
    if(zq(i,"^")||zq(i,"_")){                   // 첨자: 큰 기호의 첨자를 빼고 앞에 빈칸 하나
      int up=f=='^',base=p,call=i>0&&zl[i-1]==1&&S[za[i-1]]>='f'&&S[za[i-1]]<='h';oc(' ');oc(f);
      if(i+1<zn&&zq(i+1,"{")){i++;oc('{');if(g+1>=ZD)return on=0,-1;g++;G[g].scr=scr;G[g].base=base;G[g].up=up;G[g].call=call;G[g].deco=0;G[g].rm=rm;G[g].tab=tab;G[g].cas=cas;scr=1;tab=cas=0;
        if(base!=Z_BIG&&base!=Z_EMPTY&&base!=Z_START&&i+1<zn&&!zq(i+1,"{")&&!zq(i+1,"}")&&!zq(i+1,"`")&&!zq(i+1,"~"))zs("` ");
        else if(zscript&&base==Z_BIG&&!up&&bigint&&i+1<zn&&!zq(i+1,"}"))zs("` ` ` ");p=Z_START;}   // 적분 아래끝을 0.3em쯤 오른쪽으로
      continue;}
    if(zq(i,"{")&&!(i>0&&(zq(i-1,"LEFT")||zq(i-1,"RIGHT")))){
      if(g+1>=ZD)return on=0,-1;g++;G[g].scr=scr;G[g].base=-1;G[g].up=0;G[g].deco=deco;G[g].rm=rm;G[g].tab=tab;G[g].cas=cas;
      if(limp&&!scr&&p==Z_BIG)limp=0;              // lim 뒤의 분수는 붙여 쓴다
      if(p==Z_COMMA&&!scr)zs("` ` ");else if(!scr&&(p==Z_REL||p==Z_PM||p==Z_ETC&&zin(i-1,OPS))&&i+2<zn&&zq(i+1,"}")&&(zq(i+2,"_")||zq(i+2,"^")))zs("` ");   // = {} _{6} C 의 첨자가 =에 붙지 않게
      oc('{');tab=deco==2;deco=0;eq=0;G[g].base=-2-p;p=Z_START;
      cas=0;if(!scr&&i>0&&zq(i-1,"cases")){int d=0;for(int q=i+1;q<zn;q++){if(zq(q,"{"))d++;else if(zq(q,"}")){if(--d<0)break;}else if(!d&&zq(q,"&"))cas=1;}}   // 조건이 있는 구간별 함수
      if(cas)zs("` ` ` ` ");continue;}
    if(zq(i,"}")){oc('}');oc(' ');if(!g)continue;int b=G[g].base,empty=i>0&&zq(i-1,"{");
      if(b>=0)p=b==Z_BIG?Z_BIG:b==Z_EMPTY||b==Z_START?Z_EMPTY:b==Z_FN?G[g].up?Z_FNSUP:Z_FNSUB:G[g].up&&G[g].call?Z_FSUP:Z_SCR;
      else if(G[g].deco)p=Z_STRUCT;else if(empty)p=Z_EMPTY;
      scr=G[g].scr;rm=G[g].rm;tab=G[g].tab;cas=G[g].cas;g--;continue;}
    if(zin(i,REL))c=Z_REL;else if(zin(i,ARR))c=Z_ARR;else if(zq(i,":"))c=Z_COL;else if(zq(i,"+")||zq(i,"-")||zq(i,"+-")||zq(i,"-+"))c=Z_PM;
    else if(zq(i,","))c=Z_COMMA;else if(zq(i,"`")||zq(i,"~"))c=Z_SP;else if(zq(i,"'")||zq(i,"prime"))c=Z_PRIME;
    else if(zq(i,"&")||zq(i,"#"))c=Z_START;else if(left)c=Z_OPEN;else if(right)c=S[za[i+1]]=='|'?Z_BARR:Z_CLOSE;
    else if(zm[i]==1)c=Z_OPEN;else if(zm[i]==2)c=f=='|'?Z_BARR:Z_CLOSE;
    else if(f>='0'&&f<='9')c=Z_NUM;else if(zin(i,FN))c=Z_FN;else if(zin(i,BIG)){c=Z_BIG;bigint=zq(i,"int")||zq(i,"oint")||zq(i,"dint")||zq(i,"tint");if(bigint)seenint=1;}
    else if(zin(i,OPS))c=Z_ETC;else if(zin(i,DECO)){c=Z_ETC;deco=zin(i,TAB)?2:1;}else if(al(f)||f=='"'||(unsigned char)f>=0x80)c=Z_LET;
    if(limp&&!scr&&p==Z_BIG&&c!=Z_SP){zs("` ");limp=0;}      // lim 뒤는 한 칸 띄운다
    if(zq(i,"lim"))limp=1;
    const char*sp="",*sw=rm?"rm ":"it ";int s2=0;
    if(!scr){
      int fg=i>0&&(zq(i-1,"F")||zq(i-1,"G"));
      if(eq){eq=0;                               // 넓게 쓴 = 의 뒤
        if(c==Z_PM)sp="` ",s2=1;else if(c==Z_LET||c==Z_NUM||c==Z_FN||zq(i,"cases"))sp="` ";}
      else if(c==Z_PM&&p==Z_REL)s2=1;
      else if(p==Z_REL&&zq(i,"cases"))sp="` ";
      else if(c==Z_OPEN&&f!='|'&&!(left&&S[za[i+1]]=='|')&&!(left&&S[za[i+1]]=='{')&&f!='l'){if(fg)sp="` ` ";else if(p==Z_LET||p==Z_NUM||p==Z_FSUP||p==Z_FN&&!zq(i-1,"ln"))sp="` ";}
      else if(zq(i,"=")&&(p==Z_CLOSE||p==Z_STRUCT||p==Z_BARR||p==Z_SCR||p==Z_FSUP||p==Z_LET||p==Z_NUM)){if(!ztight(i)){sp="` ` ";s2=1;}}
      else if(c==Z_REL&&(p==Z_CLOSE||p==Z_STRUCT||p==Z_BARR))sp="` ",s2=1;
      else if((p==Z_CLOSE||p==Z_STRUCT||p==Z_BARR)&&(zq(i,"times")||zq(i,"TIMES")))sp="` ",s2=1;
      else if(zq(i,"+")&&(p==Z_LET||p==Z_NUM||p==Z_CLOSE))sp="` ";
      else if(c==Z_PM&&(p==Z_CLOSE||p==Z_STRUCT))sp="` ",s2=1;
      else if(c==Z_COMMA&&p!=Z_SP)sp="` ";else if(p==Z_COMMA&&c!=Z_SP&&c!=Z_START)sp="` ` ";
      else if((p==Z_FN||p==Z_FNSUP||p==Z_FNSUB)&&(c==Z_LET||c==Z_NUM))sp="` ";else if(c==Z_FN&&(p==Z_NUM||p==Z_LET&&zl[i-1]>1))sp="` ";
      else if(p==Z_NUM&&zcall(i))sp="` ";
      else if(c==Z_COL&&(p==Z_STRUCT||p==Z_CLOSE))sp="` ` ",s2=1;else if(c==Z_PRIME&&p==Z_LET)sp="` ";
      else if(c==Z_LET&&seenint&&zq(i,"d")&&(p==Z_CLOSE||p==Z_LET||p==Z_STRUCT||p==Z_SCR)&&i+1<zn&&al(S[za[i+1]]))sp="` ";
    }
    if(c==Z_ARR&&p!=Z_SP)sp="` ";if(p==Z_ARR&&c!=Z_SP)sp="` ";
    if(cas&&c==Z_START){zs(f=='&'?"` ` ` ` ` ` ` ` & ":"# # ` ` ` ` ");p=c;continue;}
    zs(sp);if(s2)zs(sw);
    if(zm[i]==1)zs("LEFT ");else if(zm[i]==2)zs("RIGHT ");
    if(zm[i]&&zl[i]==6)oc(f=='l'?'{':'}');else for(int k=0;k<zl[i];k++)oc(S[za[i]+k]);
    oc(' ');
    if(left||right){i++;for(int k=0;k<zl[i];k++)oc(S[za[i]+k]);oc(' ');}
    eq=zq(i,"=")&&!scr&&!ztight(i);p=c==Z_OPEN&&(f=='|'||left&&S[za[i]]=='|')?Z_START:c;}
  O[on]=0;return on;}
// 한/글은 theta 바로 뒤의 cos를 기울임 글자로 읽는다. 붙여 넣을 스크립트에는 사이에 { }를 넣어 막는다
static int zfix(int len){
  static const char*const F[]={"sin","cos","tan","cot","sec","csc","ln","log","exp","lim","det","max","min","arg","sinh","cosh","tanh",0};
  zlex(len);on=0;int at=0;for(int i=1;i<zn;i++)if(zin(i,F)&&zl[i-1]>1&&al(S[za[i-1]])&&!zin(i-1,F)&&!iskw(S+za[i-1],zl[i-1])){for(;at<za[i];at++)oc(S[at]);zs("{} ");}
  for(;at<len;at++)oc(S[at]);O[on]=0;return on;}
