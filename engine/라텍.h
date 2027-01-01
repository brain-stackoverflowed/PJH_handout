// LaTeX 수식 -> 한/글 스크립트. X에서 읽어 E에 쓴다.
static char X[60000],E[60000];static int xl,xp,en,lerr,ldep,gst;
static void e1(char c){if(en<(int)sizeof E-2)E[en++]=c;else lerr=1;}
static void es(const char*s){while(*s)e1(*s++);}
static void eu(int u){if(u<0x80)e1(u);else if(u<0x800){e1(0xc0|u>>6);e1(0x80|(u&63));}else if(u<0x10000){e1(0xe0|u>>12);e1(0x80|(u>>6&63));e1(0x80|(u&63));}else{e1(0xf0|u>>18);e1(0x80|(u>>12&63));e1(0x80|(u>>6&63));e1(0x80|(u&63));}}
static int leq(const char*a,const char*b){while(*a&&*a==*b){a++;b++;}return*a==*b;}
static void ws(void){for(;;){while(xp<xl&&(X[xp]==' '||X[xp]=='\n'||X[xp]=='\t'||X[xp]=='\r'))xp++;if(xp<xl&&X[xp]=='%'){while(xp<xl&&X[xp]!='\n')xp++;continue;}return;}}
static int cmd(char*b){int n=0;if(xp>=xl||X[xp]!='\\')return 0;int p=xp+1;if(p>=xl)return 0;if(!al(X[p])){b[n++]=X[p++];while(p<xl&&n<5&&(X[p]&0xc0)==0x80)b[n++]=X[p++];b[n]=0;xp=p;return 1;}while(p<xl&&al(X[p])&&n<38)b[n++]=X[p++];b[n]=0;if(p<xl&&X[p]=='*'&&(leq(b,"operatorname")||leq(b,"hspace")))b[n++]=X[p++],b[n]=0;xp=p;return 1;}
static int peekc(const char*s){int q=xp;char b[40];ws();int r=cmd(b)&&leq(b,s);xp=q;return r;}
static void lconv(int stop);
static void raw(char*o,int n){int k=0;ws();if(xp<xl&&X[xp]=='{'){xp++;int d=1;while(xp<xl){if(X[xp]=='{')d++;if(X[xp]=='}'&&--d==0){xp++;break;}if(k<n-1)o[k++]=X[xp];xp++;}}else if(xp<xl){o[k++]=X[xp++];while(xp<xl&&(X[xp]&0xc0)==0x80&&k<n-1)o[k++]=X[xp++];}while(k&&0)k--;o[k]=0;if(k==n-1){int q=k;while(q&&(o[q-1]&0xc0)==0x80)q--;if(q&&(o[q-1]&0x80))o[q-1]=0;}}
static void one(void);
static void larg(void){ws();e1('{');if(xp<xl&&X[xp]=='{'){xp++;lconv('}');if(xp<xl)xp++;}else if(xp<xl&&dg(X[xp]))e1(X[xp++]);else if(xp<xl)one();e1('}');e1(' ');}   // 중괄호가 없으면 숫자는 한 자리만
static int lopt(void){ws();if(xp<xl&&X[xp]=='['){xp++;e1('{');lconv(']');if(xp<xl)xp++;e1('}');e1(' ');return 1;}return 0;}
static int uname(const char*n){int a=0,b=NLTX-1;while(a<=b){int m=(a+b)/2;const char*p=LTX[m].n,*q=n;while(*p&&*p==*q){p++;q++;}int d=(unsigned char)*q-(unsigned char)*p;if(!d)return LTX[m].u;if(d<0)b=m-1;else a=m+1;}return 0;}
static int styled(int c,int st){   // 글자꼴: 0 칠판 1 필기 2 프락투르 3 산세리프 4 타자 5 굵은 필기 6 굵은 프락투르
  static const int B[]={0x1d538,0x1d49c,0x1d504,0x1d5a0,0x1d670,0x1d4d0,0x1d56c};
  static const int HB[][2]={{'C',0x2102},{'H',0x210d},{'N',0x2115},{'P',0x2119},{'Q',0x211a},{'R',0x211d},{'Z',0x2124},{0,0}};
  static const int HS[][2]={{'B',0x212c},{'E',0x2130},{'F',0x2131},{'H',0x210b},{'I',0x2110},{'L',0x2112},{'M',0x2133},{'R',0x211b},{'e',0x212f},{'g',0x210a},{'o',0x2134},{0,0}};
  static const int HF[][2]={{'C',0x212d},{'H',0x210c},{'I',0x2111},{'R',0x211c},{'Z',0x2128},{0,0}};
  const int(*h)[2]=st==0?HB:st==1?HS:st==2?HF:0;if(h)for(int i=0;h[i][0];i++)if(h[i][0]==c)return h[i][1];
  if(c>='A'&&c<='Z')return B[st]+c-'A';if(c>='a'&&c<='z')return B[st]+26+c-'a';
  if(dg(c)&&(st==0||st==3||st==4))return(st==0?0x1d7d8:st==3?0x1d7e2:0x1d7f6)+c-'0';return c;}
