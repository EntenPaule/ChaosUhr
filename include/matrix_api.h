#pragma once
// ESP32 only; same session/CSRF/origin policy as existing settings APIs.
static void matrixStatusApi(){
 if(!auth())return;
 JsonDocument doc;doc["storageReady"]=animations.ready();doc["maxPixels"]=MATRIX_MAX_PIXELS;
 auto data=doc["geometry"].to<JsonObject>();
 data["width"]=matrixGeometry.width;data["height"]=matrixGeometry.height;
 data["panelWidth"]=matrixGeometry.panelWidth;data["panelHeight"]=matrixGeometry.panelHeight;
 data["tileCorner"]=matrixGeometry.tileCorner;data["tileVertical"]=matrixGeometry.tileVertical;data["tileZigzag"]=matrixGeometry.tileZigzag;
 data["alternateRotate"]=matrixGeometry.alternateRotate;data["scale"]=matrixGeometry.scale;
 String rotations;const uint16_t count=uint16_t(matrixGeometry.width/matrixGeometry.panelWidth)*(matrixGeometry.height/matrixGeometry.panelHeight);
 rotations.reserve(count);
 for(uint16_t i=0;i<count;++i)rotations+=char('0'+matrixGeometry.rotation(i));
 data["rotations"]=rotations;
 doc["configError"]=errorText(errorDefinition(matrixStorage.errorCode()).code);
 String output;serializeJson(doc,output);server.sendHeader("Cache-Control","no-store");server.send(200,"application/json",output);
}
static void matrixSaveApi(){
 if(!auth())return;
 if(!publicAccess.validMutationToken()){sendError(server,403,ErrorCode::AUTH_CSRF);return;}
 if(server.args()!=9&&server.args()!=10){sendError(server,400,ErrorCode::HTTP_ARGUMENTS);return;}
 MatrixGeometry next=matrixGeometry;uint16_t seen=0;String rotations;bool hasRotations=false;
 for(int i=0;i<server.args();++i){
  const String key=server.argName(i),value=server.arg(i);uint8_t* field=nullptr;uint8_t maximum=32,bit=0;
  if(key=="rotations"){
   if(hasRotations){sendError(server,400,ErrorCode::CFG_DUPLICATE);return;}
   hasRotations=true;rotations=value;continue;
  }
  if(key=="width"){field=&next.width;bit=0;}else if(key=="height"){field=&next.height;bit=1;}
  else if(key=="panelWidth"){field=&next.panelWidth;bit=2;}else if(key=="panelHeight"){field=&next.panelHeight;bit=3;}
  else if(key=="tileCorner"){field=&next.tileCorner;maximum=3;bit=4;}
  else if(key=="tileVertical"){field=&next.tileVertical;maximum=1;bit=5;}
  else if(key=="tileZigzag"){field=&next.tileZigzag;maximum=1;bit=6;}
  else if(key=="alternateRotate"){field=&next.alternateRotate;maximum=1;bit=7;}
  else if(key=="scale"){field=&next.scale;maximum=1;bit=8;}
  else{sendError(server,400,ErrorCode::CFG_UNKNOWN);return;}
  if(seen&(1u<<bit)){sendError(server,400,ErrorCode::CFG_DUPLICATE);return;}seen|=1u<<bit;
  if(value.length()!=strlen(value.c_str())||!parseSetting(value.c_str(),0,maximum,*field)){sendError(server,400,ErrorCode::CFG_RANGE);return;}
 }
 if(seen!=511){sendError(server,400,ErrorCode::HTTP_ARGUMENTS);return;}
 // Validate dimensions before calculating a module count. No division by zero.
 memset(next.rotations,0,sizeof next.rotations);
 if(!validMatrixGeometry(next)){sendError(server,400,ErrorCode::CFG_RANGE);return;}
 const uint16_t count=uint16_t(next.width/next.panelWidth)*(next.height/next.panelHeight);
 if(hasRotations){
  if(rotations.length()!=count){sendError(server,400,ErrorCode::CFG_RANGE);return;}
  for(uint16_t i=0;i<count;++i){const char c=rotations.c_str()[i];if(c<'0'||c>'3'){sendError(server,400,ErrorCode::CFG_RANGE);return;}next.setRotation(i,c-'0');}
 }else if(next.width==matrixGeometry.width&&next.height==matrixGeometry.height&&next.panelWidth==matrixGeometry.panelWidth&&next.panelHeight==matrixGeometry.panelHeight)memcpy(next.rotations,matrixGeometry.rotations,sizeof next.rotations);
 if(!validMatrixGeometry(next)){sendError(server,400,ErrorCode::CFG_RANGE);return;}
 const bool changed=memcmp(&matrixGeometry,&next,sizeof next)!=0;
 if(!matrixStorage.save(matrixGeometry,next)){sendError(server,507,matrixStorage.errorCode());return;}
 server.send(200,"application/json",changed?"{\"ok\":true,\"restarting\":true}":"{\"ok\":true}");
 // Keep active geometry/controller length unchanged until the scheduled boot.
 if(changed)publicAccess.restartAfterUpdate();
}
