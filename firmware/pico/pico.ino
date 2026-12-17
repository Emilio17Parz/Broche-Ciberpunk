// T-PicoC3 RP2040. Earle Philhower Arduino-Pico core, Adafruit GFX/ST7789, ArduinoJson 7.
// Core 0 draws the animation; core 1 runs Wi-Fi/HTTP through the C3's factory ESP-AT (net.h).
#include <Arduino.h>
#include <SPI.h>
#include <EEPROM.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include "config.h"
#include "net.h"
#include <math.h>
constexpr int LCD_CS=5,LCD_DC=1,LCD_RST=0,LCD_BL=4,LCD_PWR=22,BTN1=6,BTN2=7;
constexpr int W=240,H=135;
Adafruit_ST7789 lcd(&SPI,LCD_CS,LCD_DC,LCD_RST);
GFXcanvas16 frame(W,H);
ClipConfig active;
uint32_t began=0,lastFrame=0;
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
void star(int x,int y,int r,uint16_t fg){frame.fillRect(x-1,y-r,3,r*2+1,fg);frame.fillRect(x-r,y-1,r*2+1,3,fg);}
void heart(int x,int y,int s,uint16_t fg){frame.fillCircle(x-s/2,y-s/2,s/2,fg);frame.fillCircle(x+s/2,y-s/2,s/2,fg);frame.fillTriangle(x-s,y,x+s,y,x,y+s*2,fg);}
void skull(int x,int y,uint16_t fg,uint16_t bg){frame.fillCircle(x,y,19,fg);frame.fillRect(x-11,y+10,22,11,fg);frame.fillCircle(x-7,y-2,4,bg);frame.fillCircle(x+7,y-2,4,bg);frame.fillRect(x-1,y+6,3,4,bg);for(int a=-6;a<=6;a+=6)frame.fillRect(x+a,y+16,2,5,bg);uint16_t bow=0xf9f1;frame.fillTriangle(x+9,y-17,x-3,y-29,x+10,y-25,bow);frame.fillTriangle(x+9,y-17,x+24,y-29,x+24,y-13,bow);}
void render(){
  float t=(millis()-began)*0.001f*(.3f+active.speed*.22f);
  uint16_t fg=rgb565(active.fg),bg=rgb565(active.bg);frame.fillScreen(bg);
  const String &s=active.scene;
  if(s=="gothic"){skull(120,43+int(sinf(t*2)*4),fg,bg);for(int i=0;i<8;i++)star(12+i*31%220,12+i*23%65,3+int(1+sinf(t+i))*2,fg);}
  else if(s=="hearts"){for(int i=0;i<9;i++)heart(10+i*29%235,80-int(fmodf(t*18+i*19,91)),4+i%4,fg);}
  else if(s=="stars"){for(int i=0;i<16;i++)star(int(fmodf(i*47+t*12,240)),10+i*23%74,2+int(1+sinf(t*2+i))*2,fg);}
  else if(s=="matrix"){frame.setTextSize(1);frame.setTextColor(fg);for(int i=0;i<24;i++)for(int j=0;j<5;j++){frame.setCursor(i*10,int(fmodf(t*23+i*17+j*12,95)));frame.print(char('0'+(i+j+int(t*3))%2));}}
  else if(s=="glitch"||s=="pink"){for(int i=0;i<12;i++)frame.fillRect((i*61+int(t*35)*(i+1))%240,5+i*6,12+i*5,2+i%4,i%3==0?(s=="pink"?0xffff:0xf9f1):fg);}
  else if(s=="butterfly"){for(int i=0;i<5;i++){int x=27+i*46,y=40+int(sinf(t*2+i)*19),w=7+int(fabsf(sinf(t*5+i))*11);frame.fillTriangle(x,y,x-w*2,y-12,x-w,y+10,fg);frame.fillTriangle(x,y,x+w*2,y-12,x+w,y+10,fg);frame.fillRect(x-1,y-8,2,20,bg);}}
  else if(s=="waves"){for(int i=0;i<4;i++)for(int x=0;x<238;x+=2){int y=39+i*9+int(sinf(x*.055f+t*2+i)*15);frame.drawLine(x,y,x+2,39+i*9+int(sinf((x+2)*.055f+t*2+i)*15),fg);}}
  else if(s=="pixel"){for(int i=0;i<22;i++)frame.fillRect(int(fmodf(i*37+t*14,240)),5+i*21%75,3+(i%5)*2,3+(i%5)*2,fg);}
  else if(s=="moon"){
    frame.fillCircle(119,44,32,fg);frame.fillCircle(132,36,28,bg);
    for(int i=0;i<7;i++)star(19+i*33,20+i*17%54,3+int(2*sinf(t+i)),fg);
  }else if(s=="bats"){
    for(int i=0;i<5;i++){
      int x=25+i*47,y=40+int(14*sinf(t+i)),dy=int(13*sinf(4*t+i));
      frame.fillCircle(x,y,5,fg);
      for(int d:{-1,1})frame.fillTriangle(x,y,x+d*19,y+dy,x+d*9,y+7,fg);
    }
  }else if(s=="sakura"){
    for(int i=0;i<12;i++){
      int x=14+i*41%212,y=int(fmodf(t*14+i*23,90));
      for(int k=0;k<5;k++)frame.fillCircle(x+int(5*cosf(k*1.257f+t)),y+int(5*sinf(k*1.257f+t)),3,fg);
    }
  }else if(s=="retro"){
    int x=10+int(fmodf(t*40,210));
    frame.fillRect(x,61-int(28*fabsf(sinf(t*3))),12,12,fg);
    for(int i=0;i<12;i++)frame.fillRect(i*20,76,16,4,fg);
  }
  if(active.border)frame.drawRect(0,0,W,H,fg);
  frame.setTextSize(active.size);frame.setTextColor(fg);frame.setTextWrap(false);
  int tw=active.text.length()*6*active.size;
  int x=active.motion=="scroll"?240-int(fmodf(t*34,240+max(1,tw))):max(0,(240-tw)/2);
  int y=(s=="text"?68:109)-4*active.size;
  if(active.motion!="blink"||int(t/2)%2==0){frame.setCursor(x,y);frame.print(active.text);if(active.bold){frame.setCursor(x+1,y);frame.print(active.text);}}
  // Rotate in the display driver; canvas dimensions remain landscape.
  static int orientation=1;
  int desired=active.rotate?3:1;
  if(orientation!=desired){orientation=desired;lcd.setRotation(orientation);}
  lcd.drawRGBBitmap(0,0,frame.getBuffer(),W,H);
}
void testPanel(){
  const uint16_t bars[]={0xf800,0x07e0,0x001f,0xffff,0x0000};
  for(int i=0;i<5;i++)lcd.fillRect(i*48,0,48,H,bars[i]);
  lcd.drawRect(0,0,W,H,0xffff);
  lcd.setTextColor(0xffff,0);lcd.setCursor(3,3);lcd.print("TOP L");
  lcd.setCursor(202,124);lcd.print("BOT R");
}
void setup(){
  pinMode(LCD_PWR,OUTPUT);digitalWrite(LCD_PWR,HIGH);pinMode(LCD_BL,OUTPUT);analogWriteRange(255);
  pinMode(BTN1,INPUT_PULLUP);pinMode(BTN2,INPUT_PULLUP);
  SPI.setRX(NOPIN); // GP4 is backlight, never SPI MISO.
  SPI.setSCK(2);SPI.setTX(3);SPI.begin();
  lcd.init(135,240);lcd.setRotation(1);lcd.fillScreen(ST77XX_BLACK);
  Serial.begin(115200);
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
  if(screenOn&&now-lastFrame>=(active.eco?150:66)){lastFrame=now;uint32_t start=micros();render();
    static uint32_t report=0;
    if(Serial && now-report>=5000){report=now;Serial.printf("frame_us=%lu heap=%lu wifi=%d scene=%s\n",(unsigned long)(micros()-start),(unsigned long)rp2040.getFreeHeap(),int(Net::up),active.scene.c_str());}}
}
