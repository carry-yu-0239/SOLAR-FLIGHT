vector<V> pic,vel;
vector<float> depth;
vector<V> before;
Cam prevCam;
float prevTravel,mult;
V sample(const vector<V>&p,int w,int h,float x,float y){
 x=max(0.f,min(w-1.002f,x));y=max(0.f,min(h-1.002f,y));
 int i=x,j=y,k=i+j*w;x-=i;y-=j;
 return mix(mix(p[k],p[k+1],x),mix(p[k+w],p[k+w+1],x),y);
}
void blur(){
 vector<V> z(pic.size());
 V disc[32];
 for(int i=0;i<32;i++){
 float a=i*2.39996f;disc[i]=V(cosf(a),sinf(a),0)*sqrtf((i+.5)/32);}
 #pragma omp parallel for schedule(dynamic,8)
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
 int k=j*W+i;
 float v=depth[k];
 float r=min(W*.018f,cam.aperture*W*cam.fl*abs(1/v-1/cam.focus));
 V speed=vel[k]*.5f;
 float g=len(speed);
 if(g>W*.047f){speed*=W*.047f/g;g=W*.047;}
 float radius=r+g;
 if(radius<.57){z[k]=pic[k];continue;}
 float base=1.f;
 V col=pic[k];float sum=base;
 int n=(r>2.3?32:min(26,int(4+radius*1.45)));
 float angle=randf(k)*tau,ca=cosf(angle),sa=sinf(angle);
 for(int h=0;h<n;h++){
  float u=((h+randf(k*33+h))/n-.5f)*2;
  float x=i+speed.x*u,y=j+speed.y*u;
  if(r>.47){V d=disc[(int)(h*32.f/n)];
   x+=r*(d.x*ca+d.y*sa);y+=r*(d.y*ca-d.x*sa);}
  int p=clamp(int(x+.5f),0,W-1)+W*clamp(int(y+.5f),0,H-1);
  float w=(depth[p]<v*.855?.095:1);
  if(r<2.25&&g<12)col+=sample(pic,W,H,x,y)*w;
  else col+=pic[p]*w;
  sum+=w;
 }
 z[k]=col*(1/sum);
 }
 pic.swap(z);
}
V screen(V p){return V((.5+p.x)*W,(H*.5-p.y*W),p.z);}
void stroke(V p,V q,float rad,V color,bool soft=false,bool check=true){
 if(p.z<.05||q.z<.05)return;
 float r=max(.63f,rad);
 int x0=max(0,int(min(p.x,q.x)-r-1)),x1=min(W-1,int(max(p.x,q.x)+r+1));
 int y0=max(0,int(min(p.y,q.y)-r-1)),y1=min(H-1,int(max(p.y,q.y)+r+1));
 V v=q-p;v.z=0;float s=1/(dot(v,v)+.001);
 for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){
 int k=x+y*W;V u=V(x-p.x,y-p.y,0);float f=sat(dot(u,v)*s);
 if(check&&depth[k]*1.017<mix(p.z,q.z,f))continue;
 V o=u-v*f;float a=sqrtf(dot(o,o));
 float w=soft?sq(sat(1-a/r)):sat(r+.5f-a);
 pic[k]+=color*(w*min(1.f,rad*1.57f));
 }}
