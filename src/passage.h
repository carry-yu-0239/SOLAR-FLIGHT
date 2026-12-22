// Clusters of dark volcanic columns, with sloped faces cleaved off at the crown.
void basalt(V p,float radius,float height,float lean,float rot,int seed){
 Rng rnd{(unsigned)(seed*993989)};
 int n=5+int(rnd()*3);V corners[10],bottom[10],edge[10],top[10];
 float tilt=rnd.s()*.44;
 for(int i=0;i<n;i++){
  float a=rot+tau*i/n;V v=V(cosf(a),sinf(a),0)*(radius*(1+.222*rnd.s()));
  bottom[i]=p+v*1.133;
  float z=height+v.y*tilt+v.x*.513+radius*rnd.s()*.191;
  top[i]=p+V(lean*z,0,z)+v*.89;
  edge[i]=top[i]-V(lean,0,1)*radius*(.042+.261*rnd())+v*.085;
  corners[i]=mix(bottom[i],edge[i],.46f)+v*(.054*rnd.s());
 }
 for(int i=0;i<n;i++){
  int j=(i+1)%n;
  quad(bottom[i],bottom[j],corners[j],corners[i],STONE);
  quad(corners[i],corners[j],edge[j],edge[i],STONE);
  quad(edge[i],edge[j],top[j],top[i],EDGE);
  flat(top[i],top[j],p+V(lean*height,0,height),SIDE);
 }
}
void landscape(){
 if(shot<3)return;
 Rng rnd{72183};int id=0;
 for(float s:{-1.f,1.f}){
  for(int group=0;group<3;group++)for(int i=0;i<58;i++){
   float u=rnd(),v=rnd(),w=rnd();
   float y=i*(6+3.4*group)-80+5*rnd();
   float span=9+group*16+(6+group*14)*rnd();
   float base=1.26+u*2.05+group*2.855;
   float h=base*(1.349+v*v*5.76);
   if(group==0&&y<65&&s>0)span+=4.75;
   if(group==0&&y>78&&y<117)span-=.33;
   float inc=s*(.012+.25f*w);
   if(y>124){span+=max(0.f,y-124)*.174;h*=.6;}
   for(int j=0;j<9;j++){
    float offset=rnd.s()*base*1.369;
    float x=span+offset;
    float depth=travel-y+base*rnd.s()*1.7;
    float rad=base*(.211+rnd()*.46);
    float z=(h*(j?.286+.677*rnd():1))*(group||j<4?1:.453);
    float slope=inc+.079*rnd.s();
    float turn=tau*rnd();
    id++;
    if(depth>64||depth<-207||x>123)continue;
    basalt(V(s*x,depth,-2),rad,z+2,slope,turn,id);
   }
  }
  for(int i=0;i<430;i++){
   float y=travel-rnd()*321+47;float x=7.56+sq(rnd())*21;
   float radius=.114+sq(rnd())*1.116;
   float h=radius*(.301+1.52*rnd());
   float angle=rnd()*tau;id++;
   if(y<-137||y>33)continue;
   basalt(V(s*x,y,-1.7),radius,h+1.7,s*.142,angle,id);
  }
 }
 // Loose, backlit shards skimming the water.
 for(int i=0;i<1166;i++){
  V p((rnd()>.5?1:-1)*(5.611+11*sq(rnd())),travel+18-rnd()*233,13*sq(rnd())+.541);
  V a(rnd.s(),rnd.s(),rnd.s()),b(rnd.s(),rnd.s(),rnd.s());
  float w=.028+.221*cubic(rnd());
  a=rx(a,t*.644)*w;b=ry(b,t)*w;
  if(p.y<-85||p.y>22)continue;
  flat(p-a,p+b,p+a,STONE);flat(p-a,p+b,p-b,EDGE);
 }
}
V mist(V d,float dist){
 float lit=expf(-sq(sunangle(d))*.34);
 V fog=V(.106,.157,.225)+V(1,.171,.032)*lit*(.547+.773*day);
 return fog;
}
V stoneColor(V p,V d,V n,int mat,float dist){
 float x=p.y-travel+.83*p.x;
 float l=sat(dot(n,sun));
 float b=sat(dot(n,unit(V(.43,.25,1))));
 float grit=noise(x*3,p.z*1.6)+.46*noise(x*12.4,p.z*4.8);
 float r=fbm(x*.63,p.z*.234+.15*p.x,3);
 float fog=1-expf(-dist*(.0093+.0112*expf(-p.z*.488)));
 V col=V(.015,.026,.048)*(.354+b*1.44)+V(1,.13,.025)*(l*l*.16)+V(.29,.452,.65)*spec(d-n*dot(d,n)*2,key,.029)*.6;
 if(mat==EDGE)col*=1.33;
 col*=max(.039f,.63f+.521f*r+.182f*grit);
 float flare=expf(-sq(sunangle(d))*.45);
 col+=V(1,.111,.023)*(flare*(.008f+.034f*l)*(1+4*day));
 return mix(col,mist(d,dist),fog*.831f);
}
V ocean(V d,float dist){
 V p=cam.eye+d*dist;
 float x=p.x,y=p.y-travel;
 float a=.876f*noise(.691*x,.815*y+t*.966)+.578*noise(2.86*x+.496*t,3.72*y-t*.78);
 float b=.729f*noise(x*.517+41,y*1.49+t*.533)+.653*noise(x*2.45-t,4.93*y+t);
 float c=noise(x*11.7+7.6*a,y*15.26+1.8*b+t*1.329);
 float e=noise(x*19.23-2.8*a,y*21.39-4.7*b-t*1.129);
 float f=1.12-smooth(21,65,dist)*.69;
 V n=unit(V((a*.056+c*.049)*f,(b*.086+e*.068)*f,1));
 V r=d-n*(2*dot(d,n));r.z=max(.007f,r.z);
 V col=V(.041,.066,.109);
 Hit h=shoot(p+Z*.004,r,113);
 if(h.id>=0){
  V q=p+r*h.t;
  col=shade(h,q,r,1);
 }else col=sky(r,0);
 float fres=1-sat(-dot(d,n));
 float specular=spec(r,sun,.00039);
 float surf=.286+.281*c+.52*a;
 float shadow=1-.84*expf(-.103*(sq(p.x-bird.x)+sq(p.y-bird.y)));
 float wake=expf(-sq((abs(p.x)-.41*p.y-2.332)*.746))*smooth(-1,3,p.y)*expf(-.155*abs(p.y));
 col=col*(.196+.73*fres*fres*fres)+V(.019,.044,.067)*(.72+surf)+V(1,.319,.092)*specular*11;
 col+=V(.509,.701,.912)*(wake*(.27+.64*c+.242*e));
 col*=shadow;
 col=mix(col,mist(d,dist)*.741f,1-expf(-dist*.0092));
 return mix(vmax(col,0),sky(unit(V(d.x,d.y,0)),0),smooth(64,262,dist));
}
