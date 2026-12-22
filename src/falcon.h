// Curved, bevelled vanes with a separate dark underside, machined edges and inlays.
void vane(V a,V b,V c,V N,float w,float h,int mat,int type=0,float shear=0){
 V u=unit(cross(N,c-a));N=unit(cross(c-a,u));
 auto point=[&](float l,float f,float z){
 float j=1-l;
 float size=(.48+.52*smooth(0,.29,l))*(1-.28*l-.71*powf(l,type==1?5:3.4));
 float depth=h*(.5+.5*smooth(0,.19,l))*(1-.88*l*l);
 return a*(j*j)+b*(2*l*j)+c*(l*l)+u*((f+shear*l)*w*size)+N*(z*depth);
 };
 auto top=[&](float l,float f){return point(l,f,1-abs(f+.15f)*.63f);};
 auto strip=[&](float x,float y,int m,float lo=0,float hi=1,float lift=0.f){
 grid(type==1?10:6,1,m,[&](float l,float f){return top(mix(lo,hi,l),mix(x,y,f))+N*lift;});};
 strip(-.93,-.15,mat);strip(-.15,.93,mat);
 for(float s:{-1.f,1.f}){
 if(type!=3)strip(.93*s,s,type==1?CHROME:ALLOY);
 grid(type==1?9:5,1,BLACK,[&](float l,float f){return mix(top(l,s),point(l,s*.91,-.38),f);});
 }
 grid(type==1?9:5,2,GUN,[&](float l,float f){return point(l,(2*f-1)*.91,abs(f-.5)*.45-.6);});
 if(type==1||type==2){
  strip(-.84,-.65,INK,.14,.91,.002);
  strip(-.82,-.682,type==1?STRIPE:BRASS,.17,.966,.003);
  strip(.62,.69,BRASS,.46,.94,.002);
  strip(.3,.45,GUN,.07,.37,.002);
  strip(-.1,.91,type==1?RED:GUN,.78,.812,.003);
  strip(-.1,.91,type==1?GOLD:BRASS,.821,.83,.003);
  for(int j=0;j<4;j++)strip(.03,.49,INK,.42+j*.038,.435+j*.038,.003);
  if(type==1)grid(8,1,STRIPE,[&](float l,float f){return point(.23+l*.64,.4+f*.13,-.61);});
 }
}
void optical(V o,V axis,float s){
 V U=unit(cross(Z,axis))*s,D=cross(axis,U)*s;
 auto at=[&](float d){return o+axis*d;};
 int n=shot==0?112:36;
 auto cap=[&](float h,float r,int m,float k=.012f){cyl(at(h-k),at(h),r,m,n);};
 auto tor=[&](float h,float R,float r,int m){ring(at(h),axis,R,r,m,n);};
 auto arc=[&](float h,float R,float r,int m,int cnt,float f,float turn){
 for(int j=0;j<cnt;j++)ring(at(h),axis,R,r,m,n/cnt,6,f/cnt,turn+float(j)/cnt);};
 cap(.001,.188,INK,.119);tor(.002,.176,.012,ALLOY);cap(.009,.166,BLACK);
 tor(.01,.155,.006,BRASS);cap(.017,.148,GUN);tor(.017,.14,.005,CHROME);
 cap(.021,.132,INK);arc(.021,.125,.004,RED,3,.9,.03);tor(.024,.109,.007,BRASS);
 cap(.027,.103,GLASS);tor(.028,.095,.002,LAMP);cap(.031,.084,INK);
 float rot=fast((t-.06)*1.55)*.35+smooth(.52,1.6,t)*.12+.035*t;
 float iris=.039+.033*(1-smooth(.08,.59,t))+.009*smooth(.72,1.5,t);
 if(shot==0){
 for(int j=0;j<72;j++){
  float a=tau*(j/72.f+rot*.48);V d=U*cosf(a)+D*sinf(a),q=unit(cross(d,axis))*.00155;
  float m0=j%6?.117:.113;
  quad(at(.026)+d*m0-q,at(.026)+d*.129-q,at(.026)+d*.129+q,at(.026)+d*m0+q,j%6?ALLOY:HOT);}
 for(int j=0;j<12;j++){
  float a=tau*j/12;V p=at(.015)+(U*cosf(a)+D*sinf(a))*.164;
  cyl(p,p+axis*.006,.007,CHROME,12);cyl(p+axis*.006,p+axis*.0066,.0045,INK,6);
  V f=at(.032);auto pol=[&](float ang,float r){float k=a+ang+rot*tau;return f+(U*cosf(k)+D*sinf(k))*r;};
  quad(pol(0,.084),pol(.505,.084),pol(1.16,iris),pol(.655,iris),j%2?GUN:ALLOY);
 }
 arc(.035,.08,.0026,EYE,4,.95,rot);arc(.036,.148,.0017,LAMP,6,.74,-rot);tor(.036,.106,.0016,CHROME);
 tor(.039,iris+.008,.001,EYE);
 }
 tor(.037,iris,.0046,EYE);cap(.039,iris-.003,GLASS,.003);tor(.041,iris*.74,.0016,RED);
 grid(16,n,GLASS,[&](float k,float j){
 float e=j*tau;return at(.041+.009*(1-k*k))+(cosf(e)*U+sinf(e)*D)*(.74f*iris*k);},true);
 cap(.051,.009,EYE,.002);tor(.047,.023,.00123,EYE);
 if(shot==0){
 for(int j=0;j<84;j++){
 float ang=tau*j/84+rot*2.8;V dir=cosf(ang)*U+sinf(ang)*D,perp=unit(cross(axis,dir))*.0004;
 V center=at(.0513);
 float f=.011+randf(j)*.006;
 quad(center+dir*f-perp,center+dir*f+perp,center+dir*.021+perp,center+dir*.021-perp,j%3==0?LAMP:BRASS);
 }
 arc(.052,.028,.00059,LAMP,9,.722,-rot);
 arc(.041,.062,.0014,INK,11,.68,rot);
 tor(.048,.068,.00084,BRASS);
 arc(.048,.072,.00163,HOT,7,.63,rot);
 arc(.043,.099,.00135,LED,3,.27,-rot*.85);
 }
}
void head(){
 loft({{-1.76,.163,.05,.08},{-1.64,.182,.203,.213},{-1.47,.185,.314,.303},{-1.23,.177,.355,.336},{-.94,.13,.33,.29},{-.61,.045,.282,.28},{-.37,.01,.21,.245}},BLACK);
 // hooked upper and lower bill
 loft({{-1.922,-.036,.005,.007},{-1.875,-.022,.058,.047},{-1.745,-.005,.128,.069},{-1.55,.032,.169,.09},{-1.36,.083,.13,.097}},ALLOY,-pi,pi,32,.72);
 loft({{-2.057,-.115,.001,.003},{-2.04,.012,.027,.085},{-2.014,.093,.067,.094},{-1.94,.155,.112,.118},{-1.82,.183,.161,.132},{-1.677,.196,.211,.149},{-1.56,.194,.19,.134}},BRASS,-pi,pi,48,.8);
 loft({{-2.055,-.12,.002,.004},{-2.054,.016,.037,.089},{-2.006,.101,.081,.109},{-1.947,.153,.12,.132},{-1.823,.188,.17,.136},{-1.752,.191,.187,.144}},GUN,-pi,pi,48,.78);
 loft({{-1.769,.226,.013,.098},{-1.684,.225,.172,.152},{-1.523,.205,.26,.258},{-1.333,.19,.335,.342},{-1.15,.178,.36,.369},{-.966,.173,.332,.324},{-.746,.151,.244,.231}},PEARL,-1.185,1.185,46,.84);
 loft({{-1.724,.245,.085,.135},{-1.522,.214,.264,.265},{-1.33,.197,.337,.355},{-1.121,.175,.368,.385},{-.92,.16,.34,.334},{-.625,.066,.255,.306},{-.438,.03,.152,.296}},WHITE,-.415,.415,12);
 for(float s:{-1.f,1.f}){
 V axis=unit(V(s*.841,-.535,.02)),o(s*.265,-1.461,.232);o+=axis*.057;eyePos=o+axis*.045;eyeAxis=axis;
 optical(o,axis,s);
 V np=V(s*.164,-1.83,.185),na=unit(V(s,-.25,.18));
 cyl(np,np+na*.017,.041,BRASS,20);cyl(np+na*.017,np+na*.021,.029,INK,20);
 V S=X*s;auto H=[&](V a,V b,V c,V n,float w,float h,int m,int type=0){vane(a*V(s,1,1),b*V(s,1,1),c*V(s,1,1),n*V(s,1,1),w,h,m,type);};
 H({.107,-1.767,.278},{.369,-1.408,.384},{.413,-.719,.469},{.68,0,.69},.084,.045,GUN);
 H({.121,-1.74,.294},{.383,-1.389,.431},{.394,-.659,.505},{.72,0,.68},.093,.049,WHITE);
 H({.209,-1.65,.349},{.409,-1.376,.493},{.406,-.768,.514},{.85,0,.35},.026,.014,BRASS);
 H({.228,-1.635,.091},{.39,-1.376,.041},{.386,-.75,.209},{.86,0,-.46},.086,.049,PEARL);
 H({.241,-1.614,.117},{.408,-1.344,.11},{.391,-.928,.284},{.97,0,-.14},.024,.011,BRASS);
 H({.15,-1.581,.015},{.31,-1.281,-.18},{.353,-.639,-.085},{.76,0,-.65},.09,.048,GUN,2);
 for(int j=0;j<6;j++){
 float a=.59+j*.41;
 auto p=[&](float x,float y,float z){return V(x*s*sinf(a),y,z+x*cosf(a));};
 V q=V(s*sinf(a),0,cosf(a));
 vane(p(.36,-1.25+.029*j,.176),p(.441,-.949,.147),p(.449,-.332+j*.01,.033),q,.107,.047,j==1?RED:(j<3?PEARL:ALLOY),2);
 vane(p(.352,-.936,.133),p(.499,-.612,.044),p(.548,-.075,-.004),q,.124,.058,j%2?GUN:BLACK);
 }
 for(int j=0;j<3;j++){
 V p(s*(.373+j*.006),-1.206+j*.07,.275+j*.012);
 cyl(p,p+S*.022,.021,CHROME,16);cyl(p+S*.022,p+S*.023,.011,INK,6);}
 }
 for(int j=-1;j<=1;j++)vane({j*.107f,-1.176,.503},{j*.151f,-.74,.491},{j*.176f,-.165,.38},Z,.081,.052,j==0?GUN:PEARL,2);
}
void body(){
 loft({{-1.125,.096,.243,.22},{-.832,.061,.369,.318},{-.522,.006,.506,.406},{-.157,-.042,.565,.472},{.253,-.055,.538,.426},{.78,-.073,.416,.323},{1.221,-.051,.27,.225},{1.58,-.053,.151,.133}},INK);
 for(int j=0;j<18;j++){
 float a=j*tau/18;
 V N=V(sinf(a),0,cosf(a));
 for(int k=0;k<3;k++){
  float y=-.775f+k*.53f,x=(k==0?.404f:(k==1?.542f:.477f)),r=(k?x+.017f:x+.259f),e=k==0?.65f:(k==1?.538f:.309f);
  auto p=[&](float w,float l,float z){return V(w*N.x,l,z+w*.84f*N.z);};
  vane(p(x,y,.045-k*.049),p(r,y+.37,-.052),p(e,y+1.03,-.119),N,.14-k*.011,.066,k?GUN:(j%2?ALLOY:PEARL),j%3==1?2:0);
 }}
 for(int j=-5;j<=5;j++){
 float a=j/5.f,fan=.72+.36*smooth(2,2.6,t)-.27*smooth(3.84,4.21,t)+.22*sinf(6*t);
 vane(V(.18*a,.747,-.035-.14*abs(a)),V(.455*a,1.862,-.114),V(a*.98*fan,3.07-.58*abs(a),-.16-.14*abs(a)+.16*sinf(t*5)),Z,.182,.065,j%2?BLACK:GUN,1);
 }
 for(int j=-2;j<=2;j++)vane({j*.14f,.036,.296},{j*.176f,.721,.359},{j*.159f,1.869,.082},Z,.138,.087,j?PEARL:RED,2);
}
float liftAngle(float time){
 if(time<3.77)return .03+.17*smooth(1.4,2.43,time)+.25*smooth(2.39,3.97,time);
 float v=time-3.77;
 return .435-.89*smooth(0,.389,v)+1.06*smooth(.35,.917,v)-.95*smooth(.91,1.328,v)+.68*smooth(1.31,1.99,v)-.45*smooth(1.96,2.45,v)+.35*smooth(2.41,3.16,v)+.33*smooth(3.19,3.59,v)-.74*smooth(3.58,3.87,v)+.52*smooth(3.9,4.6,v);
}
float folded(float time){return 1-smooth(1.25,2.55,time)+.46*smooth(3.91,4.36,time)-.44*smooth(4.36,4.87,time)+.19*smooth(5.67,6.34,time)-.15*smooth(6.49,7.31,time)+.48*smooth(7.39,7.81,time);}
V wingpoint(float s,float x,float y,float z,float time){
 float delay=(x*.022f+.042f*max(y,0.f));
 float a=liftAngle(time-delay),f=folded(time-delay*.86f);
 float arch=.167*sinf(pi*(x-.3)/4.56);
 z+=arch+.047*sin(4*x+time*5+y)*smooth(.5,2.5,x);
 z+=.17*max(0.f,x-2.7f)*sin(4.6*(time-.23)) *smooth(3.7,4.1,time);
 float b=f*(.38+.78*smooth(1.3,3.9,x))+.047*y;
 V q=rz(V(x-.36,y+.18,z),b);
 q.y-=.18; q=ry(q,-a);
 return V((q.x+.36)*s,q.y,q.z+.118);
}
void wing(float s){
 auto P=[&](float x,float y,float z){return wingpoint(s,x,y,z,t);};
 auto B=[&](V a){return P(a.x,a.y,a.z);};
 V R=P(.421,-.273,.012),E=P(1.59,.078,.001),K=P(3.04,-.58,.015),T=P(4.258,-.099,.071);
 auto normal=[&](float x){return unit(P(x,0,1)-P(x,0,0));};
 auto blade=[&](V a,V b,V c,float w,float h,int m,int ty=0,float shear=0){
 vane(B(a),B(b),B(c),normal(b.x),w,h,m,ty,shear*s);
 };
 // Long, individually staggered primary and secondary flight blades
 for(int i=0;i<11;i++){
 float f=i/10.f;
 V a(1.99+1.31*f,-.112-.415*f,.036-.018*f);
 V c(2.73+3.05*powf(f,.84f),2.34-.54*f-1.38*powf(f,3.15f),-.196+.292*f+.043*sin(3*f+t*4));
 V b(mix(a.x,c.x,.56f)+.121,mix(a.y,c.y,.48f)-.356*f,.012+.168*f);
 blade(a,b,c,.245-.041*f,.069,i<3?BLACK:(i%3?GUN:ALLOY),1,.26);
 }
 for(int i=0;i<10;i++){
 float f=i/9.f,x=.414+1.542*f;
 blade(V(x,.116,.034),V(x+.201,.99,.079),V(.829+1.729*f,1.495+.74*sin(f*1.3),-.167),.202,.053,i%3?GUN:BLACK,1);
 }
 for(int k=0;k<2;k++)for(int i=0;i<16;i++){
 float u=i/15.f,x=.433+2.859*u;
 float y=-.195+.33*sin(5.71*u)-.202*u;
 V a(x,y-.094,.096+.064*k);
 V b(x+.135+.305*u,y+.617-.169*k,.187+.075*k);
 V c(x+.251+1.002*u-.358*k*u,y+1.337-.513*k+.21*sin(pi*u)-.485*u*u,.03+.108*k+.109*u*u);
 blade(a,b,c,.198-.025*k,.059,k?(i%5==2?ALLOY:GUN):(i%5==3?RED:GUN),k?2:0);
 }
 for(auto [a,b]:vector<pair<V,V>>{{R,E},{E,K},{K,T}}){
  V d=unit(b-a);float r=len(a-b);
  tube(a,b,.143,.111,BLACK,18);
  for(float f:{-.087f,.071f}){
   V l=Y*f-Z*.084;
   cyl(a+l,b+l,.046,CHROME,12);cyl(a+l,a+l+d*r*.569,.062,GUN,12);
   cyl(a+l+d*r*.44,a+l+d*r*.48,.064,BRASS,12);}
  for(int j=0;j<5;j++){
   V o=a+d*r*(.12+j*.052);
   cyl(o,o+d*.032,.156,j==1?STRIPE:ALLOY,14);}
 }
 for(auto [p,x]:vector<pair<V,float>>{{R,.47},{E,1.6},{K,3.04}}){
 V n=normal(x);float r=x>2?.188:.244;
 cyl(p-n*.146,p+n*.166,r,BLACK);ring(p+n*.165,n,r*.75,.023,BRASS,24);
 cyl(p+n*.17,p+n*.209,r*.72,GUN);ring(p+n*.212,n,r*.55,.012,LED,28);
 cyl(p+n*.208,p+n*.222,r*.44,ALLOY,10);cyl(p+n*.221,p+n*.225,r*.27,INK,6);
 }
 blade({.334,-.363,.008},{.787,-.583,.258},{1.992,.195,.204},.329,.147,WHITE,2);
 blade({.419,-.416,.007},{.915,-.474,.146},{1.73,-.098,.158},.133,.134,RED,1);
 blade({1.39,.019,.19},{2.278,-.527,.259},{3.304,-.596,.127},.257,.11,WHITE,2);
 blade({1.508,-.085,.104},{2.177,-.648,.154},{3.293,-.729,.076},.094,.081,RED,1);
 blade({2.965,-.612,.085},{3.742,-.743,.255},{5.527,.067,.144},.211,.088,PEARL,2);
 blade({3.014,-.647,.079},{4.059,-.703,.192},{5.731,.231,.136},.093,.064,RED,1);
 for(int i=0;i<9;i++){
 float f=i/8.f,x=.537+2.526*f,y=-.133+.246*sin(5.4*f)-.176*f;
 vane(P(x,y,-.112),P(x+.153,y+.533,-.183),P(x+.47+.32*f,y+1.013,-.016),-normal(x),.206,.065,i%4?ALLOY:RED,2);
 }
}
void model(){
 head();body();wing(1);wing(-1);
 for(auto &p:pos)p=world(p);
 for(auto &n:normals)n=orient(n);
 stoneStart=face.size();
}
