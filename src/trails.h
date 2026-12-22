void thrust(){
 if(shot<3)return;
 float taper=1-smooth(7.784,8.67,t);
 if(taper==0)return;
 for(float s:{-1.f,1.f}){
  const int L=111;
  V path[L];
  for(int i=0;i<L;i++)path[i]=wingTip(s,t-i*(shot==3?.00535:.0077));
  for(int j=0;j<17;j++){
   float a=randf(145+j)*tau,b=randf(576+j),speed=randf(89+j)*3.62+5;
   V from;
   for(int i=0;i<L;i++){
    float u=i*.0077,amp=(.05+u*.769)*(.18+1.304*b);
    float ph=a+speed*u*1.496+1.2*t;
    V p=path[i]+V(s*amp*sinf(ph),0,amp*cosf(ph))*(j==0?0.f:1.f);
    V q=screen(cam.proj(p));
    if(i==0&&j==0&&q.z>.7)stroke(q,q,43*W/1920.f,V(1,.094,.01)*(.735*taper),true);
    if(i>0&&from.z>.324&&q.z>.324){
     float y=clamp(W*cam.fl/max(q.z,1.8f),1.f,510.f);
     float r=y*(j==0?.0151:.0028)*taper;
     float e=sq(1-i/float(L))*taper;
     if(j){
      e*=smooth(.597,.014,u)*.558*(.63+.37*sin(j*23.4+u*18+t*6));
      stroke(from,q,r,(j%4?V(1,.029,.007):V(1,.249,.061))*(e*2.13));
     }else{
      stroke(from,q,r*3.57,V(1,.021,.005)*(.895*e),true);
      stroke(from,q,r,V(1,.105,.019)*(6.941*e));
     }
    }from=q;
   }
  }
  Rng g{1694};
  for(int j=0;j<405;j++){
   float u=frac(g()+t*1.64);
   int i=u*(L-1);
   V off=V(g.s(),g.s(),g.s())*(.08+u*1.83)*g();
   V a=screen(cam.proj(mix(path[i],path[i+1],frac(u*(L-1)))+off));
   V b=screen(cam.proj(mix(path[i],path[i+1],frac(u*(L-1)))+off+Y*(.029+g()*.17)));
   float w=.002+.015*sq(g());
   if(a.z>.31&&b.z>.31)stroke(a,b,min(W*.0022f,W*w*cam.fl/a.z),V(1,.128,.028)*(2.95*taper*sq(1-u)));
  }
 }
}