static void ldelim(void){ws();char b[40];if(xp>=xl)return;
  if(X[xp]=='\\'){cmd(b);const char*o=leq(b,"{")||leq(b,"lbrace")?"{":leq(b,"}")||leq(b,"rbrace")?"}":leq(b,"|")||leq(b,"Vert")||leq(b,"lVert")||leq(b,"rVert")||leq(b,"|")?"||":leq(b,"vert")||leq(b,"lvert")||leq(b,"rvert")?"|":leq(b,"langle")?"<":leq(b,"rangle")?">":leq(b,"lfloor")||leq(b,"rfloor")||leq(b,"lceil")||leq(b,"rceil")?b:0;
    e1(' ');if(o)es(o);else{int u=leq(b,"backslash")?0x5c:uname(b);if(u)eu(u);else e1('.');}e1(' ');return;}
  int u;xp+=u8(X+xp,&u);e1(' ');eu(u);e1(' ');}
static int isenv(const char*e,const char*n){int i=0;while(n[i]&&n[i]==e[i])i++;return!n[i]&&(!e[i]||(e[i]=='*'&&!e[i+1]));}
static void lenv(void){char v[40];raw(v,40);const char*cl="} ";
  if(isenv(v,"matrix")||isenv(v,"smallmatrix"))es(" matrix {");
  else if(isenv(v,"pmatrix"))es(" LEFT ( matrix {"),cl="} RIGHT ) ";
  else if(isenv(v,"bmatrix"))es(" LEFT [ matrix {"),cl="} RIGHT ] ";
  else if(isenv(v,"Bmatrix"))es(" LEFT { matrix {"),cl="} RIGHT } ";
  else if(isenv(v,"vmatrix"))es(" LEFT | matrix {"),cl="} RIGHT | ";
  else if(isenv(v,"Vmatrix"))es(" LEFT || matrix {"),cl="} RIGHT || ";
  else if(isenv(v,"cases")||isenv(v,"dcases"))es(" cases {");
  else if(isenv(v,"rcases"))es(" LEFT . lpile {"),cl="} RIGHT } ";
  else if(isenv(v,"array")||isenv(v,"tabular")||isenv(v,"subarray")){char f[60];ws();if(xp<xl&&X[xp]=='[')while(xp<xl&&X[xp++]!=']');raw(f,60);int c=0,a=0;for(int i=0;f[i];i++){if(al(f[i]))c++;if(f[i]=='|'&&c)a=c;}int all='c';for(int i=0;f[i];i++)if(al(f[i])){all=f[i];break;}
    int bar=0;for(int i=0;f[i];i++)if(f[i]=='|'&&i&&f[i+1])bar=a;if(bar){es(" augment ");e1('0'+bar%10);}es(all=='l'?" lmatrix {":all=='r'?" rmatrix {":" matrix {");}
  else if(isenv(v,"gather")||isenv(v,"gathered")||isenv(v,"multline")||isenv(v,"equation")||isenv(v,"displaymath")||isenv(v,"math"))es(isenv(v,"gather")||isenv(v,"gathered")||isenv(v,"multline")?" pile {":" {");
  else {if(isenv(v,"alignat")||isenv(v,"alignedat")){char f[8];raw(f,8);}es(" eqalign {");}
  lconv('E');char b[40];ws();int q=xp;if(cmd(b)&&leq(b,"end"))raw(v,40);else xp=q;es(cl);}
