#include <ArduinoJson.h>
#include "color_storage.h"
#include "memory_animation_fs.h"
#include <cassert>
#include <cstdio>
using String=std::string;
#include "error_response.h"
static bool authorized=true,csrf=true;
static bool auth(){return authorized;}
static struct {bool validMutationToken(){return csrf;}} publicAccess;
static MemoryAnimationFS filesystem;
static DisplayColors displayColors=defaultDisplayColors();
static ColorStorage<MemoryAnimationFS,AnimationFile> colorStorage(filesystem);
static struct {bool ready(){return true;}} animations;
static struct {
 std::vector<std::pair<String,String>> fields;int status=0;String body;
 int args(){return fields.size();}String argName(int i){return fields.at(i).first;}String arg(int i){return fields.at(i).second;}
 void send(int code,const char*,String data){status=code;body=data;}
 void sendHeader(const char*,const char*){}
} server;
#include "color_api.h"
int main(){
 server.fields={{"clock","#0102ff"},{"sensor3","#000000"}};
 authorized=false;colorsSaveApi();assert(filesystem.writeCalls==0);authorized=true;
 csrf=false;colorsSaveApi();assert(server.status==403&&filesystem.writeCalls==0);csrf=true;
 colorsSaveApi();assert(server.status==200&&displayColors.rgb[0].value()==0x0102ff&&(displayColors.overrides&(1<<COLOR_SENSOR3)));
 const auto writes=filesystem.writeCalls;colorsSaveApi();assert(filesystem.writeCalls==writes);
 for(auto fields:std::vector<std::vector<std::pair<String,String>>>{{{"clock","#1000000"}},{{"clock","#000000"},{"clock","auto"}},{{"clock","#000000"},{"date","red"}},{{"password","red"}},{{"clock",String("#123456\0",8)}}}){
  server.fields=fields;colorsSaveApi();assert(server.status==400&&displayColors.rgb[0].value()==0x0102ff&&filesystem.writeCalls==writes);
 }
 server.fields={{"clock","auto"}};filesystem.renameFails=true;colorsSaveApi();assert(server.status==507&&(displayColors.overrides&1));filesystem.renameFails=false;
 colorsSaveApi();assert(server.status==200&&!(displayColors.overrides&1)&&(displayColors.overrides&(1<<COLOR_SENSOR3)));
 colorsStatusApi();JsonDocument doc;assert(!deserializeJson(doc,server.body));assert(doc["colors"]["clock"]=="auto"&&doc["colors"]["sensor3"]=="#000000");assert(doc["defaults"]["clock"]=="#00b4f0");assert(filesystem.formats==0);
 puts("PASS actual color API: auth/CSRF, strict RGB/duplicates/unknown/NUL rejection, partial atomic save, storage failures, safe persisted status and unchanged unspecified regions");
}
