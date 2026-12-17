#pragma once
#include <Arduino.h>
#ifndef ARDUINO_ARCH_ESP32
#include <ArduinoJson.h>
#endif
// T-PicoC3 reference wiring. USB orientation selects the exposed controller.
namespace ClipBoard {
  constexpr int picoTx=8,picoRx=9,c3Tx=7,c3Rx=6;
  constexpr unsigned long baud=38400;
  constexpr size_t maxPacket=768;
}
constexpr const char* clipScenes[]={"gothic","hearts","stars","matrix","glitch","pink","butterfly","waves","pixel","bats","moon","sakura","retro","text","donut","fire","plasma"};
constexpr size_t sceneCount=sizeof(clipScenes)/sizeof(clipScenes[0]);
struct ClipConfig {
  String scene="gothic", text="MONSTER HIGH", fg="#ff6bbe", bg="#200c29", motion="scroll", layout="both", font="pixel";
  uint8_t speed=5, brightness=40, size=2, rotate=0, border=0, bold=0, eco=0;
};
inline bool validHex(const String &s) {
  if(s.length()!=7||s[0]!='#')return false;
  for(uint8_t i=1;i<7;i++) {char c=s[i];if(!((c>='0'&&c<='9')||(c>='a'&&c<='f')||(c>='A'&&c<='F')))return false;}return true;
}
// layout: animation + text, animation only, or text only. font: built-in pixel or Adafruit GFX FreeFonts.
inline bool validLayout(const String &s){return s=="both"||s=="anim"||s=="text";}
inline bool validFont(const String &s){return s=="pixel"||s=="sans"||s=="serif"||s=="mono"||s=="retro";}
inline bool validScene(const String &s){
  for(auto name:clipScenes)if(s==name)return true;
  return false;
}
#ifdef ARDUINO_ARCH_ESP32
#include "codec.h"
#else
inline bool parseConfig(JsonVariantConst v, ClipConfig &out) {
  if(!v.is<JsonObjectConst>() || !v["v"].is<int>() || v["v"].as<int>()!=1) return false;
  for(auto field:{"scene","text","fg","bg","motion"})if(!v[field].is<const char*>())return false;
  for(auto field:{"speed","brightness","size","rotate"})if(!v[field].is<int>())return false;
  ClipConfig c;c.scene=v["scene"].as<const char*>(); c.text=v["text"].as<const char*>(); c.fg=v["fg"].as<const char*>(); c.bg=v["bg"].as<const char*>(); c.motion=v["motion"].as<const char*>();
  int sp=v["speed"], br=v["brightness"], sz=v["size"], rot=v["rotate"];
  if(!validScene(c.scene)||!validHex(c.fg)||!validHex(c.bg)||c.text.length()>40||sp<1||sp>10||br<5||br>100||sz<1||sz>3||rot<0||rot>1||!(c.motion=="scroll"||c.motion=="fixed"||c.motion=="blink"))return false;
  for(unsigned i=0;i<c.text.length();i++)if(c.text[i]<32||c.text[i]>126)return false;
  for(auto field:{"border","bold","eco"}){
    if(!v[field].isNull()&&(!v[field].is<int>()||v[field].as<int>()<0||v[field].as<int>()>1))return false;
  }
  for(auto field:{"layout","font"})if(!v[field].isNull()&&!v[field].is<const char*>())return false;
  c.layout=v["layout"]|"both";c.font=v["font"]|"pixel";
  if(!validLayout(c.layout)||!validFont(c.font))return false;
  c.border=v["border"]|0;c.bold=v["bold"]|0;c.eco=v["eco"]|0;
  c.speed=sp;c.brightness=br;c.size=sz;c.rotate=rot;out=c;return true;
}
inline void putConfig(JsonObject o,const ClipConfig &c){
  o["border"]=c.border;o["bold"]=c.bold;o["eco"]=c.eco;o["v"]=1;o["scene"]=c.scene;o["text"]=c.text;o["fg"]=c.fg;o["bg"]=c.bg;o["motion"]=c.motion;o["speed"]=c.speed;o["brightness"]=c.brightness;o["size"]=c.size;o["rotate"]=c.rotate;o["layout"]=c.layout;o["font"]=c.font;
}
inline String configString(const ClipConfig &c){JsonDocument j;putConfig(j.to<JsonObject>(),c);String s;serializeJson(j,s);return s;}
#endif
inline uint16_t rgb565(const String &hex){uint32_t n=strtoul(hex.c_str()+1,nullptr,16);uint8_t r=n>>16,g=n>>8,b=n;return ((r&0xf8)<<8)|((g&0xfc)<<3)|(b>>3);}
