// T-PicoC3 RP2040. Earle Philhower Arduino-Pico core, Adafruit GFX/ST7789, ArduinoJson 7.
// Core 0 draws the animation; core 1 runs Wi-Fi/HTTP through the C3's factory ESP-AT (net.h).
#include <Arduino.h>
#include <SPI.h>
#include <EEPROM.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <Fonts/FreeSansBold9pt7b.h>
#include <Fonts/FreeSansBold12pt7b.h>
#include <Fonts/FreeSansBold18pt7b.h>
#include <Fonts/FreeSerifBold9pt7b.h>
#include <Fonts/FreeSerifBold12pt7b.h>
#include <Fonts/FreeSerifBold18pt7b.h>
#include <Fonts/FreeMonoBold9pt7b.h>
#include <Fonts/FreeMonoBold12pt7b.h>
#include <Fonts/FreeMonoBold18pt7b.h>
#include <Fonts/Org_01.h>
#include "config.h"
#include "net.h"
#include <math.h>
#include <hardware/clocks.h>
constexpr int LCD_CS=5,LCD_DC=1,LCD_RST=0,LCD_BL=4,LCD_PWR=22,BTN1=6,BTN2=7;
constexpr int W=240,H=135;
Adafruit_ST7789 lcd(&SPI,LCD_CS,LCD_DC,LCD_RST);
GFXcanvas16 frame(W,H);
ClipConfig active;
uint32_t began=0,lastFrame=0,spiUs=0;
bool screenOn=true;
void brightness(){analogWrite(LCD_BL,screenOn?map(active.eco?min(20,int(active.brightness)):int(active.brightness),0,100,0,255):0);}
// Flash-backed settings (Philhower EEPROM emulation in the last flash sector).
struct Stored{uint32_t magic;char ssid[24];char pass[16];char config[384];uint32_t sum;} st;
constexpr uint32_t storedMagic=0x43433031;
extern "C" uint8_t _EEPROM_start;
uint32_t checksum(const void *s){uint32_t h=2166136261u;auto p=(const uint8_t*)s;for(size_t i=0;i<offsetof(Stored,sum);i++)h=(h^p[i])*16777619u;return h;}
// Commit, then read the flash sector back to confirm the write.
bool store(){st.sum=checksum(&st);EEPROM.put(0,st);return EEPROM.commit()&&memcmp(&_EEPROM_start,&st,sizeof st)==0;}
bool saveConfig(const ClipConfig &c){
  String s=configString(c);
  if(!s.length()||s.length()>=sizeof st.config)return false;
  if(s==st.config)return true; // identical save: no flash wear
  Stored old=st;strcpy(st.config,s.c_str());
  if(store())return true;
  st=old;return false;
}
void loadStored(){
  EEPROM.begin(sizeof(Stored));EEPROM.get(0,st);
  bool ok=st.magic==storedMagic&&st.sum==checksum(&st)&&strnlen(st.pass,sizeof st.pass)>=8&&strnlen(st.ssid,sizeof st.ssid)<sizeof st.ssid&&strnlen(st.config,sizeof st.config)<sizeof st.config;
  JsonDocument d;
  if(ok&&!deserializeJson(d,st.config)&&parseConfig(d.as<JsonVariantConst>(),active))return;
  // First boot or corrupt sector: new random AP name/password, default design.
  const char *hex="0123456789abcdef";
  String id="CyberClip-",pw;
  for(int i=0;i<4;i++)id+=hex[rp2040.hwrand32()&15];
  for(int i=0;i<12;i++)pw+=hex[rp2040.hwrand32()&15];
  memset(&st,0,sizeof st);st.magic=storedMagic;
  strcpy(st.ssid,id.c_str());strcpy(st.pass,pw.c_str());
  active=ClipConfig();strcpy(st.config,configString(active).c_str());
  if(!store())Serial.println("flash store failed");
}
void applyPending(){
  if(Net::pendingState!=1)return;
  mutex_enter_blocking(&clipLock);ClipConfig c=Net::pendingCfg;mutex_exit(&clipLock);
  bool ok=saveConfig(c);
  if(ok){
    active=c;began=millis();brightness();
    mutex_enter_blocking(&clipLock);Net::savedJson=st.config;mutex_exit(&clipLock);
  }
  Net::pendingState=ok?2:3;
}
void showWifi(){
  lcd.fillScreen(0);lcd.setTextSize(2);lcd.setTextColor(0xffff,0);
  lcd.setCursor(4,6);lcd.print("Wi-Fi:");lcd.setCursor(4,28);lcd.print(st.ssid);
  lcd.setCursor(4,56);lcd.print("Clave:");lcd.setCursor(4,78);lcd.print(st.pass);
  lcd.setCursor(4,110);lcd.print("192.168.4.1");
}
// ASCII-art scenes draw on a 40 x 16 grid of 6 x 8 px cells.
constexpr int GW=40,GH=16;
const char ramp[]=" .:-=+*#%@";
uint32_t rng=0x1234567;
uint32_t rnd(){rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;return rng;}
uint16_t mix(uint16_t a,uint16_t b,int k){ // k=255 -> a, k=0 -> b
  k=constrain(k,0,255);
  int r=((a>>11)*k+(b>>11)*(255-k))/255,g=(((a>>5)&63)*k+((b>>5)&63)*(255-k))/255,bl=((a&31)*k+(b&31)*(255-k))/255;
  return r<<11|g<<5|bl;
}
// Glyph columns of the built-in 5x7 font, captured once at boot so cells blit straight into the canvas.
uint8_t glyph[95][5];
void buildGlyphs(){
  GFXcanvas1 g(6,8);
  for(int c=32;c<127;c++){g.fillScreen(0);g.drawChar(0,0,c,1,0,1);for(int x=0;x<5;x++){uint8_t b=0;for(int y=0;y<8;y++)if(g.getPixel(x,y))b|=1<<y;glyph[c-32][x]=b;}}
}
void cell(int cx,int cy,char c,uint16_t col){
  if(c<=32||c>126||cx<0||cx>=GW||cy<0||cy>=GH)return;
  uint16_t *p=frame.getBuffer()+(3+cy*8)*W+cx*6;
  for(int x=0;x<5;x++)for(uint8_t b=glyph[c-32][x],y=0;b;b>>=1,y++)if(b&1)p[y*W+x]=col;
}
// 256-step sine table: plasma needs ~2000 sines per frame.
float sinT[256];
inline float fsin(float a){return sinT[int(a*40.743665f)&255];}
void asciiLevel(int cx,int cy,float v,uint16_t fg,uint16_t bg){ // v in 0..1
  int l=constrain(int(v*9.99f),0,9);if(l)cell(cx,cy,ramp[l],l>=8?mix(0xffff,fg,90):mix(fg,bg,70+l*20));
}
void donut(float t,uint16_t fg,uint16_t bg){
  static float zb[GW*GH];static int8_t lum[GW*GH];
  for(int i=0;i<GW*GH;i++){zb[i]=0;lum[i]=-1;}
  // Sample angles fixed (17 x 53, enough for a 40 x 16 grid): sines/cosines computed once.
  static float sj[17],cj[17],si[53],ci[53];static bool ready=false;
  if(!ready){for(int k=0;k<17;k++){sj[k]=sinf(k*.37f);cj[k]=cosf(k*.37f);}for(int k=0;k<53;k++){si[k]=sinf(k*.12f);ci[k]=cosf(k*.12f);}ready=true;}
  float cA=cosf(t),sA=sinf(t),cB=cosf(t*.5f),sB=sinf(t*.5f);
  for(int jj=0;jj<17;jj++){
    float ct=cj[jj],st=sj[jj],h=ct+2;
    for(int ii=0;ii<53;ii++){
      float sp=si[ii],cp=ci[ii],D=1/(sp*h*sA+st*cA+5),q=sp*h*cA-st*sA;
      int x=20+int(16*D*(cp*h*cB-q*sB)),y=8+int(12*D*(cp*h*sB+q*cB)),o=x+GW*y;
      int N=int(8*((st*sA-sp*ct*cA)*cB-sp*ct*sA-st*cA-cp*ct*sB));
      if(x>=0&&x<GW&&y>=0&&y<GH&&D>zb[o]){zb[o]=D;lum[o]=N>0?N:0;}
    }
  }
  const char *shade=".,-~:;=!*#$@";
  for(int i=0;i<GW*GH;i++)if(lum[i]>=0)cell(i%GW,i/GW,shade[lum[i]],mix(fg,bg,90+lum[i]*15));
}
void fire(float t,uint16_t fg,uint16_t bg){
  static uint8_t heat[GW*(GH+1)];static float last=0;
  for(int x=0;x<GW;x++)heat[GH*GW+x]=rnd()%4?36:14; // fuel row; random dips shape flame tongues
  int steps=constrain(int((t-last)*20),0,4);if(steps)last=t;
  while(steps--)for(int i=0;i<GW*GH;i++){
    int r=rnd()%3,src=i+GW,dst=i-r+1;
    int cool=rnd()%4; // ~1.5 per row: tips fade near the top of the 16 rows
    if(dst>=0&&dst<GW*GH)heat[dst]=heat[src]>cool?heat[src]-cool:0;
  }
  for(int i=0;i<GW*GH;i++)asciiLevel(i%GW,i/GW,heat[i]/36.f,fg,bg);
}
void plasma(float t,uint16_t fg,uint16_t bg){
  for(int y=0;y<GH;y++)for(int x=0;x<GW;x++){
    float v=fsin(x*.22f+t)+fsin(y*.45f-t*1.3f)+fsin((x+y*2)*.13f+t*.7f);
    asciiLevel(x,y,(v+3)/6,fg,bg);
  }
}
void matrixRain(float t,uint16_t fg,uint16_t bg){
  for(int x=0;x<GW;x++){
    float sp=4+(x*7%5),len=6+x*3%7;
    int head=int(fmodf(t*sp+x*13,GH+len));
    for(int k=0;k<len;k++){
      int y=head-k;if(y<0||y>=GH)continue;
      char c=33+(x*31+y*17+int(t*6)*(k==0?7:1))%94;
      cell(x,y,c,k==0?mix(0xffff,fg,150):mix(fg,bg,255-k*200/int(len)));
    }
  }
}
// Classic scenes redrawn as animated ASCII art (same grid as donut/fire/plasma). Mirrored in docs/index.html.
uint32_t hash2(uint32_t a,uint32_t b){uint32_t x=a*374761393u+b*668265263u;x=(x^(x>>13))*1274126177u;return x^(x>>16);}
float pmod(float a,float m){a=fmodf(a,m);return a<0?a+m:a;}
void sprite(int cx,int cy,const char *const *rows,int n,uint16_t col){for(int r=0;r<n;r++)for(int c=0;rows[r][c];c++)cell(cx+c,cy+r,rows[r][c],col);}
const uint16_t accent=0xf9f1;
void twinkles(float t,uint16_t fg,int n,int skipFrom,int skipTo){
  for(int i=0;i<n;i++){
    int x=hash2(i,1)%GW,y=hash2(i,2)%GH;if(x>=skipFrom&&x<=skipTo)continue;
    int l=constrain(int(1.5f+1.5f*sinf(t*2+i*1.3f)),0,2);
    cell(x,y,".+*"[l],mix(0xffff,fg,70+l*60));
  }
}
// "3D" ASCII, like the donut: 2D signed-distance shapes inflated into domes and lit by a moving light.
// The RP2040 has no FPU (sampling the fields every frame cost up to 440 ms), so each shape variant is
// baked once into normals + a half-cell silhouette mask, and a frame only relights and blits it.
float LX,LY,LZ;
void setLight(float t){float a=t*.5f;LX=cosf(a)*.5f;LY=-.45f;LZ=.8f;float n=1/sqrtf(LX*LX+LY*LY+LZ*LZ);LX*=n;LY*=n;LZ*=n;}
uint16_t litColor(float lum,uint16_t col,uint16_t bg){return lum>.8f?mix(0xffff,col,int((lum-.8f)*900)):mix(col,bg,50+int(lum*256));}
void shadeLum(int cx,int cy,float lum,uint16_t col,uint16_t bg){lum=constrain(lum,0.f,1.f);cell(cx,cy,ramp[1+int(lum*8.99f)],litColor(lum,col,bg));}
// Glyph at any pixel position (sprites move smoothly instead of cell by cell).
void glyphAt(int px,int py,char c,uint16_t col){
  if(c<=32||c>126)return;
  uint16_t *buf=frame.getBuffer();
  for(int x=0;x<5;x++){int X=px+x;if(X<0||X>=W)continue;for(uint8_t b=glyph[c-32][x],y=0;b;b>>=1,y++){int Y=py+y;if((b&1)&&Y>=0&&Y<H)buf[Y*W+X]=col;}}
}
void slotAt(int px,int py,char c,uint16_t col,uint16_t fill){frame.fillRect(px,py,6,8,fill);glyphAt(px,py,c,col);}
constexpr int ARENA_CELLS=4096,SCRATCH_CELLS=400,SLOTS=48;
struct Bake{int16_t off;uint8_t w,h;};
int8_t arena[ARENA_CELLS*4],scratch[SCRATCH_CELLS*4];int arenaUsed;Bake bakes[SLOTS];
void resetBakes(){arenaUsed=0;for(auto &b:bakes)b.off=-1;}
// Per cell: normal x,y,z (×127) and a mask (bits 0-3 silhouette quarters, bit 4 lit glyph). f is centred at 0,0.
void bakeInto(int8_t *out,float (*f)(float,float),int w,int h,float soft){
  for(int cy=0;cy<h;cy++)for(int cx=0;cx<w;cx++){
    int8_t *o=out+(cy*w+cx)*4;o[3]=0;
    float px=(cx-w*.5f)*6,py=(cy-h*.5f)*8,x=px+3,y=py+4,d=f(x,y);
    if(d>6)continue; // quarter samples lie within 3.2 px of the centre; margin covers the approximate ellipse fields
    for(int q=0;q<4;q++)if(f(px+(q&1)*3+1.5f,py+(q>>1)*4+2)<0)o[3]|=1<<q;
    if(d>0)continue;
    float gx=(f(x+2,y)-d)*.5f,gy=(f(x,y+2)-d)*.5f,e=fminf(1,-d/soft),k=1-e,nx=gx*k,ny=gy*k,nz=e+.25f,n=127/sqrtf(nx*nx+ny*ny+nz*nz);
    o[0]=int8_t(nx*n);o[1]=int8_t(ny*n);o[2]=int8_t(nz*n);o[3]|=16;
  }
}
// Draws variant `slot` of a shape centred at (X,Y), baking it on first use; rx/ry are its half extents.
void lit(int slot,float (*f)(float,float),float rx,float ry,float soft,float X,float Y,uint16_t col,uint16_t bg){
  int w=int(rx*2/6)+2,h=int(ry*2/8)+2;int8_t *data;
  if(slot>=0&&slot<SLOTS&&bakes[slot].off>=0)data=arena+bakes[slot].off*4;
  else if(slot>=0&&slot<SLOTS&&arenaUsed+w*h<=ARENA_CELLS){bakes[slot]={int16_t(arenaUsed),uint8_t(w),uint8_t(h)};data=arena+arenaUsed*4;arenaUsed+=w*h;bakeInto(data,f,w,h,soft);}
  else if(w*h<=SCRATCH_CELLS){data=scratch;bakeInto(data,f,w,h,soft);} // out of arena: correct but slow
  else return;
  int ox=int(floorf(X-w*3+.5f)),oy=int(floorf(Y-h*4+.5f));uint16_t under=mix(col,bg,70);
  for(int cy=0;cy<h;cy++)for(int cx=0;cx<w;cx++){
    const int8_t *o=data+(cy*w+cx)*4;if(!o[3])continue;
    int px=ox+cx*6,py=oy+cy*8;
    for(int q=0;q<4;q++)if(o[3]&1<<q)frame.fillRect(px+(q&1)*3,py+(q>>1)*4,3,4,under);
    if(o[3]&16){float l=fminf(1,.22f+.78f*fmaxf(0,(o[0]*LX+o[1]*LY+o[2]*LZ)*(1/127.f)));glyphAt(px,py,ramp[1+int(l*8.99f)],litColor(l,col,bg));}
  }
}
// Lit sphere with optional craters; lx/ly/lz must be normalized.
void sphere(float sx,float sy,float r,float lx,float ly,float lz,uint16_t col,uint16_t bg,bool craters){
  static const float cr[][3]={{-.35f,-.2f,.2f},{.25f,.3f,.17f},{.1f,-.45f,.12f},{-.15f,.45f,.1f}};
  int c0=max(0,int((sx-r)/6)),c1=min(GW-1,int((sx+r)/6)),r0=max(0,int((sy-r-3)/8)),r1=min(GH-1,int((sy+r-3)/8));
  uint16_t under=mix(col,bg,35);
  for(int cy=r0;cy<=r1;cy++)for(int cx=c0;cx<=c1;cx++){
    int px=cx*6,py=3+cy*8;
    for(int q=0;q<4;q++){float u=(px+(q&1)*3+1.5f-sx)/r,v=(py+(q>>1)*4+2-sy)/r;if(u*u+v*v<1)frame.fillRect(px+(q&1)*3,py+(q>>1)*4,3,4,under);}
    float dx=(px+3-sx)/r,dy=(py+4-sy)/r,q=dx*dx+dy*dy;if(q>1)continue;
    float lum=dx*lx+dy*ly+sqrtf(1-q)*lz;
    if(craters)for(auto &c:cr){float u=dx-c[0],v=dy-c[1];if(u*u+v*v<c[2]*c[2])lum*=.55f;}
    shadeLum(cx,cy,lum<0?.06f:lum,col,bg);
  }
}
float sdCircle(float x,float y,float r){return sqrtf(x*x+y*y)-r;}
float sdBox(float x,float y,float bx,float by,float r){float qx=fabsf(x)-bx+r,qy=fabsf(y)-by+r,ox=fmaxf(qx,0),oy=fmaxf(qy,0);return sqrtf(ox*ox+oy*oy)+fminf(fmaxf(qx,qy),0)-r;}
float sdEllipse(float x,float y,float a,float b){return (sqrtf(x*x/(a*a)+y*y/(b*b))-1)*fminf(a,b);}
float smin(float a,float b,float k){float h=fmaxf(k-fabsf(a-b),0)/k;return fminf(a,b)-h*h*k*.25f;}
float sdTri(float px,float py,float ax,float ay,float bx,float by,float cx,float cy){
  float e0x=bx-ax,e0y=by-ay,e1x=cx-bx,e1y=cy-by,e2x=ax-cx,e2y=ay-cy;
  float v0x=px-ax,v0y=py-ay,v1x=px-bx,v1y=py-by,v2x=px-cx,v2y=py-cy;
  float h0=constrain((v0x*e0x+v0y*e0y)/(e0x*e0x+e0y*e0y),0.f,1.f),h1=constrain((v1x*e1x+v1y*e1y)/(e1x*e1x+e1y*e1y),0.f,1.f),h2=constrain((v2x*e2x+v2y*e2y)/(e2x*e2x+e2y*e2y),0.f,1.f);
  float q0x=v0x-e0x*h0,q0y=v0y-e0y*h0,q1x=v1x-e1x*h1,q1y=v1y-e1y*h1,q2x=v2x-e2x*h2,q2y=v2y-e2y*h2;
  float s=e0x*e2y-e0y*e2x>0?1:-1;
  float dd=fminf(fminf(q0x*q0x+q0y*q0y,q1x*q1x+q1y*q1y),q2x*q2x+q2y*q2y);
  float ss=fminf(fminf(s*(v0x*e0y-v0y*e0x),s*(v1x*e1y-v1y*e1x)),s*(v2x*e2y-v2y*e2x));
  return -sqrtf(dd)*(ss>0?1:-1);
}
// Heart of height ~1 with its tip at the origin, y up (Inigo Quilez's exact SDF).
float sdHeart(float x,float y){
  x=fabsf(x);
  if(y+x>1){float dx=x-.25f,dy=y-.75f;return sqrtf(dx*dx+dy*dy)-.35355f;}
  float b=y-1,m=.5f*fmaxf(x+y,0),c=x-m,e=y-m;
  return sqrtf(fminf(x*x+b*b,c*c+e*e))*(x-y>0?1:-1);
}
// Five-pointed star (Inigo Quilez's sdStar5), rf = inner/outer radius ratio.
float sdStar5(float px,float py,float r,float rf){
  const float k1x=.809017f,k1y=-.587785f,k2x=-k1x,k2y=k1y;
  px=fabsf(px);float d=2*fmaxf(k1x*px+k1y*py,0);px-=d*k1x;py-=d*k1y;
  d=2*fmaxf(k2x*px+k2y*py,0);px-=d*k2x;py-=d*k2y;px=fabsf(px);py-=r;
  float bx=-rf*k1y,by=rf*k1x-1,h=constrain((px*bx+py*by)/(bx*bx+by*by),0.f,r),qx=px-bx*h,qy=py-by*h;
  return sqrtf(qx*qx+qy*qy)*(py*bx-px*by>0?1:-1);
}
int phase(float v,int n){return constrain(int(v*n),0,n-1);} // v in 0..1 -> one of n baked variants
const float SK=1.15f; // skull scale
float skullSdf(float x,float y){
  x/=SK;y/=SK;float ax=fabsf(x);
  float d=smin(sdCircle(x,y+8,31),sdBox(x,y-22,17,12,6),12);
  d=smin(d,sdCircle(ax-15,y-8,11),8);       // cheekbones
  d=fmaxf(d,-sdEllipse(ax-12.5f,y-3,9,8));   // eye sockets
  return fmaxf(d,-sdCircle(x,y-15,4.5f))*SK; // nose
}
float bowSdf(float x,float y){x/=SK;y/=SK;return SK*fminf(fminf(sdEllipse(x+9,y,10,7),sdEllipse(x-9,y,10,7)),sdCircle(x,y,4.5f));}
void gothicScene(float t,uint16_t fg,uint16_t bg){
  twinkles(t,fg,16,8,31);setLight(t);
  float X=120,Y=55+3*sinf(t*1.5f);
  lit(0,skullSdf,36*SK,41*SK,16,X,Y,fg,bg);
  lit(1,bowSdf,21*SK,8*SK,8,X+24*SK,Y-34*SK,accent,bg);
  uint16_t glow=mix(0xffff,accent,int(140+110*sinf(t*3)));
  for(int s=-1;s<=1;s+=2)slotAt(int(X+s*12.5f*SK)-3,int(Y+3*SK)-4,'@',glow,mix(fg,bg,25));
  for(int k=-2;k<=2;k++)slotAt(int(X)+k*6-3,int(Y+26*SK)-4,'|',mix(0xffff,fg,120),mix(fg,bg,40));
}
float HS,HC,HN;
float heartSdf(float x,float y){return sdHeart((x*HC+y*HN)/HS,(x*HN-y*HC)/HS+.55f)*HS;}
void heartsScene(float t,uint16_t fg,uint16_t bg){
  setLight(t);
  for(int i=4;i>=0;i--){ // far (small, dim) first
    int a=phase(.5f+.5f*sinf(t*1.3f+i),3);float ang=(a-1)*.3f;
    HS=24+i*6;HC=cosf(ang);HN=sinf(ang);
    lit(i*3+a,heartSdf,HS,HS,HS*.4f,25+(i*67)%190+sinf(t+i)*8,190-pmod(t*(14+i*3)+i*45,250),i>1?fg:mix(fg,bg,190+i*30),bg);
  }
}
float STR,STC,STS;
float starSdf(float x,float y){return sdStar5(x*STC+y*STS,STS*x-STC*y,STR,.5f)*.9f;}
void starsScene(float t,uint16_t fg,uint16_t bg){
  for(int i=0;i<30;i++){int x=int(pmod(float(hash2(i,7)%GW)-t*(1+i%3),GW)),y=hash2(i,8)%GH;cell(x,y,'.',mix(fg,bg,90+(i%3)*50));}
  setLight(t);
  for(int i=0;i<5;i++){
    int r=phase(pmod(t*(.5f+i%3*.3f),1.2566f)/1.2566f,6);float a=r*.20944f; // 6 steps over the 72° symmetry
    STR=14+(i*7)%14;STC=cosf(a);STS=sinf(a);
    lit(i*6+r,starSdf,STR,STR,STR*.35f,pmod(i*62.f-t*(6+i%3*4),310)-35,22+(i*41)%92,i%3?fg:mix(0xffff,fg,120),bg);
  }
}
void glitchScene(float t,uint16_t fg,uint16_t bg,uint16_t acc){
  static const char noise[]="#%@=+*/\\|<>[]{}01";
  int b=int(t*8);
  for(int y=0;y<GH;y++){
    uint32_t h=hash2(y,b);int shift=(h>>3)%5==0?int(h%7)-3:0;
    for(int k=0;k<3;k++){
      uint32_t g=hash2(y*3+k,b+1000);if(g%3)continue;
      int x0=g%GW,len=3+(g>>8)%12;uint16_t col=(g>>16)%4==0?acc:fg;
      for(int x=x0;x<x0+len;x++)cell(x+shift,y,noise[hash2(x,y+b)%17],col);
    }
  }
  if(hash2(99,b)%4==0){int y=hash2(98,b)%GH;for(int x=0;x<GW;x++)cell(x,y,'-',mix(0xffff,fg,180));}
}
const float FK=1.6f; // butterfly scale
float BFW;
float flySdf(float x,float y){
  x/=FK;y/=FK;float ax=fabsf(x)/BFW;
  float w=fminf(sdEllipse(ax-13,y+5,13,10),sdEllipse(ax-9,y-8,8,7))*BFW;
  return fminf(w,sdEllipse(x,y,2.5f,12))*FK;
}
void butterflyScene(float t,uint16_t fg,uint16_t bg){
  setLight(t);
  const uint16_t cols[]={fg,mix(fg,accent,140),mix(0xffff,fg,110)};
  for(int i=0;i<3;i++){
    int f=phase(fabsf(cosf(t*5+i)),6);BFW=.3f+.7f*f/5;
    lit(f,flySdf,(28*BFW+4)*FK,26,9,120+75*sinf(t*.6f+i*2.1f),64+30*sinf(t*.9f+i*1.3f),cols[i],bg);
  }
}
// 3D sea: a perspective height field lit by the moon, fading into the distance.
void wavesScene(float t,uint16_t fg,uint16_t bg){
  for(int i=0;i<12;i++)cell(hash2(i,5)%GW,hash2(i,6)%4,i%4?'.':'*',mix(0xffff,fg,60+(i%3)*50));
  sphere(120,14,9,0,0,1,mix(0xffff,fg,150),bg,false);
  const float lx=.3f,ly=.8f,lz=.52f;
  for(int cy=5;cy<GH;cy++){
    float z=22.f/(cy-3.6f),fade=constrain(1.25f-z*.045f,.3f,1.f);
    for(int cx=0;cx<GW;cx++){
      float X=(cx-19.5f)*z*.12f,p1=X*1.1f+z*.7f-t*2,p2=X*.5f-z*1.3f+t*1.3f;
      float hx=.55f*cosf(p1)+.175f*cosf(p2),hz=.35f*cosf(p1)-.455f*cosf(p2);
      float n=1/sqrtf(hx*hx+1+hz*hz),diff=fmaxf(0,(-hx*lx+ly-hz*lz)*n);
      shadeLum(cx,cy,(.15f+.6f*diff*diff)*fade,fg,bg);
    }
  }
}
float PB;
float boxSdf(float x,float y){return sdBox(x,y,PB,PB,PB*.35f);}
void pixelScene(float t,uint16_t fg,uint16_t bg){
  setLight(t);
  const uint16_t cols[]={fg,accent,mix(0xffff,fg,130),mix(fg,bg,150)};
  for(int i=0;i<5;i++){
    PB=10+(i*5)%9;
    lit(i,boxSdf,PB,PB,PB,26+i*47+sinf(t*.7f+i)*6,128-PB-fabsf(sinf(t*(1.6f+i*.23f)+i))*60,cols[i%4],bg);
  }
}
float BF,BK;
float batSdf(float x,float y){
  x/=BK;y/=BK;float ax=fabsf(x);
  float d=fminf(sdEllipse(x,y,6,9),sdTri(ax,y,2,-6,7,-6,6,-14)); // body + ears
  float wing=fminf(sdTri(ax,y,4,-3,34,-6+BF*14,30,8+BF*6),sdTri(ax,y,4,2,30,8+BF*6,14,10))-2;
  wing=fmaxf(wing,-sdCircle(ax-22,y-14-BF*4,6));                  // scalloped trailing edge
  return fminf(d,wing)*BK;
}
void batsScene(float t,uint16_t fg,uint16_t bg){
  twinkles(t,fg,10,26,39);
  float a=t*.2f;sphere(204,32,22,sinf(a)*.6f,-.3f,.74f,mix(0xffff,fg,90),bg,true);
  setLight(t);
  for(int i=2;i>=0;i--){ // far (small) first
    int f=phase(.5f+.5f*sinf(t*7+i*2),6);BF=f/2.5f-1;BK=1.9f-i*.45f;
    lit(i*6+f,batSdf,38*BK,22*BK,6*BK,pmod(t*22*(1+i*.3f)+i*130,400)-80,40+i*28+sinf(t*2+i)*8,mix(fg,bg,255-i*45),bg);
  }
}
void moonScene(float t,uint16_t fg,uint16_t bg){
  twinkles(t,fg,18,8,31);
  float a=t*.25f,lx=sinf(a),ly=-.25f,lz=cosf(a),n=1/sqrtf(lx*lx+ly*ly+lz*lz);
  sphere(120,66,52,lx*n,ly*n,lz*n,fg,bg,true);
}
float FR,FA;
float flowerSdf(float x,float y){return sqrtf(x*x+y*y)-FR*(.55f+.45f*fabsf(cosf((atan2f(y,x)+FA)*2.5f)));}
void sakuraScene(float t,uint16_t fg,uint16_t bg){
  for(int x=0;x<16;x++)cell(x,x/5,x%5==4?'\\':'=',mix(fg,bg,120));
  for(int i=0;i<10;i++)cell(int(pmod(i*5.3f+sinf(t+i)*2+t*1.2f,GW)),int(pmod(t*(1.5f+i%3*.6f)+i*2.7f,GH)),"*o*."[(int(t*4)+i)%4],mix(fg,bg,150));
  setLight(t);
  for(int i=0;i<5;i++){
    int r=phase(pmod(t*(.5f+i*.2f),1.2566f)/1.2566f,6);FR=14+(i*5)%10;FA=r*.20944f;
    float X=pmod(i*53+sinf(t+i)*15+t*6,260)-10,Y=pmod(t*(10+i*3)+i*30,170)-20;
    lit(i*6+r,flowerSdf,FR,FR,FR*.5f,X,Y,i%2?fg:mix(0xffff,fg,110),bg);
    slotAt(int(X)-3,int(Y)-4,'@',mix(0xffff,accent,150),mix(fg,bg,60));
  }
}
void retroScene(float t,uint16_t fg,uint16_t bg){
  static const char *const cloud[]={"~~~~"};
  static const char *const hero[]={" o ","/|\\"};
  for(int k=0;k<3;k++)sprite(int(pmod(k*14-t*1.5f,GW+6))-3,1+k%2,cloud,1,mix(fg,bg,90));
  const float speed=16.5f; // cells/s: obstacles reach the hero at the top of each jump
  for(int x=0;x<GW;x++){cell(x,14,'=',fg);cell(x,15,(x+int(t*speed))%4?'-':'+',mix(fg,bg,120));}
  float ph=t*3;
  sprite(7,12-int(fmaxf(0,sinf(ph))*4+.5f),hero,2,mix(0xffff,fg,150));
  float ox=8+(pmod(1.5708f-ph+3.1416f,6.2832f)-3.1416f)*5.5f;
  for(float x:{ox,ox+34.56f}){cell(int(x),12,'#',accent);cell(int(x),13,'#',accent);}
  for(int k=0;k<4;k++)cell(int(pmod(k*10-t*speed,GW)),8,'o',mix(0xffff,fg,200));
  char sc[12];snprintf(sc,sizeof sc,"SCORE %04d",int(t*10)%10000);
  for(int i=0;sc[i];i++)cell(29+i,0,sc[i],fg);
}
const GFXfont *textFont(){
  static const GFXfont *sans[]={&FreeSansBold9pt7b,&FreeSansBold12pt7b,&FreeSansBold18pt7b};
  static const GFXfont *serif[]={&FreeSerifBold9pt7b,&FreeSerifBold12pt7b,&FreeSerifBold18pt7b};
  static const GFXfont *mono[]={&FreeMonoBold9pt7b,&FreeMonoBold12pt7b,&FreeMonoBold18pt7b};
  int z=active.size-1;
  if(active.font=="sans")return sans[z];
  if(active.font=="serif")return serif[z];
  if(active.font=="mono")return mono[z];
  if(active.font=="retro")return &Org_01;
  return nullptr;
}
void drawText(float t,uint16_t fg){
  const GFXfont *f=textFont();
  frame.setFont(f);frame.setTextSize(f==&Org_01?active.size+1:f?1:active.size);frame.setTextColor(fg);frame.setTextWrap(false);
  int16_t bx,by;uint16_t bw,bh;frame.getTextBounds(active.text,0,0,&bx,&by,&bw,&bh);
  const String &s=active.scene;
  bool alone=active.layout=="text"||s=="text";
  int cy=alone?67:113; // centre line of the text band
  int x=active.motion=="scroll"?240-int(fmodf(t*34,240+max<int>(1,bw))):max(0,(240-int(bw))/2);
  x-=bx;int y=cy-(by+int(bh)/2);
  if(active.motion!="blink"||int(t/2)%2==0){frame.setCursor(x,y);frame.print(active.text);if(active.bold){frame.setCursor(x+1,y);frame.print(active.text);}}
  frame.setFont(nullptr);
}
void render(){
  float t=(millis()-began)*0.001f*(.3f+active.speed*.22f);
  uint16_t fg=rgb565(active.fg),bg=rgb565(active.bg);frame.fillScreen(bg);
  const String &s=active.scene;
  static String baked;if(s!=baked){baked=s;resetBakes();} // sprite slots are reused by every scene
  if(active.layout=="text"){}
  else if(s=="gothic")gothicScene(t,fg,bg);
  else if(s=="hearts")heartsScene(t,fg,bg);
  else if(s=="stars")starsScene(t,fg,bg);
  else if(s=="matrix")matrixRain(t,fg,bg);
  else if(s=="donut")donut(t,fg,bg);
  else if(s=="fire")fire(t,fg,bg);
  else if(s=="plasma")plasma(t,fg,bg);
  else if(s=="glitch")glitchScene(t,fg,bg,accent);
  else if(s=="pink")glitchScene(t,fg,bg,0xffff);
  else if(s=="butterfly")butterflyScene(t,fg,bg);
  else if(s=="waves")wavesScene(t,fg,bg);
  else if(s=="pixel")pixelScene(t,fg,bg);
  else if(s=="bats")batsScene(t,fg,bg);
  else if(s=="moon")moonScene(t,fg,bg);
  else if(s=="sakura")sakuraScene(t,fg,bg);
  else if(s=="retro")retroScene(t,fg,bg);
  if(active.border)frame.drawRect(0,0,W,H,fg);
  if(active.layout!="anim")drawText(t,fg);
  // Rotate in the display driver; canvas dimensions remain landscape.
  static int orientation=1;
  int desired=active.rotate?3:1;
  if(orientation!=desired){orientation=desired;lcd.setRotation(orientation);}
  uint32_t spiStart=micros();lcd.drawRGBBitmap(0,0,frame.getBuffer(),W,H);spiUs=micros()-spiStart;
}
void testPanel(){
  const uint16_t bars[]={0xf800,0x07e0,0x001f,0xffff,0x0000};
  for(int i=0;i<5;i++)lcd.fillRect(i*48,0,48,H,bars[i]);
  lcd.drawRect(0,0,W,H,0xffff);
  lcd.setTextColor(0xffff,0);lcd.setCursor(3,3);lcd.print("TOP L");
  lcd.setCursor(202,124);lcd.print("BOT R");
}
void setup(){
  // The core clocks SPI from the 48 MHz USB PLL (24 MHz max, ~24 ms per frame). Built at 133 MHz
  // (fqbn freq=133), clk_peri can follow clk_sys within RP2040 spec: SPI ~33 MHz. UARTs start later.
  if(clock_get_hz(clk_sys)<=133000000)clock_configure(clk_peri,0,CLOCKS_CLK_PERI_CTRL_AUXSRC_VALUE_CLK_SYS,clock_get_hz(clk_sys),clock_get_hz(clk_sys));
  pinMode(LCD_PWR,OUTPUT);digitalWrite(LCD_PWR,HIGH);pinMode(LCD_BL,OUTPUT);analogWriteRange(255);
  pinMode(BTN1,INPUT_PULLUP);pinMode(BTN2,INPUT_PULLUP);
  SPI.setRX(NOPIN); // GP4 is backlight, never SPI MISO.
  SPI.setSCK(2);SPI.setTX(3);SPI.begin();
  lcd.init(135,240);lcd.setSPISpeed(40000000); // LilyGO Setup137 uses 40 MHz for this panel.
  lcd.setRotation(1);lcd.fillScreen(ST77XX_BLACK);
  Serial.begin(115200);
  buildGlyphs();for(int i=0;i<256;i++)sinT[i]=sinf(i*6.2831853f/256);
  loadStored();brightness();
  if(!frame.getBuffer()){lcd.fillScreen(0xf800);return;}
  if(!digitalRead(BTN1)){
    testPanel();
    while(!digitalRead(BTN1))delay(10);
    delay(50);
  }
  // Hold GP7 at power-up to read the Wi-Fi name and password on screen.
  if(!digitalRead(BTN2)){
    showWifi();
    while(!digitalRead(BTN2))delay(10);
    delay(50);
  }
  Net::ssid=st.ssid;Net::pass=st.pass;Net::savedJson=st.config;
  began=millis();Net::bootDone=true;
}
void setup1(){while(!Net::bootDone)delay(5);Net::setup();}
void loop1(){Net::loop();}
void loop(){
  if(!frame.getBuffer()){delay(100);return;}
  applyPending();uint32_t now=millis();
  static bool last1=true,last2=true;static uint32_t b1=0,b2=0;
  bool p1=digitalRead(BTN1),p2=digitalRead(BTN2);
  if(last1&&!p1&&now-b1>250){b1=now;screenOn=!screenOn;brightness();}
  if(last2&&!p2)b2=now;
  if(!last2&&p2&&now-b2>=35){
    if(now-b2>=800){
      for(size_t i=0;i<sceneCount;i++){
        if(active.scene==clipScenes[i]){active.scene=clipScenes[(i+1)%sceneCount];break;}
      }
    }
    began=now;
  }
  last1=p1;last2=p2;
  if(screenOn&&now-lastFrame>=(active.eco?150:33)){lastFrame=now;uint32_t start=micros();render();
    static uint32_t report=0;
    if(Serial && now-report>=5000){report=now;Serial.printf("frame_us=%lu spi_us=%lu cpu_mhz=%lu heap=%lu wifi=%d scene=%s\n",(unsigned long)(micros()-start),(unsigned long)spiUs,(unsigned long)(rp2040.f_cpu()/1000000),(unsigned long)rp2040.getFreeHeap(),int(Net::up),active.scene.c_str());}}
}
