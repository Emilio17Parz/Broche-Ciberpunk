// T-PicoC3 ESP32-C3: Arduino-ESP32, ESP-IDF cJSON.
#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>

#include <esp_system.h>
#include "config.h"
#include "web_page.h"
WebServer server(80);
Preferences prefs;
ClipConfig current;
HardwareSerial &picoUart=Serial1;
String line,token,apName,apPass;
bool serving=false;
bool lineOverflow=false,displayReady=false;
uint32_t nextID=1,ackID=0,lastSync=0,lastAck=0;uint32_t waitingID=0,roundTrip=0;bool ackOK=false,needSync=true;
void pollLink(){
  while(picoUart.available()){
    char c=picoUart.read();
    if(c=='\n'){if(!lineOverflow&&line.length()){
      auto packet=readPacket(line);
      auto obj=packet.get();
      String type=stringField(obj,"type");
      if(type=="ready"){needSync=true;displayReady=false;ackID=0;}
      else if(type=="alive"&&displayReady&&!needSync){lastAck=millis();}
      else if(type=="ack"&&waitingID){
        auto id=field(obj,"id");
        if(cJSON_IsNumber(id)&&id->valuedouble==waitingID){
          ackID=waitingID;
          ackOK=cJSON_IsTrue(field(obj,"ok"));
          if(ackOK){lastAck=millis();displayReady=true;}
        }
      }
    }
      line="";lineOverflow=false;
    }else if(c!='\r'&&!lineOverflow){if(line.length()>=ClipBoard::maxPacket){line="";lineOverflow=true;}else line+=c;}
  }
}
bool sendConfig(const ClipConfig &c){
  uint32_t id=nextID++;if(nextID==0)nextID=1;waitingID=id;ackID=0;ackOK=false;
  String payload=configString(c);
  if(!payload.length()){waitingID=0;return false;}
  picoUart.printf(R"({"type":"config","id":%lu,"config":%s})" "\n",(unsigned long)id,payload.c_str());
  uint32_t began=millis();while(millis()-began<900){pollLink();if(ackID==id){roundTrip=millis()-began;waitingID=0;return ackOK;}delay(2);}waitingID=0;displayReady=false;return false;
}
String randomHex(uint8_t count){const char* chars="0123456789abcdef";String s;s.reserve(count);for(int i=0;i<count;i++)s+=chars[esp_random()&15];return s;}
void sendJSON(int code,const String &s){
  server.sendHeader("Cache-Control","no-store");server.send(code,"application/json",s);
}
void errorJSON(int status,const char* error){
  // Only fixed ASCII messages from this sketch.
  sendJSON(status,String(R"({"ok":false,"error":")")+error+R"("})");
}
bool sameOrigin(){
  String origin=server.header("Origin");
  if(server.hostHeader()!="192.168.4.1"&&server.hostHeader()!="cyberclip.local")return false;
  return origin.isEmpty()||origin=="http://192.168.4.1"||origin=="http://cyberclip.local";
}
void handleStatus(){
  if(!sameOrigin()){errorJSON(403,"Origen invalido");return;}
  String body=String(R"({"device":"T-PicoC3","token":")")+token+R"(","displayReady":)";
  body+=(displayReady&&!needSync?"true":"false");
  body+=R"(,"uartMs":)";body+=roundTrip;
  body+=R"(,"heap":)";body+=ESP.getFreeHeap();
  body+=R"(,"config":)";body+=configString(current);body+="}";
  sendJSON(200,body);
}
void handleConfig(){
  if(token.length()!=32||!sameOrigin()||server.header("X-Clip-Token")!=token){errorJSON(403,"Acceso no autorizado");return;}
  String type=server.header("Content-Type");if(!type.startsWith("application/json")){errorJSON(415,"Se requiere JSON");return;}
  String body=server.arg("plain");if(body.length()>ClipBoard::maxPacket){errorJSON(413,"Configuracion demasiado grande");return;}
  ClipConfig desired;if(!parseConfig(body,desired)){errorJSON(400,"Configuracion invalida");return;}
  if(!sendConfig(desired)){needSync=true;errorJSON(503,"La pantalla no confirmo");return;}
  String encoded=configString(desired);
  String previous=prefs.getString("config","");
  if(encoded.isEmpty()||(previous!=encoded&&
     (prefs.putString("config",encoded)!=encoded.length()||prefs.getString("config","")!=encoded))){
    sendConfig(current);needSync=true;errorJSON(500,"No se pudo verificar NVS");return;
  }
  current=desired;needSync=false;lastSync=millis();sendJSON(200,R"({"ok":true})");
}
void setup(){
  Serial.begin(115200);
  // UART1 with wired-in RX/TX pins, see LilyGO issue #14.
  picoUart.begin(ClipBoard::baud,SERIAL_8N1,ClipBoard::c3Rx,ClipBoard::c3Tx);line.reserve(ClipBoard::maxPacket);
  if(!prefs.begin("cyberclip",false)){Serial.println("Error NVS");return;}
  String raw=prefs.getString("config","");parseConfig(raw,current);
  WiFi.mode(WIFI_AP);
  apPass=prefs.getString("apPass","");if(apPass.length()<8){apPass=randomHex(12);if(prefs.putString("apPass",apPass)!=12||prefs.getString("apPass","")!=apPass)return;}
  uint64_t mac=ESP.getEfuseMac();char suffix[7];snprintf(suffix,sizeof(suffix),"%06X",(unsigned int)(mac&0xffffff));apName=String("CyberClip-")+suffix;
  token=randomHex(32);
  if(apPass.length()<8||token.length()!=32)return;
  bool started=WiFi.softAP(apName.c_str(),apPass.c_str(),1,0,2);
  Serial.println();Serial.println(started?"CyberClip AP listo":"Error Wi-Fi AP");if(!started)return;
  Serial.println(apName);Serial.println(apPass);Serial.println(WiFi.softAPIP());
  const char* headers[]={"Origin","Content-Type","X-Clip-Token"};server.collectHeaders(headers,3);
  server.on("/",HTTP_GET,[]{server.sendHeader("Cache-Control","no-store");server.send_P(200,"text/html; charset=utf-8",WEB_PAGE);});
  server.on("/api/status",HTTP_GET,handleStatus);server.on("/api/config",HTTP_POST,handleConfig);
  server.onNotFound([](){errorJSON(404,"No encontrado");});server.begin();serving=true;
}
void loop(){
  pollLink();
  // Probe periodically without resetting the animation when the peer is healthy.
  if(millis()-lastAck>8000)displayReady=false;
  if(serving)server.handleClient();
  if((needSync||!displayReady)&&millis()-lastSync>1500){lastSync=millis();needSync=!sendConfig(current);}
  // Heartbeat confirms the peer without restarting an animation.
  static uint32_t heartbeat=0;
  if(displayReady&&millis()-heartbeat>3000){heartbeat=millis();picoUart.print(R"({"type":"heartbeat"})" "\n");}
  delay(2);
}
