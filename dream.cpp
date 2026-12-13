#include <cmath>
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <random>
using namespace std;
constexpr int W=1280,H=720;
struct C{
float r,g,b;
C operator+(C a)const{return {r+a.r,g+a.g,b+a.b};}
C operator*(float k)const{return {r*k,g*k,b*k};}
};
C ink{6,12,20},paper{255,234,194},red{255,61,29},a[H][W];
unsigned char out[H][W][3],title[H][W];
float cloud[1024][2048],rnd[65536],t;
float sat(float x){return clamp(x,0.f,1.f);}
float S(float x){x=sat(x);return x*x*(3-2*x);}
float rise(float l,float h){return S((t-l)/(h-l));}
C mix(C a,C b,float k){return a*(1-k)+b*k;}
float R(int i){return rnd[i&65535];}
void dot(int x,int y,C c,float f=1){if(unsigned(x)<W&&unsigned(y)<H)a[y][x]=mix(a[y][x],c,sat(f));}
void line(float x,float y,float X,float Y,C c,float f){
int n=1+max(abs(X-x),abs(Y-y));
for(int i=0;i<=n;i++){
float u=x+(X-x)*i/n,v=y+(Y-y)*i/n;int j=floor(u),k=floor(v);u-=j;v-=k;
dot(j,k,c,f*(1-u)*(1-v));dot(j+1,k,c,f*u*(1-v));dot(j,k+1,c,f*(1-u)*v);dot(j+1,k+1,c,f*u*v);}
}
void ball(float x,float y,float r,C c){
for(int j=max(0,int(y-r-1));j<=min(H-1,int(y+r+1));j++)
for(int i=max(0,int(x-r-1));i<=min(W-1,int(x+r+1));i++){
float u=(i-x)/r,v=(j-y)/r,d=u*u+v*v;
if(d>1.2+1/r)continue;
float l=sat(.76f*u-.43f*v+.31f*sqrtf(sat(1-d)));
dot(i,j,ink*.55+c*(.07+.65*l+.53*S((d-.77)*5))+paper*(.65*powf(l,18)),(1-d)*r*.5+.5);}
}
void bird(float x,float y,float w,float phase,float roll,C c){
float co=cosf(roll),si=sinf(roll);
auto p=[&](float u,float v,float U,float V,C col){
line(x+w*(u*co-v*si),y+w*(u*si+v*co),x+w*(U*co-V*si),y+w*(U*si+V*co),col,1);};
for(int s:{-1,1}){
float b=sinf(phase+s*.14),h=-.22-.36*b,k=-.74*sinf(phase-.65)-.1;
int n=3+w*1.65;
for(int j=0;j<n;j++){
float u=float(j)/n;
C col=mix(c,c*(s==1?.48:.72),u);
p(s*u*.43,h*u,s*(.17+.26*u),.24+(h-.24)*u,col);
p(s*(.17+.26*u),.24+(h-.24)*u,s*(.84+.14*cosf(phase)),k,col*(.65+.31*b));}
p(0,0,s*.43,h,c);p(s*.43,h,s*(.84+.14*cosf(phase)),k,c);}
}
void frame(){
int cuts[]={0,15,29,43,57,70,83,98,110,122,132,140,146,151,158,173,186,192};
int m=upper_bound(cuts,cuts+18,t)-cuts-1;
float f=(t-cuts[m])/(cuts[m+1]-cuts[m]),e=S(f),hot=rise(30,84)*(1-rise(151,174)),storm=rise(87,141)*(1-rise(151,159));
float horizon[]={540,610,430,495,510,350,545,305,460,630,375,515,335,485,430,540,540};
float sx[]={640,980,492,785,640,330,910,510,640,620,415,820,640,640,640,640,640};
float radius[]={41,205,75,141,86,102,218,69,310,480,137,245,74,380,105,41,41};
if(m>=15){f=(t-158)/28;e=S(f);}float hor=horizon[m]+22*sinf(f*3),cx=sx[m]+(m%2?1:-1)*45*(e-.5),r=radius[m]*(1+.12*e),cy=hor-r*(.15+1.18*hot)-48-40*f;
if(m>=15||m==0)cx=640;
C sky=mix({19,38,54},{127,39,35},hot),mist=mix({128,161,165},{255,177,105},hot);
for(int y=0;y<H;y++){
C bg=mix(sky, mist,S((y+130)/(hor+150)));
for(int x=0;x<W;x++){
float d=hypotf(x-cx,y-cy)/r,smoke=cloud[(y+int(t*2))&1023][(x+int(t*8))&2047];
C b=bg*(.64+.54*smoke)+red*(hot*.46/(.25+d*d));
float eclipse=hypotf(x-cx-r*(2.6-2.6*rise(81,121)+2.6*rise(141,158)),y-cy+.06*r)/r;
C disc=mix(red,paper,.17+.65*hot);
disc=mix(disc,ink+sky*.21,sat((.983-eclipse)*r));
a[y][x]=mix(b,disc*(.78+.34*smoke),sat((1-d)*r+.5));}}
 // back ranks
float freefall=rise(28,42)*(1-rise(158,172));
if(m<=4||m>=15){
if(m>=15)e=S((t-158)/28);float zoom=m==1?4+e:m==2?1.9-e*.4:m==3?2.4:1+.25*e;
for(int j=5;j>=0;j--){
float z=zoom/(1+j*.68),step=114*z;
for(int i=-60;i<=60;i++){
bool solo=i==0&&j==0;
float ang=.34*sinf(3.141593*t+(solo?freefall*(t-28)*.8:0));
float x=640+step*i+(m==1?350*(f-.5):0)+160*z*ang;
float y=hor-(105+30*j)*z-260*z*(1-cosf(ang));
if(solo&&m>=15){bird(640+38*sinf(t*.54),hor-17-160*rise(158,178),28,4*t-2*powf(max(0.f,t-172),2)/14,.1,red);continue;} if(solo){x+=freefall*135*sinf(t*.51);y+=(hor-y-17)*freefall;}
if(x<-120||x>1400)continue;
float fade=1-rise(43+j,54+j)+rise(159+j,171+j);
C c=solo?red:mix({139,160,161},ink,j*.15);
line(x,y,x-ang*680,-10,ink,fade*(solo?1-freefall:.83));
if(solo)fade=1-rise(51,57);if(fade>.01)ball(x,y,(solo?23:19)*z*fade,c);
}}
}
float lift=rise(51,102)*(1-rise(150,161));
for(int i=0;i<1700*lift;i++){
float z=.12+R(i)*.88,u=fmodf(R(i+1)+t*(.012+.035*z),1.f);
float y=hor-lift*(178+R(i+9)*125+109*sinf(u*7+t*.39+i%3*.8)+storm*130*cosf(i+t));
bird(u*1400-60,y,1+z*z*z*9,t*(3+z*3)+i,.35*cosf(u*7+t*.39)+storm*sinf(i+t),i%16?mix(sky,ink,z):paper);
}
 // engraved waves
float wind=1+storm*3;
for(int j=0;j<175;j++){
float z=j/175.f,v=z*z,base=hor+v*(800-hor),amp=(3+v*42)*wind;
float phase=t*(1.3+v)+j*.32+3*sinf(j*.067+t*.41);
float last=0;
for(int x=0;x<W;x++){
float u=(x+f*180)/(52+v*142);
float wave=.53*sinf(u+phase)+.27*sinf(u*2.7-phase*.71+j*.2)+.13*sinf(u*6.3+phase*1.42)+.07*sinf(u*13-phase*2);
float y=base+wave*amp;
float l=sat(.5-wave),ref=sat(1.3-abs(x-cx+wave*120)/(r+45+v*120));
C b=mix(sky*.94,ink,.45+.55*z)+mist*(l*.13*(1-z));
int h=max(0,int(y));
for(int k=h;k<min(H,h+int(amp*.56+14));k++)a[k][x]=b;
float glint=sat((last-wave)*55+.25)*(.23+.77*l);
C g=mix(mist,red+paper*(.7*hot),ref);
dot(x,h,g,glint*(1-(y-floorf(y))));dot(x,h+1,g,glint*(y-floorf(y)));
last=wave;}}
if(m>=3&&m<=14){
float w[]={0,0,0,19,24,42,169,30,84,275,53,131,24,190,31};
float x=640+285*sinf(t*.29),y=hor-78-lift*(126+74*cosf(t*.48));
if(m==3||m==4){x=640+135*sinf(t*.51);y=hor-17-150*rise(53,70);} if(m==14){y=hor-200*(1-e);x=x*(1-e)+640*e;}
bird(x,y,w[m]*(.69+.42*e)*rise(51,57),t*4.1,.43*cosf(t*.76),red+paper*.17);}
float fade=rise(0,3)*(1-rise(182,186)),txt=rise(186,187)*(1-rise(190,192));
for(int y=0;y<H;y++)for(int x=0;x<W;x++){
float u=(x-640)/820.f,v=(y-360)/590.f;
C c=a[y][x]*(fade*(1-.39*(u*u+v*v)))+paper*(txt*title[y][x]/255.f)+C{1,1,1}*((R(x+y*1279+int(t*24)*967)-.5)*6*fade);
int k=0;for(float b:{c.r,c.g,c.b})out[y][x][k++]=clamp(int(b),0,255);}
fwrite(out,1,sizeof out,stdout);
}
int main(int argc,char**argv){
mt19937 gen(43);for(float &x:rnd)x=gen()/4294967296.;
fread(title,1,sizeof title,fopen("title.raw","rb"));
for(int n=2;n<=256;n*=2)for(int y=0;y<1024;y++)for(int x=0;x<2048;x++){
int i=x/n,j=y/n;
float u=S(float(x%n)/n),v=S(float(y%n)/n);
auto row=[&](int k){int b=(k%(1024/n))*173;return R(b+i)*(1-u)+u*R(b+(i+1)%(2048/n));};
cloud[y][x]+=(row(j)*(1-v)+row(j+1)*v)*powf(n,.48)*.021;}
for(int i=atoi(argv[1]);i<atoi(argv[2]);i+=atoi(argv[3])){t=i/24.f;frame();}
}
