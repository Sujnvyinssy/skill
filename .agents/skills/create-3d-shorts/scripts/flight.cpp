#include<bits/stdc++.h>
using namespace std;
struct V{float x,y,z;
V operator+(V b)const{return{x+b.x,y+b.y,z+b.z};}
V operator-(V b)const{return{x-b.x,y-b.y,z-b.z};}
V operator*(float a)const{return{x*a,y*a,z*a};}
float dot(V b){return x*b.x+y*b.y+z*b.z;}
V cross(V b){return{y*b.z-z*b.y,z*b.x-x*b.z,x*b.y-y*b.x};}
V unit(){return *this*(1/sqrtf(dot(*this)+1e-18));}
V rz(float a){return{x*cosf(a)-y*sinf(a),x*sinf(a)+y*cosf(a),z};}
V rx(float a){return{x,y*cosf(a)-z*sinf(a),y*sinf(a)+z*cosf(a)};}
};
V color(int n){return V{float(n>>16&255),float(n>>8&255),float(n&255)};}
float sat(float x){return min(1.f,max(0.f,x));}
V mix(V a,V b,float r){return a+(b-a)*sat(r);}
struct Tri{int g,c;V p[3];};
vector<Tri> mesh;
const int W=1080,H=1920;
float rng(int i,int j){unsigned k=i*314159u+j*796779u;k=(k^(k>>13))*2654435761u;return (k^(k>>16))*.00000000023283f;}
float noise(float x,float y){int i=floorf(x),j=floorf(y);float a=x-i,b=y-j;a*=a*(3-2*a);b*=b*(3-2*b);return (rng(i,j)*(1-a)+rng(i+1,j)*a)*(1-b)+b*(rng(i,j+1)*(1-a)+rng(i+1,j+1)*a);}
struct Frame{
vector<unsigned char> pix=vector<unsigned char>(W*H*3);
vector<float> depth=vector<float>(W*H);
V eye,right,up,fw;float t;
void put(int i,V c){pix[3*i]=clamp(c.x,0.f,255.f);pix[3*i+1]=clamp(c.y,0.f,255.f);pix[3*i+2]=clamp(c.z,0.f,255.f);}
V project(V p){V d=p-eye;float z=d.dot(fw);return {540+1530*d.dot(right)/z,936-1530*d.dot(up)/z,1/z};}
void tri(V a,V b,V c,V col){
 if(min({a.z,b.z,c.z})<=0)return;
 int l=max(0,int(min({a.x,b.x,c.x}))),r=min(W-1,int(max({a.x,b.x,c.x}))),u=max(0,int(min({a.y,b.y,c.y}))),d=min(H-1,int(max({a.y,b.y,c.y})));
 if(l>r||u>d)return;
 b=b-a;c=c-a;float det=b.x*c.y-c.x*b.y;if(abs(det)<.0001)return;
 float inv=1/det;
 for(int y=u;y<=d;y++)for(int x=l;x<=r;x++){
 float m=((x-a.x)*c.y-(y-a.y)*c.x)*inv,n=(b.x*(y-a.y)-b.y*(x-a.x))*inv;
 if(m<0||n<0||m+n>1)continue;
 int i=y*W+x;float z=a.z+m*b.z+n*c.z;
 if(z>depth[i]){depth[i]=z;put(i,col);}
 }}
void camera(float a,float e,float dist,V target={},float roll=0){
 V dir=V{cosf(e),0,sinf(e)}.rz(a);eye=target+dir*dist;fw=dir*(-1);right=V{0,1,0}.rz(a);up=right.cross(fw);right=right*cosf(roll)+up*sinf(roll);up=right.cross(fw);}
void object(int type,V offset,float bank,float yaw,float scale){
 V sun=V{.5,-.48,.77}.unit();
 for(auto &q:mesh){
 if((type==0?q.g>1:q.g!=type))continue;
 V p[3];for(int j=0;j<3;j++){V a=q.p[j];if(q.g==1)a=a.rx(t*36);p[j]=a.rx(bank).rz(yaw)*scale+offset;}
 V n=(p[1]-p[0]).cross(p[2]-p[0]).unit(),v=(eye-p[0]).unit();if(n.dot(v)<0)n=n*(-1);
 float k=sat(n.dot(sun)),h=sat(n.dot((sun+v).unit())),rim=1-sat(n.dot(v));
 V base=color(q.c);if(t>=35&&t<40&&q.c==0xff5125)base=color(p[0].y>0?0xff8822:0x15ba78);
 V shade=base*(.43+.19*n.z+.49*k)+V{6,17,30}*(1-k)+V{255,239,205}*(.42*powf(h,38))+V{90,170,205}*(.52*rim*rim*rim);
 if(q.c==0x10d4ff||q.c==0x14c2e2)shade=base;
 if(q.g==3&&p[0].z>-.99)shade=shade*.85;
 tri(project(p[0]),project(p[1]),project(p[2]),shade);
 }}
void back(int mode){
 float drift=t*.18f;
 for(int y=0;y<H;y+=2)for(int x=0;x<W;x+=2){
 float X=(x-540)/1080.f,Y=(y-960)/1080.f;
 V ray=fw+right*(X*.706f)-up*(Y*.706f);
 float z=ray.z;float rr=X*X+Y*Y;
 V c;
 if(mode==1){
 c=mix(color(0x34677c),color(0x031020),rr*1.35+.14-Y*.48);
 if(rng(x,y)>.99978)c=c+V{85,127,151};
 }else if(mode==2){
 float d=sqrtf(X*X+(Y-1.42f)*(Y-1.42f));
 c=mix(color(0x02081c),color(0x245790),expf(-8*abs(d-1.3f)));
 if(rng(x,y)>.998)c=c+V{140,150,156}*rng(x+9,y);
 if(d<1.31){
 float a=noise(X*12+drift,Y*23)+.45*noise(X*34+drift*3,Y*60)+.22*noise(X*99+drift*7,Y*135);
 c=mix(color(0x145884),color(0xf5fcff),2*(a-.71));}
 c=c+V{118,201,255}*expf(-42*abs(d-1.31f));
 }else{
 bool warm=t>44.5||t<2.8;
 float a=ray.x+drift,b=ray.y;
 float v=noise(a*3,b*3)+.46*noise(a*9,b*9)+.22*noise(a*21,b*21)+.09*noise(a*58,b*58);
 float mountain=-.08+.16*(v-.62);
 V fog=warm?color(0xffc287):color(0xf5edda);
 c=mix(fog,warm?color(0x544569):color(0x166a9b),.16+z*1.56);
 c=mix(c,color(0xfff5e5),sat((v-.86)*2)*.6);
 if(z<mountain){
 float u=ray.x/(-z+.24)+drift*2,w=ray.y/(-z+.24);
 float f=noise(u*2,w*2)+.42*noise(u*6,w*6)+.19*noise(u*18,w*18)+.08*noise(u*49,w*49);
 V land=mix(warm?color(0x28233b):color(0x0c3447),warm?color(0xc06d41):color(0x96aaa0),f-.36);
 land=mix(land,color(0xcee0ed),sat((f-1.06)*5));
 c=mix(fog,land,.24+1.45*(mountain-z));}
 if(z<-.15){
 float u=-ray.x/z+drift,w=-ray.y/z;
 float f=noise(u*3,w*3)+.41*noise(u*9,w*9)+.19*noise(u*26,w*26)+.08*noise(u*90,w*90);
 c=mix(c,warm?color(0xffceac):color(0xf4fcff),sat((f-.76)*4)*sat((-z-.15)*4));}
 if(warm){float s=(X+.25)*(X+.25)+(z-.13)*(z-.13);c=c+V{130,91,43}*(.014/(.01+s)+sat((.003-s)*1700));}
 }
 c=c*(1-.19*rr);int i=y*W+x;put(i,c);put(i+1,c);put(i+W,c);put(i+W+1,c);
 }}
void draw(int number){
 t=number/30.f;int mode=0;float bank=.22*sinf(1.6*t),yaw=0;V pos={};
 if(t<2.8)camera(-.62+.33*t,.29+.14*t,5.3+1.52*t,{},-.24);
 else if(t<7.5)camera(-1.85+.28*(t-2.8),.31+.14*sinf(t),8.2-.38*(t-2.8),{},.19);
 else if(t<12){mode=1;camera(-1.7+.39*(t-7.5),.39,6.6+.4*(t-7.5),{},-.28);}
 else if(t<15.35){camera(-.42,1.39,9.5);yaw=(t-12)*1.55;pos=V{0,-1.14,0}.rz(yaw);bank=.36;}
 else if(t<18.15){mode=1;camera(-2.13-.33*(t-15.35),.29,2.97+.26*cosf(t),{-1.56,0,0});bank=0;}
 else if(t<21.4){mode=2;camera(-1.85+.18*(t-18),.71,7.7);bank=.26;pos.z=.38;}
 else if(t<25){camera(-.63+.21*(t-21.4),-.24,2.36-.35*(t-21.4),{1.57,0,0});}
 else if(t<30){mode=1;camera(.47-.49*(t-25),.52,8.8-.53*(t-25),{},.45);}
 else if(t<35){mode=1;camera(-1.7,.63,6+(t-30)*1.36,{},.3);bank=-.32;}
 else if(t<40){mode=1;camera(-2.25+.46*(t-35),.44,8.7-.33*(t-35),{0,0,-.17});bank=0;}
 else if(t<44.5){camera(.1,1.48,13.4);yaw=(t-40)*1.39;pos=V{0,-2.24,0}.rz(yaw);bank=.46;}
 else camera(-2.6-.1*(t-44.5),.12+.057*(t-44.5),6.3+2.1*(t-44.5),{},-.12);
 back(mode);
 if(t>=35&&t<40)object(3,{},0,0,1);
 if(t<32.0||t>=35)object(mode==2?2:0,pos,bank,yaw,1);
 if(t>=44.5|| (t>=2.8&&t<7.5))for(int s:{-1,1})object(0,{(t>44?5.f:-6.f),s*4.3f,s*1.18f},bank+.1*s,0,.78);
 if(t>=32.0&&t<35){
 float a=(t-32.0)*.65;
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){
 float u=(x-540)/540.f,v=(y-936)/540.f,r=sqrtf(u*u+v*v),w=atan2f(v,u);
 float f=noise(4*u,4*v+a)+.51*noise(15*u,15*v+a*2)+.28*noise(32*u,32*v+a);
 float l=a*.96f+.03f,edge=r/l;
 float e=expf(-a*1.4)*(.8/(.1+edge*edge)+1.8*sat((f-edge)*2.2)+1.6*expf(-55*abs(r-l))+.68*powf(rng(int(220*w),4),9)*sat(2-edge));
 V c=color(0x071428)+V{255,102,22}*e+V{0,80,110}*sat(e-1.2);
 if(rng(int(w*450),5)>.96&&abs(edge-rng(int(w*450),6)*2)<.045)c=c+V{255,147,63}*sat(2-a);
 put(y*W+x,c);
 }}
 }
};
int main(int argc,char**argv){if(argc!=4)return 2;ifstream s("mesh.bin",ios::binary);Tri q;while(s.read((char*)&q,sizeof q))mesh.push_back(q);
int first=atoi(argv[1]),last=atoi(argv[2]),step=atoi(argv[3]);
if(mesh.empty()||step<=0||first<0||first>=last)return 2;
#pragma omp parallel for ordered schedule(dynamic,1) num_threads(6)
for(int i=first;i<last;i+=step){Frame f;f.draw(i);
#pragma omp ordered
fwrite(f.pix.data(),1,f.pix.size(),stdout);
}}