static void textout(const char*pre,const char*post){char t[2000];raw(t,2000);es(pre);es("\"");for(int i=0;t[i];i++){if(t[i]=='"'||t[i]=='$')continue;if(t[i]=='\\'&&t[i+1]&&!al(t[i+1])){if(t[i+1]==','||t[i+1]==';'||t[i+1]==':'||t[i+1]==' ')t[i+1]=' ';continue;}if(t[i]=='~'){e1(' ');continue;}e1(t[i]);}es("\"");es(post);}
static void lstyle(int st){ws();char t[600];raw(t,600);e1('{');for(int i=0;t[i];){int u;i+=u8(t+i,&u);if(u=='\\'){int s0=xp,l0=xl;char keep[2]={0,0};(void)s0;(void)l0;(void)keep;char nm[40];int k=0;while(al(t[i])&&k<38)nm[k++]=t[i++];nm[k]=0;int w=uname(nm);e1(' ');if(w)eu(w);continue;}e1(' ');if(u<128&&(al(u)||dg(u)))eu(styled(u,st));else eu(u);}es(" } ");}
static int lcmd(const char*b){
  static const char*const F[]={"arcsin","arccos","arctan","sinh","cosh","tanh","coth","sin","cos","tan","cot","sec","csc","log","ln","lg","exp","dim","arg","ker","hom",0};
  static const char*const M[][2]={{"bar","bar"},{"vec","vec"},{"hat","hat"},{"tilde","tilde"},{"dot","dot"},{"ddot","ddot"},{"acute","acute"},{"grave","grave"},{"check","check"},{"breve","breve"},{"overline","overline"},{"underline","underline"},{"widehat","widehat"},{"widetilde","widetilde"},{"wideparen","arch"},{"overarc","arch"},{"overparen","arch"},{"underparen","uarch"},{"overrightarrow","vec"},{"overleftarrow","lvec"},{"overleftrightarrow","dyad"},{"boxed","box"},{"fbox","box"},{"cancel","cancel"},{"bcancel","bcancel"},{"xcancel","xcancel"},{"phantom","phantom"},{"hphantom","hphantom"},{"vphantom","vphantom"},{"mathring","mathring"},{"overbracket","overbracket"},{"underbracket","underbracket"},{"sqrt",0},{0,0}};
  static const char*const SP[][2]={{",","`"},{":","`"},{">","`"},{";","`"},{" ","~"},{"!",""},{"quad","~~"},{"qquad","~~~~"},{"enspace","~"},{"enskip","~"},{"thinspace","`"},{"medspace","`"},{"thickspace","`"},{"negthinspace",""},{"displaystyle",""},{"textstyle",""},{"scriptstyle",""},{"scriptscriptstyle",""},{"limits",""},{"nolimits",""},{"nonumber",""},{"notag",""},{"hline",""},{"allowbreak",""},{"middle"," "},{"mathstrut",""},{"strut",""},{"/",""},{"bmod"," `{rm \"mod\" it}` "},{"smash",""},{"mathop",""},{"mathbin",""},{"mathrel",""},{"mathord",""},{"mathopen",""},{"mathclose",""},{"mathpunct",""},{"mathinner",""},{"left",0},{0,0}};
  for(int i=0;F[i];i++)if(leq(b,F[i])){e1(' ');es(b);e1(' ');return 1;}
  for(int i=0;SP[i][0];i++)if(leq(b,SP[i][0])&&SP[i][1]){es(SP[i][1]);e1(' ');return 1;}
  if(leq(b,"sqrt")){ws();if(xp<xl&&X[xp]=='['){es(" root ");lopt();es("of ");larg();}else{es(" sqrt ");larg();}return 1;}
  for(int i=0;M[i][0];i++)if(M[i][1]&&leq(b,M[i][0])){e1(' ');es(M[i][1]);e1(' ');larg();return 1;}
  if(leq(b,"frac")||leq(b,"dfrac")||leq(b,"tfrac")||leq(b,"cfrac")||leq(b,"sfrac")||leq(b,"nicefrac")){if(leq(b,"cfrac")){int q=en;if(lopt())en=q;}int sl2=leq(b,"sfrac")||leq(b,"nicefrac");if(!sl2)e1('{');larg();es(sl2?" / ":"over ");larg();if(!sl2)es("} ");return 1;}
  if(leq(b,"ce")||leq(b,"pu")){char f[1500];raw(f,1500);es(" {rm ");int pl=0;for(int i=0;f[i];){char c=f[i];
      if(al(c)||c==')'||c==']'){e1('"');while(al(f[i]))e1(f[i++]);if(!al(c))e1(f[i++]);es("\" ");pl=1;continue;}
      if(dg(c)){if(pl){es("_{");while(dg(f[i]))e1(f[i++]);es("} ");}else{while(dg(f[i])||f[i]=='.')e1(f[i++]);e1('`');}continue;}
      if(c=='^'){es("^{");i++;if(f[i]=='{'){i++;while(f[i]&&f[i]!='}'){if(f[i]=='-')es("-");else e1(f[i]);i++;}if(f[i])i++;}else while(f[i]&&f[i]!=' '){e1(f[i++]);}es("} ");continue;}
      if(c=='_'&&f[i+1]=='{'){es("_{");i+=2;while(f[i]&&f[i]!='}')e1(f[i++]);if(f[i])i++;es("} ");continue;}
      if(c=='<'&&f[i+1]=='='&&f[i+2]=='>'){es(" ⇌ ");i+=3;pl=0;continue;}if(c=='<'&&f[i+1]=='-'&&f[i+2]=='>'){es(" ↔ ");i+=3;pl=0;continue;}
      if(c=='-'&&f[i+1]=='>'){i+=2;pl=0;if(f[i]=='['){es(" XARROW → {\"");i++;while(f[i]&&f[i]!=']')e1(f[i++]);if(f[i])i++;es("\"} {} ");}else es(" → ");continue;}
      if((c=='+'||c=='-')&&pl&&(f[i+1]==0||f[i+1]==' ')&&i&&f[i-1]!=' '){es("^{");e1(c);es("} ");i++;continue;}
      if(c==' '){pl=0;i++;continue;}if(c&0x80){e1(' ');do e1(f[i++]);while((f[i]&0xc0)==0x80);continue;}e1(' ');e1(c=='='?'=':c);e1(' ');if(c!='(')pl=0;i++;}
    es(" it} ");return 1;}
  if(leq(b,"binom")||leq(b,"dbinom")||leq(b,"tbinom")){es(" binom ");larg();larg();return 1;}
  if(leq(b,"lim")||leq(b,"limsup")||leq(b,"liminf")){e1(' ');es(b);e1(' ');return 1;}
  if(leq(b,"sup")||leq(b,"inf")||leq(b,"max")||leq(b,"min")||leq(b,"det")||leq(b,"gcd")||leq(b,"Pr")||leq(b,"injlim")||leq(b,"projlim")){es(" UNDEROVER {rm \"");es(b);es("\" it} ");return 1;}
  if(leq(b,"deg")||leq(b,"tr")||leq(b,"rank")||leq(b,"sgn")||leq(b,"Tr")||leq(b,"diag")||leq(b,"sech")||leq(b,"csch")||leq(b,"Var")||leq(b,"Cov")||leq(b,"grad")||leq(b,"curl")||leq(b,"argmax")||leq(b,"argmin")){int o=b[0]=='a';es(o?" UNDEROVER {rm \"":" {rm \"");es(b);es("\" it} ");return 1;}
  if(leq(b,"operatorname*")){textout(" UNDEROVER {rm "," it} ");return 1;}
  if(leq(b,"operatorname")||leq(b,"mathrm")||leq(b,"text")||leq(b,"textrm")||leq(b,"textup")||leq(b,"mbox")||leq(b,"hbox")||leq(b,"textnormal")||leq(b,"mathsf")*0){
    if(leq(b,"mathrm")){es(" {rm ");larg();es(" it} ");return 1;}textout(" {rm "," it} ");return 1;}
  if(leq(b,"textit")||leq(b,"mathit")){larg();return 1;}
  if(leq(b,"textbf")){textout(" {rm bold "," it} ");return 1;}
  if(leq(b,"mathbf")){es(" {rm bold ");larg();es(" it} ");return 1;}
  if(leq(b,"boldsymbol")||leq(b,"bm")||leq(b,"pmb")||leq(b,"mathbfit")){es(" {bold ");larg();es(" it} ");return 1;}
  {static const char*const S[]={"mathbb","mathcal","mathfrak","mathsf","mathtt",0};for(int i=0;S[i];i++)if(leq(b,S[i])){lstyle(i);return 1;}if(leq(b,"mathscr")){lstyle(1);return 1;}if(leq(b,"Bbb")){lstyle(0);return 1;}if(leq(b,"cal")){return 1;}}
  if(leq(b,"overset")||leq(b,"stackrel")||leq(b,"underset")){int u=leq(b,"underset");int q=en;larg();char t[3000];int n=0;for(int i=q;i<en&&n<2999;i++)t[n++]=E[i];t[n]=0;en=q;es(" UNDEROVER ");larg();es(u?"_":"^");es(t);return 1;}
  if(b[0]=='x'){static const char*const A[][2]={{"xrightarrow","→"},{"xleftarrow","←"},{"xleftrightarrow","↔"},{"xRightarrow","⇒"},{"xLeftarrow","⇐"},{"xLeftrightarrow","⇔"},{"xmapsto","↦"},{"xhookrightarrow","↪"},{"xhookleftarrow","↩"},{"xrightleftharpoons","⇌"},{"xlongequal","="},{"xleftrightharpoons","⇋"},{0,0}};
    for(int i=0;A[i][0];i++)if(leq(b,A[i][0])){int q=en;int h=lopt();char t[3000];int n=0;for(int k=q;k<en&&n<2999;k++)t[n++]=E[k];t[n]=0;en=q;es(" XARROW ");es(A[i][1]);e1(' ');larg();es(h?t:"{} ");return 1;}}
  if(leq(b,"overbrace")||leq(b,"underbrace")){int o=b[0]=='o';int q=en;larg();char t[4000];int n=0;for(int k=q;k<en&&n<3999;k++)t[n++]=E[k];t[n]=0;en=q;ws();int has=xp<xl&&X[xp]==(o?'^':'_');if(has)xp++;
    if(o){es(" overbrace ");es(t);if(has)larg();else es("{} ");}else{es(" underbrace ");if(has)larg();else es("{} ");es(t);}return 1;}
  if(leq(b,"not")){ws();if(xp<xl&&X[xp]=='='){xp++;es(" ≠ ");return 1;}int q=xp;char c[40];if(cmd(c)){int u=uname(c);static const int NG[][2]={{0x2208,0x2209},{0x220b,0x220c},{0x2282,0x2284},{0x2283,0x2285},{0x2286,0x2288},{0x2287,0x2289},{0x2261,0x2262},{0x223c,0x2241},{0x2248,0x2249},{0x2245,0x2247},{0x2203,0x2204},{0x2225,0x2226},{0x2264,0x2270},{0x2265,0x2271},{0x2192,0x219b},{0x2190,0x219a},{0x21d2,0x21cf},{0x22a2,0x22ac},{0x22a8,0x22ad},{0,0}};for(int i=0;NG[i][0];i++)if(NG[i][0]==u){e1(' ');eu(NG[i][1]);e1(' ');return 1;}xp=q;}es(" not {");one();es("} ");return 1;}
  if(leq(b,"pmod")||leq(b,"pod")){es(" ~~ ( ");if(b[1]=='m')es("{rm \"mod\" it} ~ ");larg();es(") ");return 1;}
  if(leq(b,"mod")){es(" ~~ {rm \"mod\" it} ~ ");return 1;}
  if(leq(b,"color")){char t[60];raw(t,60);return 1;}
  if(leq(b,"textcolor")||leq(b,"colorbox")){char t[60];raw(t,60);larg();return 1;}
  if(leq(b,"tag")||leq(b,"label")||leq(b,"hspace")||leq(b,"hspace*")||leq(b,"vspace")||leq(b,"mspace")||leq(b,"kern")||leq(b,"mkern")){char t[200];if(leq(b,"kern")||leq(b,"mkern")){ws();while(xp<xl&&(dg(X[xp])||X[xp]=='-'||X[xp]=='.'))xp++;if(xp+1<xl)xp+=2;return 1;}raw(t,200);if(leq(b,"tag")){es(" ~~~~ {rm \"(");es(t);es(")\" it} ");}else if(b[0]=='h'||b[0]=='m')es("~ ");return 1;}
  {static const char*const Z[]={"big","Big","bigg","Bigg",0};for(int i=0;Z[i];i++){int n=sl(Z[i]);if(eqn(b,Z[i],n>0?n:0)||1){int ok=1;for(int k=0;k<n;k++)if(b[k]!=Z[i][k]){ok=0;break;}if(ok&&(!b[n]||(!b[n+1]&&(b[n]=='l'||b[n]=='r'||b[n]=='m')))){es(b[n]=='l'?" DSIZEL ":b[n]=='r'?" DSIZER ":" DSIZE ");e1('1'+i);ldelim();return 1;}}}}
  if(leq(b,"substack")){es(" pile ");larg();return 1;}
  if(leq(b,"lbrace")||leq(b,"{")){es(" lbrace ");return 1;}if(leq(b,"rbrace")||leq(b,"}")){es(" rbrace ");return 1;}
  if(leq(b,"|")||leq(b,"Vert")||leq(b,"lVert")||leq(b,"rVert")){es(" || ");return 1;}
  if(leq(b,"lfloor")||leq(b,"rfloor")||leq(b,"lceil")||leq(b,"rceil")||leq(b,"langle")||leq(b,"rangle")){e1(' ');es(b);e1(' ');return 1;}
  if(leq(b,"&")){es(" \"&\" ");return 1;}if(leq(b,"#")||leq(b,"$")||leq(b,"%")||leq(b,"_")){es(" \"");es(b);es("\" ");return 1;}
  if(leq(b,"backslash")){es(" \"\\\" ");return 1;}
  int u=uname(b);if(u){e1(' ');eu(u);e1(' ');return 1;}
  return 0;}
