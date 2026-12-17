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
void gothicScene(float t,uint16_t fg,uint16_t bg){
  static const char *const skull[]={"  .-===-.  "," /       \\ ","| (@) (@) |","|    A    |"," \\ ||||| / ","  '-----'  "};
  static const char *const bow[]={">o<"};
  twinkles(t,fg,14,12,27);
  int y=3+int(roundf(sinf(t*2)));
  sprite(14,y,skull,6,fg);
  uint16_t eye=mix(0xffff,fg,int(128+127*sinf(t*3)));cell(17,y+2,'@',eye);cell(21,y+2,'@',eye);
  sprite(22,y-1,bow,1,accent);
}
void heartsScene(float t,uint16_t fg,uint16_t bg){
  static const char *const big[]={" @@ @@ ","@@@@@@@"," @@@@@ ","  @@@  ","   @   "};
  static const char *const small[]={"# #","###"," # "};
  for(int pass=0;pass<2;pass++)for(int i=0;i<8;i++){
    bool near=i%3==0;if(near!=(pass==1))continue;
    int y=GH-int(pmod(t*(near?3.f:2.f)+i*4.3f,GH+(near?7:5)));
    int x=int(pmod(i*9.7f,GW-7))+int(roundf(sinf(t*1.5f+i)*1.5f));
    if(near)sprite(x,y,big,5,fg);else sprite(x,y,small,3,mix(fg,bg,150));
  }
}
void starsScene(float t,uint16_t fg,uint16_t bg){
  for(int i=0;i<36;i++){
    int layer=i%3,x=int(pmod(float(hash2(i,7)%GW)-t*(1.5f+layer*2.5f),GW)),y=hash2(i,8)%GH;
    bool tw=sinf(t*3+i*2.1f)>.85f;
    cell(x,y,tw?'*':".+*"[layer],tw?mix(0xffff,fg,200):mix(fg,bg,110+layer*70));
  }
  float p=pmod(t*.5f,4);
  if(p<1){int x=int(p*50)-5,y=2+int(p*6);for(int k=0;k<5;k++)cell(x-k,y,k?'-':'*',mix(0xffff,fg,230-k*45));}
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
void butterflyScene(float t,uint16_t fg,uint16_t bg){
  static const char *const open[]={"\\\\ //"," (o) ","// \\\\"};
  static const char *const shut[]={" | | "," (o) "," | | "};
  for(int i=0;i<4;i++){
    int x=int(roundf(17.5f+15*sinf(t*.7f+i*1.6f))),y=int(roundf(5.5f+5*sinf(t*1.1f+i*2.3f)));
    sprite(x,y,int(t*6+i)%2?open:shut,3,mix(fg,bg,255-i*35));
  }
}
void wavesScene(float t,uint16_t fg,uint16_t bg){
  for(int x=0;x<GW;x++){
    float h=7+2.2f*sinf(x*.3f+t*1.6f)+1.1f*sinf(x*.13f-t*.9f);
    for(int y=0;y<GH;y++){
      float d=y-h;if(d<-.5f)continue;
      if(d<.5f)cell(x,y,'~',mix(0xffff,fg,170));
      else cell(x,y,d<2.5f?'=':d<5?'-':'.',mix(fg,bg,230-int(d*18)));
    }
    if(sinf(x*1.7f+t*4)>.93f)cell(x,int(h)-1,'^',mix(0xffff,fg,220));
  }
}
void pixelScene(float t,uint16_t fg,uint16_t bg){
  static const char bits[]="#%@&*+o";
  for(int i=0;i<40;i++){
    int x=int(pmod(i*7.3f+t*(2+i%5),GW)),y=int(pmod(i*3.1f+t*(1.5f+i%4),GH));
    cell(x,y,bits[(i+int(t*4))%7],i%4==0?mix(0xffff,fg,170):i%4==1?mix(fg,bg,140):fg);
  }
}
void batsScene(float t,uint16_t fg,uint16_t bg){
  static const char *const up[]={"/\\^v^/\\"};
  static const char *const down[]={"\\/^v^\\/"};
  static const char *const moon[]={" .-. ","(   )"," '-' "};
  sprite(33,1,moon,3,mix(0xffff,fg,90));
  for(int i=0;i<6;i++){
    int x=int(pmod(t*(3+i%3*1.5f)+i*9,GW+8))-4,y=2+int(i*2.2f+sinf(t*2+i)*1.5f);
    sprite(x,y,int(t*5+i)%2?up:down,1,mix(fg,bg,255-(i%3)*50));
  }
}
void moonScene(float t,uint16_t fg,uint16_t bg){
  twinkles(t,fg,16,11,29);
  float glow=.9f+.1f*sinf(t);
  for(int y=0;y<GH;y++)for(int x=10;x<30;x++){
    float px=(x-19.5f)*6,py=(y-7)*8,d=sqrtf(px*px+py*py);
    if(d>46)continue;
    float dx=px-14,dy=py+10;if(sqrtf(dx*dx+dy*dy)<40)continue;
    asciiLevel(x,y,glow*(.45f+.55f*(1-d/46)),fg,bg);
  }
}
void sakuraScene(float t,uint16_t fg,uint16_t bg){
  for(int x=0;x<16;x++)cell(x,x/5,x%5==4?'\\':'=',mix(fg,bg,120));
  static const int bx[]={2,6,9,13},by[]={1,2,1,3};
  for(int k=0;k<4;k++)cell(bx[k],by[k],'@',mix(0xffff,fg,100));
  for(int i=0;i<16;i++){
    int x=int(pmod(i*5.3f+sinf(t+i)*2+t*1.2f,GW)),y=int(pmod(t*(1.5f+i%3*.6f)+i*2.7f,GH));
    cell(x,y,"*o*."[(int(t*4)+i)%4],mix(fg,bg,255-(i%3)*50));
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
