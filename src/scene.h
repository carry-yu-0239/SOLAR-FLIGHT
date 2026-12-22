float zoom,solar,flash;
V wingTip(float s,float time);
V placement(float u){
 return V(1.84*sin((u-5.74)*2.45)*smooth(4.24,5.36,u)*(1-smooth(6.41,7.39,u)),0,3.27+.47*sin((u-4.36)*4.29)+.53*smooth(6.55,7.39,u)+(1.5+sq(max(0.f,u-7.51f))*7.99)*smooth(7.51,8.42,u));
}
float rollbird(float u){return (1-smooth(7.51,8.21,u))*(-.27*smooth(4.22,4.61,u)+.29*sin(4.4*u-1.14)*smooth(4.37,4.89,u)+.56*smooth(5.5,6.12,u)-.744*smooth(6.12,6.98,u)+.331*smooth(6.96,7.42,u));}
float tilt(float u){return .061*sin(5.1*u)-.22*smooth(7.51,8.15,u);}
float heading(float u){return -.123*sin(2.76*u)*smooth(4.29,5.45,u)*(1-smooth(6.5,7.45,u));}
float forward(float u){return (u-4.25)*31+max(0.f,u-7.5f)*max(0.f,u-7.5f)*57;}
V wingTip(float s,float u){
 V p=wingpoint(s,5.781,.42,.096,u);
 return placement(u)+Y*(travel-forward(u))+rz(ry(rx(p,tilt(u)),rollbird(u)),heading(u));}
