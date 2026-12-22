#include <embree4/rtcore.h>
#include <bits/stdc++.h>
#include <omp.h>
using namespace std;
constexpr float pi=M_PI,tau=2*pi;
float sq(float a){return a*a;}
float sat(float a){return max(0.f,min(a,1.f));}
float smooth(float a,float b,float x){float t=sat((x-a)/(b-a));return t*t*(3-2*t);}
float cubic(float x){return x*x*x;}
float fast(float x){return 1-cubic(1-sat(x));}
float pulse(float t,float start,float len){return t<start?0:expf(-(t-start)/len);}
float frac(float x){return x-floorf(x);}
struct V{
 float x,y,z;
 V(float x=0):x(x),y(x),z(x){}
 V(float x,float y,float z):x(x),y(y),z(z){}
 V operator+(V b)const{return {x+b.x,y+b.y,z+b.z};}
 V operator-(V b)const{return {x-b.x,y-b.y,z-b.z};}
 V operator-()const{return {-x,-y,-z};}
 V operator*(V b)const{return {x*b.x,y*b.y,z*b.z};}
 V operator/(V b)const{return {x/b.x,y/b.y,z/b.z};}
 void operator+=(V b){*this=*this+b;}
 void operator*=(V b){*this=*this*b;}
};
V X(1,0,0),Y(0,1,0),Z(0,0,1);
V operator*(float a,V b){return b*a;}
float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
float len(V a){return sqrtf(dot(a,a));}
V unit(V a){return a*(1.f/sqrtf(dot(a,a)+1.e-24f));}
V vmax(V a,V b){return {max(a.x,b.x),max(a.y,b.y),max(a.z,b.z)};}
V clampv(V a,float b){return {min(a.x,b),min(a.y,b),min(a.z,b)};}
float maxcomp(V a){return max(a.x,max(a.y,a.z));}
float lum(V a){return dot(a,V(.25,.62,.13));}
V rx(V p,float a){float c=cosf(a),s=sinf(a);return {p.x,p.y*c-p.z*s,p.z*c+p.y*s};}
V ry(V p,float a){float c=cosf(a),s=sinf(a);return {p.x*c+p.z*s,p.y,p.z*c-p.x*s};}
V rz(V p,float a){float c=cosf(a),s=sinf(a);return {p.x*c-p.y*s,p.y*c+p.x*s,p.z};}
template<typename T>T mix(T a,T b,float f){return a+(b-a)*f;}
uint32_t hash32(uint32_t a){a^=a>>16;a*=0x7feb352d;a^=a>>15;a*=0x846ca68b;a^=a>>16;return a;}
float randf(uint32_t a){return hash32(a)*2.3283064e-10f;}
struct Rng{unsigned i;float operator()(){return randf(++i);}float s(){return 2*(*this)()-1;}};
float ntab[512*512];
float noise(float x,float y){
 int i=floorf(x),j=floorf(y);x-=i;y-=j;x=x*x*(3-2*x);y=y*y*(3-2*y);
 int a=(j&511)*512,b=((j+1)&511)*512,k=(i+1)&511;i&=511;
 return mix(mix(ntab[a+i],ntab[a+k],x),mix(ntab[b+i],ntab[b+k],x),y);
}
float fbm(float x,float y,int n=6,float f=.51){
 float v=0,w=.55;
 for(int i=0;i<n;i++){v+=w*noise(x,y);float q=1.68*x+1.21*y+6;y=1.68*y-1.21*x;x=q;w*=f;}return v;
}
struct Cam{
 V eye,fw,rt,up,target; float fl,focus,aperture;
 void set(V e,V tar,float f,float roll=0,float ap=0){
 eye=e;target=tar;focus=len(tar-e);fl=f;fw=unit(tar-eye);
 rt=unit(cross(fw,Z));rt=rt*cosf(roll)+cross(rt,fw)*sinf(roll);up=cross(rt,fw);aperture=ap;}
 V ray(float x,float y){return unit(fw*fl+rt*x+up*y);}
 V proj(V p){V r=p-eye;float d=dot(r,fw);return V(dot(r,rt)*fl/d,dot(r,up)*fl/d,d);}
}cam;
int W,H,shot,quality;
float t,phase,ignition,fire,pitch,bank,yaw,altitude,travel,day,burst;
V sun,bird,eyePos,eyeAxis;
V orient(V p){return rz(ry(rx(p,pitch),bank),yaw);}
V world(V p){return bird+orient(p);}
V local(V p){return rx(ry(rz(p-bird,-yaw),-bank),-pitch);}
enum Mat{INK,BLACK,GUN,ALLOY,CHROME,PEARL,WHITE,BRASS,GOLD,RED,MATTE,GLASS,LED,HOT,STRIPE,EYE,ARC,LAMP,STONE,SIDE,EDGE,FLY,SUNLIT};
struct Face{unsigned a,b,c;};
vector<V> pos,normals;
vector<Face> face;
vector<int> mats;
RTCDevice dev;
RTCScene scene;
int stoneStart;
void tri(int i,int j,int k,int m){face.push_back({(unsigned)i,(unsigned)j,(unsigned)k});mats.push_back(m);}
int add(V p,V n=0){pos.push_back(p);normals.push_back(n);return int(pos.size())-1;}
void flat(V a,V b,V c,int m){auto n=unit(cross(b-a,c-a));int k=add(a,n);add(b,n);add(c,n);tri(k,k+1,k+2,m);}
void quad(V a,V b,V c,V d,int m){V n=unit(cross(c-a,d-b));int k=add(a,n);add(b,n);add(c,n);add(d,n);tri(k,k+1,k+2,m);tri(k+2,k+3,k,m);}
template<class F> void grid(int u,int v,int m,F fn,bool wrap=false){
 int off=pos.size();int stride=wrap?v:v+1;
 for(int i=0;i<=u;i++)for(int j=0;j<stride;j++)add(fn(i/float(u),j/float(v)));
 for(int i=0;i<=u;i++)for(int j=0;j<stride;j++){
 int k=off+i*stride+j,l=k-j+(j+1)%stride,r=k-j+(j+stride-1)%stride;
 V a=pos[k+(i<u?stride:0)]-pos[k-(i?stride:0)],b=pos[(j==v)?k:l]-pos[(!j&&!wrap)?k:r];
 normals[k]=unit(cross(a,b));
 if(i<u&&j<v){tri(k,k+stride,l,m);tri(k+stride,l+stride,l,m);}
 }
}
V orth(V a){return unit(cross(a,fabs(a.z)<.85?Z:Y));}
void tube(V a,V b,float r,float s,int m,int n=12){
 V ax=unit(b-a),u=orth(ax),v=cross(ax,u);
 grid(1,n,m,[&](float h,float w){return mix(a,b,h)+(u*cosf(tau*w)+v*sinf(tau*w))*mix(r,s,h);},true);
}
void cyl(V a,V b,float r,int m,int n=24,float cham=.08){
 V ax=unit(b-a),u=orth(ax),v=cross(ax,u);float d=min(len(b-a)*.34f,r*cham);
 grid(3,n,m,[&](float h,float w){return (h<.5?a:b)+ax*(h<.1||h>.9?0:(h<.5?d:-d))+(u*cosf(tau*w)+v*sinf(tau*w))*(h<.1||h>.9?r-d:r);},true);
 for(int i=0;i<n;i++){
 V q=(u*cosf(tau*i/n)+v*sinf(tau*i/n))*(r-d),p=(u*cosf(tau*(i+1)/n)+v*sinf(tau*(i+1)/n))*(r-d);
 flat(a,a+q,a+p,m);flat(b,b+p,b+q,m);}
}
void ring(V a,V ax,float R,float r,int m,int n=48,int s=8,float pct=1,float start=0){
 V u=orth(ax),v=cross(ax,u);
 grid(n,s,m,[&](float h,float w){float e=tau*(start+h*pct);return a+(u*cosf(e)+v*sinf(e))*(R+r*cosf(w*tau))+ax*(r*sinf(w*tau));},true);
}
void ball(V a,V rad,int m,int n=28){
 grid(n/2,n,m,[&](float h,float w){float b=(h-.5)*3.1415;return a+rad*V(cosf(w*tau)*cosf(b),sinf(w*tau)*cosf(b),sinf(b));},true);
}
void panel(V a,V b,V c,V d,float h,int m,int em=ALLOY){
 V n=unit(cross(c-a,d-b))*h;
 quad(a+n,b+n,c+n,d+n,m);quad(a,b,c,d,m);quad(a,b,b+n,a+n,em);quad(b,c,c+n,b+n,em);quad(c,d,d+n,c+n,em);quad(d,a,a+n,d+n,em);
}
struct Key{float y,z,w,h;};
void loft(vector<Key> p,int m,float st=-pi,float en=pi,int n=32,float expn=1){
 auto fn=[&](int i,float a){Key q=p[i];float s=sinf(a),c=cosf(a);
 if(expn!=1){s=copysign(powf(fabs(s),expn),s);c=copysign(powf(fabs(c),expn),c);}
 return V(q.w*s,q.y,q.z+q.h*c);};
 grid(p.size()-1,n,m,[&](float h,float v){return fn(round(h*(p.size()-1)),mix(st,en,v));});
 if(en-st<6.28)for(int i=1;i<(int)p.size();i++)for(float u:{st,en}){
 V a=fn(i-1,u),b=fn(i,u);quad(a,b,b-V(.003*copysign(1.f,u),0,.014),a-V(.003*copysign(1.f,u),0,.014),ALLOY);}
}
void commit(){
 scene=rtcNewScene(dev);rtcSetSceneBuildQuality(scene,RTC_BUILD_QUALITY_LOW);
 RTCGeometry mesh=rtcNewGeometry(dev,RTC_GEOMETRY_TYPE_TRIANGLE);
 rtcSetSharedGeometryBuffer(mesh,RTC_BUFFER_TYPE_VERTEX,0,RTC_FORMAT_FLOAT3,pos.data(),0,sizeof(V),pos.size());
 rtcSetSharedGeometryBuffer(mesh,RTC_BUFFER_TYPE_INDEX,0,RTC_FORMAT_UINT3,face.data(),0,sizeof(Face),face.size());
 rtcCommitGeometry(mesh);rtcAttachGeometry(scene,mesh);rtcReleaseGeometry(mesh);rtcCommitScene(scene);
}
struct Hit{float t;int id;float u,v;};
Hit shoot(V p,V d,float mx=1e5f){
 RTCRayHit r;
 r.ray={p.x,p.y,p.z,.00014f,d.x,d.y,d.z,0,mx,~0u,0,0};
 r.hit.geomID=RTC_INVALID_GEOMETRY_ID;
 rtcIntersect1(scene,&r);return {r.ray.tfar,r.hit.geomID==RTC_INVALID_GEOMETRY_ID?-1:(int)r.hit.primID,r.hit.u,r.hit.v};
}
bool shadow(V p,V d,float mx=80){
 RTCRay r={p.x,p.y,p.z,.00028f,d.x,d.y,d.z,0,mx,~0u,0,0};rtcOccluded1(scene,&r);return r.tfar<0;
}