static void one(void){            // 토큰 하나
  ws();if(xp>=xl)return;char b[40];char c=X[xp];
  if(++ldep>150){xp=xl;ldep--;lerr=1;return;}
  if(c=='{'){e1('{');xp++;lconv('}');if(xp<xl)xp++;es("} ");}
  else if(c=='\\'){cmd(b);
    if(leq(b,"\\")||leq(b,"cr")||leq(b,"newline")){ws();if(xp<xl&&X[xp]=='['){while(xp<xl&&X[xp]!=']')xp++;xp++;}es(" # ");}
    else if(leq(b,"begin"))lenv();
    else if(leq(b,"left")){es(" LEFT ");ldelim();lconv('R');int q=xp;if(cmd(b)&&leq(b,"right")){es(" RIGHT ");ldelim();}else{xp=q;es(" RIGHT . ");}}
    else if(leq(b,"right")){ldelim();}
    else if(!lcmd(b)){es(" {rm \"\\");es(b);es("\" it} ");lerr=1;}}
  else if(c=='^'||c=='_'){xp++;e1(c);larg();}
  else if(c=='\''){while(xp<xl&&X[xp]=='\''){e1('\'');xp++;}}
  else if(c=='&'){es(" & ");xp++;}
  else if(c=='~'){es("~");xp++;}
  else if(c=='#'||c=='`'||c=='"'||c=='}'||c=='$')xp++;
  else if(c=='-'){es(" - ");xp++;}
  else if(c=='<'||c=='>'||c=='+'||c=='='||c==':'||c=='!'){e1(' ');e1(c);e1(' ');xp++;}
  else if(dg(c)){while(xp<xl&&(dg(X[xp])||(X[xp]=='.'&&xp+1<xl&&dg(X[xp+1]))))e1(X[xp++]);e1(' ');}
  else{int u;xp+=u8(X+xp,&u);eu(u);e1(' ');}
  ldep--;}