void setup(float tm){
 t=tm;shot=t<1.50?0:t<2.50?1:t<4.25?2:t<6.5?3:4;
 ignition=smooth(.188,.568,t);fire=smooth(1.544,2.424,t);
 day=smooth(7.645,8.129,t);
 burst=pulse(t,3.814,.16)+pulse(t,4.005,.129)+pulse(t,7.495,.14);
 pitch=bank=yaw=0;travel=0;bird=0;
 solar=.255;flash=0;
 if(shot==0){
  pitch=.088-.156*smooth(.48,1.63,t);
  yaw=-.166*smooth(.97,1.55,t);
  V ax=unit(V(.841,-.535,.02)),o=V(.265,-1.461,.232)+ax*.102;
  float a=.345+.386*t+.164*smooth(.92,1.58,t);
  V dir=unit(V(cosf(a),-sinf(a),.193-.281*t));
  float r=.487+.37*fast(t/1.5)+1.164*smooth(.55,1.61,t);
  V tar=o+V(-.133,.184,-.018)*smooth(.68,1.53,t);
  cam.set(world(o+dir*r),world(tar),1.047-.14*smooth(.51,1.5,t),-.164+.183*t,.023);
  cam.focus=dot(world(o)-cam.eye,cam.fw);
  sun=unit(V(-.69,.37,.31));solar=.12;
 }else if(shot==1){
  phase=t-1.5;float a=phase;
  float x=1.33+2.32*phase;
  V p=wingpoint(1,x,1.182-.093*a,.152,t);
  V q=V(1.2-a*3.1,.68+2.32*a,1.103+1.52*a);
  cam.set(p+q,p,.893-.283*a,.514-.788*a,.029);
  sun=unit(V(-.32,-.92,.17));solar=.185;
 }else if(shot==2){
  phase=t-2.5;float a=phase;
  float fireIn=smooth(3.775,4.37,t);
  float dist=12.23-1.47*fast(a/1.42)-11.58*fireIn;
  pitch=.186-.186*smooth(2.52,3.808,t)+.154*smooth(3.81,4.25,t);
  bank=.054*(1-smooth(2.46,3.61,t))-.306*fireIn;
  V target(0,0,1.069-.68*smooth(3.8,4.24,t));
  cam.set(V(.31*(1-smooth(2.5,3.67,t)),-dist,-3.35+.87*smooth(2.5,4.29,t)),target,.783,-.056*(1-smooth(2.49,3.31,t))+.211*fireIn);
  sun=unit(V(0,1,.324));solar=.226;
 }else{
  travel=forward(t);bird=placement(t);pitch=tilt(t);bank=rollbird(t);yaw=heading(t);
  if(shot==3){
   phase=(t-4.25)/2.25;float a=phase;
   float angle=.357+1.528*smooth(-.191,1.38,a);
   float r=10.48-3.62*smooth(.15,.83,a)+.937*sin(5.5*a);
   V dir=V(sinf(angle),-cosf(angle),0);
   V tar=bird+V(0,mix(.16f,-.144f,a),.054);
   V eye=bird+dir*r+Z*(-2.03+5.26*smooth(.033,.81,a)-1.366*smooth(.8,1,a));
   cam.set(eye,tar,.682+.15*a,.157*cos(5.514*a)+.077*bank);
   sun=unit(V(-.927,.376,.199));solar=.116;
  }else{
   phase=t-6.5;float a=phase;
   float r=11.133+3.194*smooth(.06,1.17,a)+max(0.f,a-1.02f)*max(0.f,a-1.02f)*49;
   V p=V(-3.41*(1-smooth(-.121,.841,a)),r,1.702-2.82*smooth(-.08,.91,a)-(1.5+sq(max(0.f,t-7.51f))*7.99)*smooth(7.51,8.42,t));
   cam.set(bird+p,mix(bird+Z*.268,V(0,0,bird.z+p.z+.158*r),smooth(.41,1.26,a)),.549+.185*smooth(.295,1.94,a),-.174*(1-smooth(.013,1.124,a)));
   sun=unit(V(0,-1,.158));solar=.219+.025*day;
   flash=1.34*expf(-sq((t-7.961f)/.066f));
  }
 }
}
float sunangle(V d){return len(d-sun)/solar;}
V amber(1,.245,.049),scarlet(1,.031,.007),blue(.28,.53,1);
V sky(V d,int detail=1){
 float r=sunangle(d); float h=d.z;
 float x=d.x+.617*d.y;
 float horizon=expf(-abs(h)*5.5);
 float l=expf(-r*1.29);
 V cloudBase=mix(V(.004,.009,.021),V(.06,.107,.155),horizon);
 V col=cloudBase+V(1,.208,.051)*l*(.79+day*4.1);
 if(shot<2)return (cloudBase+scarlet*(.076+2*l))*((shot==0?.156:.279)+.29*noise(d.x*6,d.y*6));
 float ca=0,cl=0;
 if(detail){
  float offset=.021*t;
  float sx=3.05*x+offset,sz=5.96*h+.47*d.y;
  ca=fbm(sx,sz,5);
  cl=fbm(sx*2.6+ca,sz*3.4+ca+offset,6);
  float storm=smooth(-.31,.53,ca*.76+cl*.451+.17-h*.65f);
  V dark=V(.013,.022,.039)+V(1,.151,.056)*(.125*l);
  col=mix(col,dark,storm*.86);
  col+=V(.093,.119,.15)*(smooth(.24,.78,cl+ca)*.47);
  col+=V(.976,.211,.064)*(l*max(0.f,.66f-cl-ca)*.62f);
 }
 float e=abs(r-1);
 float cor=1;
 if(detail&&r<1.85f){
  float angle=atan2f((d-sun).z,(d-sun).x);
  cor=fbm(43*cosf(angle),43*sinf(angle)+.17*t,5)*.83f+1.f;
 }
 float fireball=.88+.37*cl+.36*ca;
 V inside=V(.002,.002,.004)+scarlet*(.163*expf(-e*7)+.024*(cl+.29));
 inside+=day*(V(2.831,.314,.051)*fireball+V(1,.422,.182)*(.21+2.12*max(0.f,.272f-h+ca*.114f)));
 float m=smooth(.996,1.004,r);
 col=mix(inside,col,m);
 col+=scarlet*((.36+day)*expf(-e*8.2)*cor);
 col+=V(1,.168,.028)*(2.69*expf(-e*42/(.79+.43*cor))*cor+14.4*expf(-e*274));
 col+=V(1,.467,.164)*(15.6*expf(-e*766)*cor);
 if(shot==2){
  float k=smooth(-.57,-.11,h);
  col*=k;col+=V(.019,.026,.055)*((1-k)*.55);
 }
 if(shot>=3){
  float haze=1-smooth(-.03,.077+ca*.08,h);
  col=mix(col,V(.065,.093,.123)+V(.613,.109,.031)*expf(-r*r*.44f)*(1+day*1.51),max(haze*.958f,1-smooth(0,.057,h)));
  col+=V(1,.235,.037)*(.31f*expf(-r*1.169f)*smooth(.14,0,h));
 }
 return vmax(col,0);
}
