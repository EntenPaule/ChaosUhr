#pragma once
// Included after auth/CSRF helpers. Small stack candidate, separate atomic sidecar.
static void colorsStatusApi(){
 if(!auth())return;
 JsonDocument doc;doc["storageReady"]=animations.ready();
 auto colors=doc["colors"].to<JsonObject>(),defaults=doc["defaults"].to<JsonObject>();
 const auto fallback=defaultDisplayColors();
 for(uint8_t i=0;i<COLOR_REGIONS;++i){
  char text[8];snprintf(text,sizeof text,"#%06lx",static_cast<unsigned long>((fallback.rgb[i].value()&0xffffffu)));defaults[colorKey(i)]=text;
  if(displayColors.overrides&(1u<<i)){snprintf(text,sizeof text,"#%06lx",static_cast<unsigned long>((displayColors.rgb[i].value()&0xffffffu)));colors[colorKey(i)]=text;}
  else colors[colorKey(i)]="auto";
 }
 doc["configError"]=errorText(errorDefinition(colorStorage.errorCode()).code);
 String output;serializeJson(doc,output);server.sendHeader("Cache-Control","no-store");server.send(200,"application/json",output);
}
static void colorsSaveApi(){
 if(!auth())return;
 if(!publicAccess.validMutationToken()){sendError(server,403,ErrorCode::AUTH_CSRF);return;}
 if(!server.args()||server.args()>COLOR_REGIONS){sendError(server,400,ErrorCode::HTTP_ARGUMENTS);return;}
 auto next=displayColors;uint16_t seen=0;
 for(int i=0;i<server.args();++i){
  const String key=server.argName(i),value=server.arg(i);uint8_t region=0;
  for(;region<COLOR_REGIONS&&key!=colorKey(region);++region){}
  if(region==COLOR_REGIONS){sendError(server,400,ErrorCode::CFG_UNKNOWN);return;}
  if(seen&(1u<<region)){sendError(server,400,ErrorCode::CFG_DUPLICATE);return;}seen|=1u<<region;
  if(value.length()!=strlen(value.c_str())||!applyDisplayColor(next,region,value.c_str())){sendError(server,400,ErrorCode::CFG_VALUE);return;}
 }
 if(!colorStorage.save(displayColors,next)){sendError(server,507,colorStorage.errorCode());return;}
 server.send(200,"application/json","{\"ok\":true}");
}