static void lconv(int stop){char b[40];int g0=gst;gst=en;
  for(;;){ws();if(xp>=xl)break;if(stop=='}'&&X[xp]=='}')break;if(stop==']'&&X[xp]==']')break;
    if(X[xp]=='\\'){int q=xp;cmd(b);xp=q;if(stop=='R'&&leq(b,"right"))break;if(stop=='E'&&leq(b,"end"))break;
      if(leq(b,"over")||leq(b,"atop")||leq(b,"choose")){cmd(b);for(int i=en;i>gst;i--)E[i]=E[i-1];E[gst]='{';en++;es("} ");es(b);es(" {");int k=gst;lconv(stop);gst=k;es("} ");break;}}
    if(X[xp]=='}'&&stop!='}'){if(stop)break;xp++;continue;}
    int p=xp;one();if(xp==p)xp++;}
  gst=g0;}
static int latex(int n){for(int i=0;i<n;i++)X[i]=S[i];X[n]=0;xl=n;xp=en=lerr=ldep=0;
  int amp=0,br=0,env=0;for(int i=0;i+1<n;i++){if(X[i]=='\\'&&X[i+1]=='\\')br=1;if(X[i]=='&'&&(!i||X[i-1]!='\\'))amp=1;if(X[i]=='\\'&&X[i+1]=='b'&&X[i+2]=='e')env=1;}
  int wr=amp&&br&&!env;if(wr)es("eqalign {");lconv(0);if(wr)e1('}');E[en]=0;for(int i=0;i<=en;i++)S[i]=E[i];return en;}
