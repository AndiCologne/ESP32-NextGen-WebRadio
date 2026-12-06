#include <WiFi.h>
//Includes from ESP8266audio
#include "AudioFileSourceICYStream.h" //input stream
#include "AudioFileSourceBuffer.h"    //input buffer
#include "AudioGeneratorMP3.h"        //decoder
#include "AudioOutputDACMono.h"       //output to internal DAC (GPIO25 / GPIO26), own class

//buffer size for stream buffering
const int preallocateBufferSize = 48*1024;   // ~3 s at 128 kbit/s (80k leaves too little RAM on core 3.x)
const int preallocateCodecSize = 29192;         // MP3 codec max mem needed
//pointer to preallocated memory
void *preallocateBuffer = NULL;
void *preallocateCodec = NULL;

//instances for audio components
AudioGenerator *decoder = NULL;
AudioFileSourceICYStream *file = NULL;
AudioFileSourceBuffer *buff = NULL;
AudioOutputDACMono *out;

//current song title: streamTitle[] (declared in ESPwebRadio.ino)

//callback function will be called if meta data were found in input stream
void MDCallback(void *cbData, const char *type, bool isUnicode, const char *string)
{
  const char *ptr = reinterpret_cast<const char *>(cbData);
  (void) isUnicode; // Punt this ball for now
  // Note that the type and string may be in PROGMEM, so copy them to RAM for printf
  char s1[32], s2[64];
  strncpy_P(s1, type, sizeof(s1));
  s1[sizeof(s1)-1]=0;
  strncpy_P(s2, string, sizeof(s2));
  s2[sizeof(s2)-1]=0;
  Serial.printf("METADATA(%s) '%s' = '%s'\n", ptr ? ptr : "", s1, s2);  // ptr is NULL -> must not go into %s
  if (strcmp(s1, "StreamTitle") == 0) {
    strncpy_P(streamTitle, string, sizeof(streamTitle));
    streamTitle[sizeof(streamTitle)-1] = 0;
  }
  Serial.flush();
}

//stop playing the input stream release memory, delete instances
void stopPlaying() {
  if (decoder)  {
    decoder->stop();
    delete decoder;
    decoder = NULL;
  }
  if (buff)  {
    buff->close();
    delete buff;
    buff = NULL;
  }
  if (file)  {
    file->close();
    delete file;
    file = NULL;
  }
}

//start playing a stream from current active station
void startUrl() {
  stopPlaying();  //first close existing streams
  streamTitle[0] = 0;
  //open input file for selected url
  Serial.printf("Active station %s\n",stationlist[actStation].url);
  file = new AudioFileSourceICYStream(stationlist[actStation].url);
  //register callback for meta data
  file->RegisterMetadataCB(MDCallback, NULL); 
  //create a new buffer which uses the preallocated memory
  buff = new AudioFileSourceBuffer(file, preallocateBuffer, preallocateBufferSize);
  Serial.printf("sourcebuffer created - Free mem=%u, largest block=%u\n", ESP.getFreeHeap(), ESP.getMaxAllocHeap());
  //create and start a new decoder
  decoder = (AudioGenerator*) new AudioGeneratorMP3(preallocateCodec, preallocateCodecSize);
  Serial.printf_P(PSTR("created decoder\n"));
  Serial.printf_P("Decoder start...\n");
  decoder->begin(buff, out);
}

// to be called in 'setup()'
void setup_audio()
{
  audioLogger = &Serial;   //show error messages of ESP8266Audio
  //reserve buffer für for decoder and stream
  preallocateBuffer = malloc(preallocateBufferSize);          // Stream-file-buffer
  preallocateCodec = malloc(preallocateCodecSize);            // Decoder- buffer
  if (!preallocateBuffer || !preallocateCodec)
  {
    Serial.printf_P(PSTR("FATAL ERROR:  Unable to preallocate %d bytes for app\n"), preallocateBufferSize+preallocateCodecSize);
    while(1){
      yield(); // Infinite halt
    }
  } 
  //create output to the internal DAC: right = GPIO25, left = GPIO26
  out = new AudioOutputDACMono();
  out->SetGain(0.8);
  
}

// to be called in 'loop()'
int loop_audio()
{
  //print statistics every 5 s: real output rate, stream buffer fill, clipping, heap
  static uint32_t lastStat = 0, lastBytes = 0, lastClip = 0;
  if (millis() - lastStat >= 5000) {
    uint32_t dt = millis() - lastStat;
    Serial.printf("STAT dac=%lu Hz buffer=%lu/%d clip=%lu maxgap=%lu ms heap=%u rssi=%d\n",
      (unsigned long)((uint64_t)(out->bytesToDma - lastBytes) * 1000 / dt),
      (unsigned long)(buff ? buff->getFillLevel() : 0), preallocateBufferSize,
      (unsigned long)(out->clipped - lastClip), (unsigned long)out->maxGap, ESP.getFreeHeap(), WiFi.RSSI());
    lastStat = millis(); lastBytes = out->bytesToDma; lastClip = out->clipped; out->maxGap = 0;
  }
  if (decoder && decoder->isRunning()) {
    if (!decoder->loop()) {
      decoder->stop();
    } else if (streamErrors) {
      streamErrors = 0;     //stream is playing again -> remove error message
      if (strcmp(streamTitle, "Sender nicht erreichbar") == 0) streamTitle[0] = 0;
    }
    return(true);
  }
  return(false);
}

  
