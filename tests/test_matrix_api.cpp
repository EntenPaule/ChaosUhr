#include <ArduinoJson.h>
#include "matrix_storage.h"
#include "memory_animation_fs.h"
#include <cassert>
#include <cstdio>
using String=std::string;
#include "error_response.h"
static bool authorized=true,csrf=true;
static bool auth(){return authorized;}
static struct {unsigned restarts=0;bool validMutationToken(){return csrf;}void restartAfterUpdate(){++restarts;}} publicAccess;
static MemoryAnimationFS filesystem;
static MatrixGeometry matrixGeometry;
static MatrixStorage<MemoryAnimationFS,AnimationFile> matrixStorage(filesystem);
static struct {bool ready(){return true;}} animations;
static struct {
 std::vector<std::pair<String,String>> fields;int status=0;String body;
 int args(){return fields.size();}String argName(int i){return fields.at(i).first;}String arg(int i){return fields.at(i).second;}
 void send(int code,const char*,String data){status=code;body=data;}
 void sendHeader(const char*,const char*){}
} server;
#include "matrix_api.h"
int main(){
 server.fields={{"width","32"},{"height","16"},{"panelWidth","16"},{"panelHeight","16"},{"tileCorner","0"},{"tileVertical","0"},{"tileZigzag","0"},{"alternateRotate","0"},{"scale","0"}};
 const auto good=server.fields;authorized=false;matrixSaveApi();assert(filesystem.writeCalls==0);authorized=true;csrf=false;matrixSaveApi();assert(server.status==403&&filesystem.writeCalls==0);csrf=true;
 matrixSaveApi();assert(server.status==200&&publicAccess.restarts==1&&matrixGeometry.width==20);MatrixGeometry loaded;assert(matrixStorage.load(loaded)&&loaded.width==32);
 const auto writes=filesystem.writeCalls;for(unsigned kind=0;kind<6;++kind){server.fields=good;if(kind==0)server.fields[0].second="33";if(kind==1)server.fields[2].second="15";if(kind==2)server.fields[1].second="32";if(kind==3)server.fields[1].first="width";if(kind==4)server.fields[0].second=String("32\0x",4);if(kind==5)server.fields[0].first="unknown";matrixSaveApi();assert(server.status==400&&filesystem.writeCalls==writes&&publicAccess.restarts==1);}
 server.fields=good;filesystem.renameFails=true;matrixSaveApi();assert(server.status==507&&publicAccess.restarts==1);filesystem.renameFails=false;
 matrixGeometry=loaded;matrixSaveApi();assert(server.status==200&&publicAccess.restarts==1);matrixStatusApi();JsonDocument doc;assert(!deserializeJson(doc,server.body));assert(doc["geometry"]["width"]==32&&doc["maxPixels"]==512);assert(filesystem.formats==0);
 server.fields=good;server.fields.push_back({"rotations","01"});matrixSaveApi();assert(server.status==200&&publicAccess.restarts==2);assert(matrixStorage.load(loaded)&&loaded.rotation(0)==0&&loaded.rotation(1)==1);
 const auto protectedBytes=*filesystem.files.at(matrixStorage.path());
 for(const auto& bad:std::vector<String>{"0","000","04",String("0\0",2),String(513,'0')}){server.fields.back().second=bad;matrixSaveApi();assert(server.status==400&&*filesystem.files.at(matrixStorage.path())==protectedBytes&&publicAccess.restarts==2);}
 server.fields=good;server.fields.push_back({"rotations","01"});server.fields.push_back({"rotations","01"});matrixSaveApi();assert(server.status==400);
 matrixGeometry=loaded;matrixStatusApi();assert(!deserializeJson(doc,server.body));assert(doc["geometry"]["rotations"]=="01");
 server.fields=good;matrixSaveApi();assert(server.status==200&&publicAccess.restarts==2);assert(matrixStorage.load(loaded)&&loaded.rotation(1)==1);
 // The HTTP form remains bounded even for 512 single-pixel modules.
 server.fields=good;server.fields[2].second="1";server.fields[3].second="1";server.fields.push_back({"rotations",String(512,'3')});matrixSaveApi();assert(server.status==200&&publicAccess.restarts==3);assert(matrixStorage.load(loaded)&&loaded.rotation(511)==3);
 puts("PASS actual matrix API: auth/CSRF, strict whole-record values/duplicates/NUL/size, atomic failure, active state preserved until boot and no-op without reboot");
}
