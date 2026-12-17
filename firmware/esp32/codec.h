#pragma once
#include <cJSON.h>
#include <memory>
using JsonOwner=std::unique_ptr<cJSON,decltype(&cJSON_Delete)>;
inline JsonOwner readPacket(const String &raw){
  // Bound parser recursion before invoking cJSON. Packets contain only flat objects.
  bool quoted=false,escape=false;
  int depth=0;
  if(raw.length()>ClipBoard::maxPacket || strlen(raw.c_str())!=raw.length() || raw.indexOf("\\u0000")>=0)
    return JsonOwner(nullptr,cJSON_Delete);
  for(char ch:raw){
    if(escape){escape=false;continue;}
    if(quoted&&ch=='\\'){escape=true;continue;}
    if(ch=='"')quoted=!quoted;
    if(quoted)continue;
    if(ch=='[' || (ch=='{' && ++depth>2))return JsonOwner(nullptr,cJSON_Delete);
    if(ch=='}')depth--;
  }
  return JsonOwner(cJSON_ParseWithOpts(raw.c_str(),nullptr,true),cJSON_Delete);
}
inline cJSON* field(const cJSON* object,const char* key){
  return cJSON_GetObjectItemCaseSensitive(object,key);
}
inline const char* stringField(const cJSON* obj,const char* key){
  auto item=field(obj,key);
  return cJSON_IsString(item)?item->valuestring:"";
}
inline bool parseConfig(const String &raw,ClipConfig &out){
  auto doc=readPacket(raw);
  auto obj=doc.get();
  if(!cJSON_IsObject(obj))return false;
  for(auto key:{"scene","text","fg","bg","motion"})
    if(!cJSON_IsString(field(obj,key)))return false;
  auto integer=[obj](const char* key,int low,int high,int fallback=-1){
    auto item=field(obj,key);
    if(!item)return fallback;
    if(!cJSON_IsNumber(item)||item->valuedouble!=item->valueint||item->valueint<low||item->valueint>high)return -1;
    return item->valueint;
  };
  int speed=integer("speed",1,10),br=integer("brightness",5,100),sz=integer("size",1,3);
  int rot=integer("rotate",0,1),border=integer("border",0,1,0),bold=integer("bold",0,1,0),eco=integer("eco",0,1,0);
  if(integer("v",1,1)!=1||speed<0||br<0||sz<0||rot<0||border<0||bold<0||eco<0)return false;
  ClipConfig c;
  c.scene=stringField(obj,"scene");c.text=stringField(obj,"text");c.motion=stringField(obj,"motion");
  c.fg=stringField(obj,"fg");c.bg=stringField(obj,"bg");
  for(auto key:{"layout","font"})if(field(obj,key)&&!cJSON_IsString(field(obj,key)))return false;
  if(field(obj,"layout"))c.layout=stringField(obj,"layout");
  if(field(obj,"font"))c.font=stringField(obj,"font");
  if(!validScene(c.scene)||!validHex(c.fg)||!validHex(c.bg)||c.text.length()>40||
     !(c.motion=="scroll"||c.motion=="fixed"||c.motion=="blink")||!validLayout(c.layout)||!validFont(c.font))return false;
  for(char ch:c.text)if(ch<32||ch>126)return false;
  c.speed=speed;c.brightness=br;c.size=sz;c.rotate=rot;c.border=border;c.bold=bold;c.eco=eco;
  out=c;
  return true;
}
inline String configString(const ClipConfig &c){
  String text=c.text;
  text.replace("\\","\\\\");text.replace("\"","\\\"");
  char buffer[384];
  int n=snprintf(buffer,sizeof(buffer),
    R"({"v":1,"scene":"%s","text":"%s","fg":"%s","bg":"%s","motion":"%s","speed":%u,"brightness":%u,"size":%u,"rotate":%u,"border":%u,"bold":%u,"eco":%u,"layout":"%s","font":"%s"})",
    c.scene.c_str(),text.c_str(),c.fg.c_str(),c.bg.c_str(),c.motion.c_str(),
    c.speed,c.brightness,c.size,c.rotate,c.border,c.bold,c.eco,c.layout.c_str(),c.font.c_str());
  return n>0&&n<int(sizeof(buffer))?String(buffer):String();
}
