#pragma once
#include <Arduino.h>
#include <ArduinoJson.h>
struct ClipConfig {
  String scene="gothic", text="MONSTER HIGH", fg="#ff6bbe", bg="#200c29", motion="scroll";
  uint8_t speed=5, brightness=40, size=2, rotate=0, border=0, bold=0, eco=0;
};
inline bool validHex(const String &s) {
  if(s.length()!=7||s[0]!='#')return false;
  for(uint8_t i=1;i<7;i++) {char c=s[i];if(!((c>='0'&&c<='9')||(c>='a'&&c<='f')||(c>='A'&&c<='F')))return false;}return true;
}
inline bool validScene(const String &s){
  const char* all[]={"gothic","hearts","stars","matrix","glitch","butterfly","waves","pixel","text","pink","bats","moon","sakura","retro"};
  for(auto name:all)if(s==name)return true;return false;
}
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
  c.border=v["border"]|0;c.bold=v["bold"]|0;c.eco=v["eco"]|0;
  c.speed=sp;c.brightness=br;c.size=sz;c.rotate=rot;out=c;return true;
}
inline void putConfig(JsonObject o,const ClipConfig &c){
  o["border"]=c.border;o["bold"]=c.bold;o["eco"]=c.eco;o["v"]=1;o["scene"]=c.scene;o["text"]=c.text;o["fg"]=c.fg;o["bg"]=c.bg;o["motion"]=c.motion;o["speed"]=c.speed;o["brightness"]=c.brightness;o["size"]=c.size;o["rotate"]=c.rotate;
}
inline String configString(const ClipConfig &c){JsonDocument j;putConfig(j.to<JsonObject>(),c);String s;serializeJson(j,s);return s;}
inline uint16_t rgb565(const String &hex){uint32_t n=strtoul(hex.c_str()+1,nullptr,16);uint8_t r=n>>16,g=n>>8,b=n;return ((r&0xf8)<<8)|((g&0xfc)<<3)|(b>>3);}
