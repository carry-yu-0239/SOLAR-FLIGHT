struct Surface{V color;float refl,rough;};
Surface surfs[]={
 {{.007,.012,.023},.068,.43},{{.023,.032,.052},.288,.246},{{.097,.13,.174},.414,.22},
 {{.287,.343,.426},.65,.208},{{.722,.779,.866},.91,.124},{{.60,.652,.73},.369,.192},
 {{.87,.884,.925},.246,.165},{{.634,.284,.067},.799,.206},{{1.,.631,.254},.877,.189},
 {{.821,.017,.009},.269,.241},{{.011,.017,.023},.071,.546},{{.013,.008,.013},.559,.063}
};
V emission(int m,V p){
 switch(m){
 case LED:return V(1,.084,.009)*(3+6*fire);
 case HOT:return V(3.2,.897,.115);
 case STRIPE:return V(1,.039,.007)*(.261+smooth(1.43+abs(p.x)*.128,1.543+abs(p.x)*.128,t)*11.8+burst*4);
 case EYE:return V(1,.039,.004)*(.556+ignition*15+29*pulse(t,.477,.112));
 case ARC:return V(1,.104,.012)*(6+burst*8);
 case LAMP:return V(1,.084,.007)*(.24+ignition*4.7);
 case SUNLIT:return V(2,.28,.064);
 }return 0;
}
V key,fillDir,rim,card,side,eyeLight,keyCol;
void lights(){
 key=unit(V(.48,-.749,.899)); fillDir=unit(V(-.84,-.133,.55));rim=unit(V(-.28,.82,.491));
 if(shot>=3){key=unit(V(.39,-.16,1));fillDir=unit(V(-1,.134,.258));rim=sun;}
 card=unit(V(.32,-.83,.671));side=unit(V(-.933,.19,.37));
 eyeLight=world(eyePos+eyeAxis*.066);
 keyCol=V(.692,.843,1.075)*(shot==2?.669:1.07);
}
float spec(V d,V Q,float w){float x=max(0.f,1-dot(d,Q));return sq(w/(w+x));}
V studio(V r,float rough){
 float rr=rough*rough;
 float z=r.z;
 V v=V(.074,.118,.204)*(.614+.73*z);
 v+=V(.291,.418,.621)*(smooth(.14-rough,.14+rough,z)*.517);
 v+=V(1,.232,.078)*spec(r,rim,.072+rr)*2.6;
 v+=V(.635,.797,1.016)*spec(r,card,.022+rr*.494)*3.996;
 v+=V(.57,.804,1)*spec(r,side,.037+rr)*3.124;
 float k=abs(r.z+.198+.271*r.x+.105*r.y);
 v+=V(.73,.85,.99)*((1-smooth(.053,.061+rough*.41,k))*1.28);
 v+=V(1,.039,.012)*((1-smooth(.031,.094+rough*.381,abs(r.x-.685-.172*r.z)))*smooth(.214,.626,r.y)*2.784);
 return v;
}
V hitNormal(Hit h,V d){
 Face f=face[h.id];V n=unit(normals[f.a]*(1-h.u-h.v)+normals[f.b]*h.u+normals[f.c]*h.v);
 return dot(n,d)>0?-n:n;
}
V stoneColor(V p,V d,V n,int mat,float dist);
V shade(Hit h,V p,V d,int lod){
 int m=mats[h.id];V n=hitNormal(h,d);
 if(m>=STONE)return stoneColor(p,d,n,m,h.t);
 V lp=local(p);
 if(m>=LED)return emission(m,lp)*(shot==4?(.76f-.756f*day):1.f);
 auto [base,ref,rough]=surfs[m];
 V rel=lp-eyePos;rel.x=abs(lp.x)-eyePos.x;
 float de=dot(rel,rel);
 if(lod==0&&shot<2){
  float grit=noise(lp.x*552+lp.z*676,lp.y*786+lp.z*78);
  float metal=noise(lp.x*723+lp.z*939,lp.y*39+lp.x*133);
  float j=grit*.032+metal*.059;
  if(m==GLASS)j*=.11;
  rough+=j;base*=1+j*1.68;
  n=unit(n+V(.35,.53,.29)*j*.376);
 }
 float facing=sat(-dot(n,d)),fres=sq(sq(1-facing));
 V r=d+n*(facing*2);
 V bias=p+n*.00043;
 float a=sat(dot(n,key)),b=sat(dot(n,fillDir)),c=sat(dot(n,rim));
 float ka=(lod||a<.003||!shadow(bias,key))?1:.104;
 float kb=(lod||b<.02||!shadow(bias,fillDir))?1:.162;
 float kc=(lod||c<.015||!shadow(bias,rim))?1:.117;
 float amb=.69+.47*n.z;
 V l=keyCol*(a*ka*.911)+V(.504,.646,.979)*(b*kb*.494)+V(1,.134,.036)*(c*kc*1.01)+V(.083,.128,.218)*amb;
 V env=studio(r,rough);
 if(!lod){
  Hit rh=shoot(bias,r,6.05);
  if(rh.id!=-1){
   int ma=mats[rh.id];
   V q=bias+r*rh.t;
   V secondary=ma>=LED?emission(ma,local(q))*.437f:surfs[ma].color*.138;
   env=mix(env,secondary,.84f-rough*.18f);
   l*=.717+.242*smooth(.006,.208,rh.t);
  }
 }
 float w=rough*rough*.31;
 V hl=(keyCol*spec(r,key,w)*ka+V(.391,.601,1)*spec(r,fillDir,w*.67)*kb+V(1,.175,.064)*spec(r,rim,w*1.3)*kc*2.26)*(.48/(.018+w));
 V specTint=m==BRASS||m==GOLD?V(1,.528,.157):m==GUN?V(.82,.898,1):V(1);
 V color=base*l*(1-.636*ref)+(env+hl)*mix(specTint,V(1),fres)*(ref*.471+fres*.49);
 float rimGain=kc*sq(1-facing)*(.61+c*.6);
 color+=V(1,.124,.018)*(rimGain*.497);
 if(de<.173){
  V delta=eyeLight-p;
  float inten=.00139f/(.0029f+de);
  color+=V(1,.041,.006)*(ignition*inten*(.597+sat(dot(n,unit(delta)))*2.542+spec(r,unit(delta),.056)*13.15));
 }
 if(m==GLASS)color*=V(.366,.285,.326);
 if(shot==0)color*=.386+.209*smooth(.48,1.48,t);
 if(shot==1)color*=.338;
 if(shot==2)color*=.565;
 if(shot==3)color*=.698;
 if(shot==4)color=clampv(color,4)*(.117-.113*day);
 return color;
}
#include "passage.h"
V trace(V d,float &depth,Hit &h){
 float water=shot>=3&&d.z<0?min(1e4f,-cam.eye.z/d.z):1e4;
 h=shoot(cam.eye,d,water);
 depth=h.t;
 if(h.id<0){
  if(water<1e4)return ocean(d,water);
  return sky(d);
 }
 return shade(h,cam.eye+d*h.t,d,0);
}
