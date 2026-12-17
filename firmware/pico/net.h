#pragma once
// Wi-Fi AP + local HTTP server run by the RP2040 (core 1) through the factory ESP-AT 2.3.0.0
// firmware of the on-board ESP32-C3. UART pins/flow control: LilyGO
// example/Micropython/esp32c3_port/esp_at_port.py. AT+SYSSTORE=0 keeps the C3 flash untouched.
#include <pico/mutex.h>
#include "web_page.h"

auto_init_mutex(clipLock);

namespace Net {
SerialUART &at=Serial2;
constexpr int links=5;          // ESP-AT CIPMUX limit
constexpr size_t maxRequest=2048;
constexpr size_t chunk=2048;    // ESP-AT CIPSEND limit

// Set by core 0 before bootDone; savedJson is guarded by clipLock afterwards.
String ssid,pass,savedJson;
volatile bool bootDone=false,up=false;
// Config handoff to core 0: 1 = waiting, 2 = applied and stored, 3 = failed.
ClipConfig pendingCfg;
volatile int pendingState=0;

String token,rx,req[links];
bool tooBig[links];
int ipdLink=-1;size_t ipdLeft=0;
bool prompt,sendOK,okFlag,errFlag,readyFlag;

void onLine(const String &s){
  if(s=="OK")okFlag=true;
  else if(s=="ERROR"||s=="SEND FAIL"||s.endsWith("FAIL"))errFlag=true;
  else if(s=="SEND OK")sendOK=true;
  else if(s=="ready")readyFlag=true;
  else if(s.length()>2&&s[1]==','&&(s.endsWith(",CLOSED")||s.endsWith(",CONNECT"))){
    int l=s[0]-'0';if(l>=0&&l<links){req[l]="";tooBig[l]=false;}
  }
}
void pump(){
  while(at.available()){
    char c=at.read();
    if(ipdLeft){
      ipdLeft--;
      if(req[ipdLink].length()>=maxRequest)tooBig[ipdLink]=true;else req[ipdLink]+=c;
      continue;
    }
    if(c=='>'&&rx.isEmpty()){prompt=true;continue;}
    if(c=='\n'){onLine(rx);rx="";continue;}
    if(c=='\r')continue;
    rx+=c;
    if(c==':'&&rx.startsWith("+IPD,")){
      int l=-1,n=0;
      if(sscanf(rx.c_str(),"+IPD,%d,%d:",&l,&n)==2&&l>=0&&l<links&&n>0){ipdLink=l;ipdLeft=n;}
      rx="";
    }
    if(rx.length()>256)rx="";
  }
}
bool waitFor(bool &flag,uint32_t ms){
  uint32_t t=millis();
  while(millis()-t<ms){pump();if(flag)return true;if(errFlag)return false;delay(1);}
  return false;
}
bool cmd(const String &c,uint32_t ms=2000){
  okFlag=errFlag=false;at.print(c);at.print("\r\n");return waitFor(okFlag,ms);
}
bool sendRaw(int l,const uint8_t *d,size_t n){
  while(n){
    size_t k=min(n,chunk);prompt=sendOK=errFlag=false;
    at.printf("AT+CIPSEND=%d,%u\r\n",l,(unsigned)k);
    if(!waitFor(prompt,2000))return false;
    at.write(d,k);
    if(!waitFor(sendOK,6000))return false;
    d+=k;n-=k;
  }
  return true;
}
void respond(int l,int code,const char *type,const uint8_t *body,size_t len,bool gzip=false){
  const char *reason=code==200?"OK":code==400?"Bad Request":code==403?"Forbidden":code==404?"Not Found":code==413?"Payload Too Large":code==415?"Unsupported Media Type":"Error";
  String h=String("HTTP/1.1 ")+code+" "+reason+"\r\nContent-Type: "+type+"\r\nContent-Length: "+len+
    "\r\nCache-Control: no-store\r\nConnection: close\r\n"+(gzip?"Content-Encoding: gzip\r\n":"")+"\r\n";
  if(sendRaw(l,(const uint8_t*)h.c_str(),h.length()))sendRaw(l,body,len);
  cmd(String("AT+CIPCLOSE=")+l);
  req[l]="";tooBig[l]=false;
}
void json(int l,int code,const String &s){respond(l,code,"application/json",(const uint8_t*)s.c_str(),s.length());}
void fail(int l,int code,const char *msg){json(l,code,String(R"({"ok":false,"error":")")+msg+R"("})");}
String header(const String &head,const char *name){
  String low=head;low.toLowerCase();
  int i=low.indexOf(String("\r\n")+name+":");if(i<0)return "";
  i+=strlen(name)+3;int e=head.indexOf("\r\n",i);
  String v=head.substring(i,e<0?head.length():e);v.trim();return v;
}
bool sameOrigin(const String &head){
  String host=header(head,"host"),origin=header(head,"origin");
  if(host!="192.168.4.1"&&host!="cyberclip.local")return false;
  return origin.isEmpty()||origin=="http://192.168.4.1"||origin=="http://cyberclip.local";
}
void postConfig(int l,const String &head,const String &body){
  if(token.length()!=32||!sameOrigin(head)||header(head,"x-clip-token")!=token){fail(l,403,"Acceso no autorizado");return;}
  if(!header(head,"content-type").startsWith("application/json")){fail(l,415,"Se requiere JSON");return;}
  JsonDocument d;ClipConfig next;
  if(deserializeJson(d,body)||!parseConfig(d.as<JsonVariantConst>(),next)){fail(l,400,"Configuracion invalida");return;}
  mutex_enter_blocking(&clipLock);pendingCfg=next;pendingState=1;mutex_exit(&clipLock);
  uint32_t t=millis();while(pendingState==1&&millis()-t<3000)delay(2);
  bool ok=pendingState==2;pendingState=0;
  if(ok)json(l,200,R"({"ok":true})");else fail(l,500,"No se pudo guardar en flash");
}
void handle(int l){
  String &r=req[l];
  if(tooBig[l]){fail(l,413,"Solicitud demasiado grande");return;}
  int he=r.indexOf("\r\n\r\n");if(he<0)return;
  String head=r.substring(0,he);
  long len=header(head,"content-length").toInt();
  if(len<0||len>long(ClipBoard::maxPacket)){fail(l,413,"Configuracion demasiado grande");return;}
  if(r.length()<size_t(he+4+len))return; // body still arriving
  String body=r.substring(he+4,he+4+len);
  int s1=head.indexOf(' '),s2=head.indexOf(' ',s1+1);
  String method=head.substring(0,s1),path=head.substring(s1+1,s2<0?head.length():s2);
  int q=path.indexOf('?');if(q>=0)path=path.substring(0,q);
  if(method=="GET"&&(path=="/"||path=="/index.html"))respond(l,200,"text/html; charset=utf-8",WEB_PAGE_GZ,sizeof(WEB_PAGE_GZ),true);
  else if(method=="GET"&&path=="/api/status"){
    if(!sameOrigin(head)){fail(l,403,"Origen invalido");return;}
    mutex_enter_blocking(&clipLock);String cfg=savedJson;mutex_exit(&clipLock);
    json(l,200,String(R"({"device":"T-PicoC3","token":")")+token+R"(","displayReady":true,"heap":)"+rp2040.getFreeHeap()+R"(,"config":)"+cfg+"}");
  }
  else if(method=="POST"&&path=="/api/config")postConfig(l,head,body);
  else fail(l,404,"No encontrado");
}
bool configure(){
  return cmd("ATE0")&&cmd("AT+SYSSTORE=0")&&cmd("AT+CWMODE=2")&&
    cmd("AT+CWSAP=\""+ssid+"\",\""+pass+"\",6,3,4,0",6000)&&cmd("AT+CIPMUX=1")&&cmd("AT+CIPSERVER=1,80")&&cmd("AT+CIPSTO=15");
}
bool start(){
  readyFlag=false;at.print("AT+RST\r\n");waitFor(readyFlag,6000);delay(300);
  for(auto &r:req)r="";rx="";ipdLeft=0;
  return configure();
}
void setup(){
  at.setTX(8);at.setRX(9);at.setCTS(10);at.setRTS(11);at.setFIFOSize(4096);at.begin(115200);
  const char *hex="0123456789abcdef";for(int i=0;i<32;i++)token+=hex[rp2040.hwrand32()&15];
  up=start();
  Serial.printf("wifi=%s ssid=%s url=http://192.168.4.1\n",up?"up":"FAIL",ssid.c_str());
}
void loop(){
  pump();
  if(readyFlag){readyFlag=false;up=configure();Serial.printf("c3 restarted, wifi=%s\n",up?"up":"FAIL");}
  for(int l=0;l<links;l++)if(tooBig[l]||req[l].length())handle(l);
  // Health check while idle; full restart of the AT side if it stops answering.
  static uint32_t lastCheck=0;static int misses=0;
  if(millis()-lastCheck>15000){
    lastCheck=millis();
    if(up&&cmd("AT"))misses=0;else if(!up||++misses>=3){misses=0;up=start();Serial.printf("at restart, wifi=%s\n",up?"up":"FAIL");}
  }
  delay(1);
}
}
