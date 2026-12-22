#include <M5Unified.h>

static int slot,used,under,at;
static int16_t buffers[3][4096];
static void face(int);
static bool flushAudio(){
 if(!used)return true;
 unsigned t=millis();
 while(M5.Speaker.isPlaying(0)>=2){if(millis()-t>3000)return false;delay(1);}
 if(at>4096&&!M5.Speaker.isPlaying(0))under++;
 if(!M5.Speaker.playRaw(buffers[slot],used,24000,false,1,0))return false;
 face(slot+1);slot=(slot+1)%3;used=0;return true;
}
static bool playBlock(const int16_t*x,int n){
 for(int i=0;i<n;i++){
  buffers[slot][used++]=x[i];++at;
  if(used==4096&&!flushAudio())return false;
 }
 return true;
}
