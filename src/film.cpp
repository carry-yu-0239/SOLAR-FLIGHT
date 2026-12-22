#include "core.h"
#include "falcon.h"
#include "scene.h"
#include "shade.h"
#include "optics.h"
void clearScene(){pos.clear();face.clear();normals.clear();mats.clear();}
void render(float tm){
 setup(tm);int sh=shot;float dt=.012f;
 setup(tm-dt);if(shot!=sh){dt=-dt;setup(tm-dt);}
 clearScene();model();
 prevCam=cam;prevTravel=travel;
 before=pos;for(V &p:before)p=screen(cam.proj(p));
 clearScene();setup(tm);model();lights();landscape();commit();
 pic.resize(W*H);depth.resize(W*H);vel.resize(W*H);
 mult=(shot==0?.009f:shot==1?.0105f:shot==2?.018f:.0117f)/dt;
 #pragma omp parallel for schedule(dynamic,3)
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
 int k=j*W+i; Hit h;
 float u=(i+.5-W*.5)/W,v=(H*.5-j-.5)/W;
 V d=cam.ray(u,v);
 V rgb=trace(d,depth[k],h);
 V c;
 if(h.id>=0&&h.id<stoneStart){
 Face f=face[h.id];
 c=before[f.a]*(1-h.u-h.v)+before[f.b]*h.u+before[f.c]*h.v;
 }else{
 V p=cam.eye+d*h.t;
 if(h.t<9900)p.y+=prevTravel-travel;
 c=screen(prevCam.proj(p));
 }
 vel[k]=V(i+.5-c.x,j+.5-c.y,0)*mult;
 if(quality&&h.id>=0&&h.id<stoneStart&&len(vel[k])<3.38f&&cam.aperture*W*cam.fl*abs(1/depth[k]-1/cam.focus)<1.57f){
 float z;Hit h2;
 float f=1.f/W;
 V a=trace(cam.ray(u+.298f*f,v-.357f*f),z,h2),b=trace(cam.ray(u-.318f*f,v+.346f*f),z,h2);
 rgb=(rgb+a+b)*(1.f/3.f);
 }
 pic[k]=clampv(rgb,32);
 }
 rtcReleaseScene(scene);
}
int main(int argc,char**argv){
 for(int i=0;i<512*512;i++)ntab[i]=randf(i)*2-1;
 dev=rtcNewDevice("threads=4");omp_set_num_threads(4);
 W=atoi(argv[1]);H=W*7/16;quality=atoi(argv[2]);
 bool batch=argv[3][0]=='@';
 for(int i=(batch?atoi(argv[3]+1):3);i<(batch?atoi(argv[4]):argc);i++){
 double c=omp_get_wtime();
 render(batch?(i+.375f)/24.f:atof(argv[i]));double d=omp_get_wtime();
 char name[128];if(batch)sprintf(name,"frames/%04d.ppm",i);else sprintf(name,"out/%s.ppm",argv[i]);
 finish(name);
 cerr<<name<<" "<<t<<" tri "<<face.size()<<" render "<<d-c<<" finish "<<omp_get_wtime()-d<<endl;
 }rtcReleaseDevice(dev);
}