#include "trails.h"
void sparkles(){
 thrust();
 Rng rnd{498};
 float wake=fast((t-3.79)*4.05);
 for(int i=0;i<(shot>=2?2270:640);i++){
 float x=rnd.s(),y=rnd.s(),z=rnd(),s=rnd(),e=rnd(),p=rnd(),ph=rnd()*tau;
 float drift=(t+.027*sin(ph+t*3));
 float scale=shot<2?.6f:1.f;
 float speed=(.09f+.12f*e)*scale;
 float dx=.49*sin(ph+t*.88),dy=1;
 if(shot==1)dx=-1.52;
 if(shot>2){dx=1.74;dy=.23;}
 if(shot==2){drift=(t-2.43)*.25+.24*fast((t-2.43)/.59);speed*=.83;}
 float fac=1/(z+.18f);
 float u=frac(.5+x*.5+speed*dx*drift*fac)*1.32-.66;
 float v=frac(.5+y*.5+speed*dy*drift*fac)*.643-.321;
 float f=1;
 if(shot==2){float fly=3.71*sq(wake);f+=fly*fac;}
 if(shot==4)f+=frac((t-6.5)*.921+ph)*3*fac;
 u*=f;v*=f;
 float d=cam.focus*(.24f+z*3.76f);
 float motion=shot==2?3.6*sq(wake):shot==4?.97:0;
 V a=screen({u,v,d}),b=a-V(.0072f*speed*dx*fac+motion*u*.046f,.0072f*speed*dy*fac+motion*v*.046f,0)*V(W,-W,0);
 if(shot==3)b=a+V(W*.009*fac,W*.00097*fac,0);
 float r=(.12f+s*s*s*.846f)*fac*W/1310;
 float lum=(.13+powf(e,6)*4.38)*(.68+.32*sinf(7*t+ph));
 if(shot==2)lum*=1.73;
 if(shot>=3)lum*=.382;
 if(shot==0)lum*=.44;
 V c=p<.81?V(1,.139+e*.095,.033):V(.52,.739,1);
 if(z<.097){r*=3.18;lum*=.205;}
 stroke(a,b,r,c*lum,z<.258);
 if(s>.821)stroke(a,b,r*4.13,c*(lum*.114),true);
 }
 if(shot==0){
 V a=screen(cam.proj(eyeLight));float e=ignition*(.248+3.32*pulse(t,.46,.112));
 stroke(a,a,W*.114,V(1,.051,.006)*(.53*e),true,false);
 stroke(a,a,W*.024,V(1,.214,.054)*(1.69*e),true,false);
 for(int j=0;j<2;j++)for(int h=-1;h<=1;h+=2)for(int i=0;i<35;i++){
  V d=V(h,-.006*h,0)*(.013*W);V p=a+d*i;
  stroke(p,p+d,(j?.0044:.00064)*W,V(1,.083,.028)*(e*expf(-i*.131)*(j?.172:1.323)),true,false);}
 }
}
void glow(){
 int w=W,h=H;
 vector<V> a=pic;
 for(auto &v:a)v=clampv(v,10);
 for(int level=0;level<7;level++){
 int ww=w/2,hh=h/2;if(hh<2)return;
 vector<V> b(ww*hh);
 #pragma omp parallel for
 for(int j=0;j<hh;j++)for(int i=0;i<ww;i++){
 int k=j*w*2+i*2;
 b[j*ww+i]=(a[k]+a[k+1]+a[k+w]+a[k+w+1])*.25;}
 vector<V> z=b;
 #pragma omp parallel for
 for(int j=0;j<hh;j++)for(int i=0;i<ww;i++){
 int k=j*ww+i;
 z[k]=(b[k]*2+b[k-(i>0)]+b[k+(i+1<ww)])*.25;}
 #pragma omp parallel for
 for(int j=0;j<hh;j++)for(int i=0;i<ww;i++){
 int k=j*ww+i;
 b[k]=(z[k]*2+z[k-(j>0)*ww]+z[k+(j+1<hh)*ww])*.25;}
 a.swap(b);w=ww;h=hh;
 float strength[]={.092,.069,.053,.047,.046,.051,.052};
 float f=strength[level];
 #pragma omp parallel for
 for(int j=0;j<H;j++)for(int i=0;i<W;i++)
 pic[i+W*j]+=sample(a,w,h,(i+.5f)*w/W-.5f,(j+.5f)*h/H-.5f)*f;
 }
}
float film(float x){x=max(0.f,x);return sat((x*(2.51f*x+.03f))/(x*(2.43f*x+.59f)+.14f));}
void finish(const string &path){
 blur();sparkles();glow();
 vector<unsigned char> bytes(W*H*3);
 #pragma omp parallel for
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
 int k=j*W+i;float x=(i-.5*W)/W,y=(j-.5*H)/W;
 float r2=sq(x)+sq(y*1.536f);
 V v=pic[k];
 float ca=r2*(.0038+.0068*burst);
 v.x=sample(pic,W,H,i+x*ca*W,j+y*ca*W).x;
 v.z=sample(pic,W,H,i-x*ca*W,j-y*ca*W).z;
 float vignette=1-.536*smooth(.019,.407,r2);
 float ev=(shot==0?.647:shot==1?.708:shot==2?.685:.743);
 v=(v*(1+.268*burst)+V(1,.408,.172)*flash)*(ev*vignette);
 v=v*V(.982,.964,1.004);
 v=vmax(v-V(.004,.004,.005),.0002);
 int b=0;
 unsigned seed=k+unsigned(t*16093)*132857u;
 float grain=(randf(seed)+randf(seed+8114)-1)*.017f;
 for(float x:{v.x,v.y,v.z}){float c=sqrtf(film(x));bytes[3*k+b++]=roundf(255*sat(.009+c*.983+grain*(.51+.43*c)));}
 }
 FILE *fp=fopen(path.c_str(),"wb");fprintf(fp,"P6\n%d %d\n255\n",W,H);fwrite(bytes.data(),1,bytes.size(),fp);fclose(fp);
}
