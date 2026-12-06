// Audio output to the internal 8-bit DAC of the ESP32 (GPIO25 + GPIO26)
//
// Replaces AudioOutputInternalDAC from ESP8266Audio, which uses only
// 2 x 256 bytes DMA buffer (~6 ms) -> crackling, and ignores SetGain().
//
// Sound improvements for the 8-bit DAC:
// - 2x oversampling (linear interpolation, DAC runs at 2 x sample rate)
// - 2nd order noise shaping: the quantisation error is fed back so that the
//   8-bit noise is moved to high frequencies (inaudible / not reproduced by
//   small speakers) instead of a broadband "AM radio" hiss
// - stereo is mixed to mono and sent simultaneously to both DAC channels
// - non-blocking: ConsumeSample() returns false when the DMA is full, so the
//   main loop keeps running (rotary encoder, display, webinterface)
#pragma once
#include "AudioOutput.h"
#include <driver/dac_continuous.h>

class AudioOutputDACMono : public AudioOutput {
  static const int OVERSAMPLE = 2;
  static const int BUF_SIZE = 1024;  // bytes per DMA buffer (ESP32 doubles it internally, limit 4092)
  static const int DESC_NUM = 12;    // 12 x 1024 bytes = ~128 ms at 96 kHz

  dac_continuous_handle_t dac = nullptr;
  uint8_t buf[BUF_SIZE];
  int fill = 0;
  int gainQ8 = 256;                  // gain * 256
  int32_t prev = 0;                  // previous input sample (for interpolation)
  int32_t e1 = 0, e2 = 0;            // last quantisation errors (noise shaping)

  void dacStart() {
    dac_continuous_config_t cfg = {
      .chan_mask = DAC_CHANNEL_MASK_ALL,
      .desc_num  = DESC_NUM,
      .buf_size  = BUF_SIZE,
      .freq_hz   = (uint32_t)(hertz * OVERSAMPLE),
      .offset    = 0,
      .clk_src   = DAC_DIGI_CLK_SRC_APLL,
      .chan_mode = DAC_CHANNEL_MODE_SIMUL,
    };
    // "DMA full" is normal here (non-blocking write) -> silence the driver's error log
    esp_log_level_set("dac_continuous", ESP_LOG_NONE);
    if (dac_continuous_new_channels(&cfg, &dac) != ESP_OK) { dac = nullptr; return; }
    dac_continuous_enable(dac);
  }

  void dacStop() {
    if (dac) {
      dac_continuous_disable(dac);
      dac_continuous_del_channels(dac);
      dac = nullptr;
    }
    fill = 0;
  }

  // 16-bit sample -> 8-bit DAC value with 2nd order noise shaping
  // y = x + (1 - z^-1)^2 * e
  inline uint8_t quantize(int32_t x) {
    int32_t u = x - 2 * e1 + e2;
    int32_t q = (u + 32768 + 128) >> 8;            // 0..255 (rounded)
    if (q < 0)   { q = 0;   clipped++; }
    if (q > 255) { q = 255; clipped++; }
    int32_t e = (q << 8) - 32768 - u;              // quantisation error
    if (e > 512) e = 512;                          // keep the loop stable when clipping
    if (e < -512) e = -512;
    e2 = e1; e1 = e;
    return (uint8_t)q;
  }

  // hand buffered bytes to the DMA without blocking; true if there is room again
  bool drain(int timeout_ms = 0) {
    if (!dac) { fill = 0; return true; }
    if (fill == 0) return true;
    size_t loaded = 0;
    dac_continuous_write(dac, buf, fill, &loaded, timeout_ms);
    bytesToDma += loaded;
    if (loaded > 0) {
      uint32_t now = millis();
      if (lastLoad && now - lastLoad > maxGap) maxGap = now - lastLoad;
      lastLoad = now;
      memmove(buf, buf + loaded, fill - loaded);
      fill -= loaded;
    }
    return fill <= BUF_SIZE - OVERSAMPLE;
  }

public:
  // statistics for diagnosis
  uint32_t bytesToDma = 0;   // bytes handed to DMA (= OVERSAMPLE x sample rate)
  uint32_t clipped = 0;      // samples that had to be clipped
  uint32_t lastLoad = 0;     // millis() of last successful DMA load
  uint32_t maxGap = 0;       // longest time without DMA load (ms) -> >128 ms = underrun

  AudioOutputDACMono() { hertz = 44100; channels = 2; }
  ~AudioOutputDACMono() { dacStop(); }

  bool SetGain(float f) override {
    if (f < 0) f = 0;
    if (f > 4) f = 4;
    gainQ8 = (int)(f * 256);
    return true;
  }

  bool SetRate(int hz) override {
    if (hz != hertz) {
      hertz = hz;
      if (dac) { dacStop(); dacStart(); }
    }
    return true;
  }

  bool SetChannels(int ch) override { channels = ch; return true; }

  bool begin() override {
    if (!dac) dacStart();
    return dac != nullptr;
  }

  bool ConsumeSample(int16_t sample[2]) override {
    if (!dac) dacStart();
    if (fill > BUF_SIZE - OVERSAMPLE && !drain()) return false;   // DMA full
    int32_t x = (channels == 2) ? ((int32_t)sample[0] + sample[1]) / 2 : sample[0];
    x = (x * gainQ8) >> 8;
    // 2x oversampling: interpolated mid point, then the sample itself
    buf[fill++] = quantize((prev + x) / 2);
    buf[fill++] = quantize(x);
    prev = x;
    if (fill > BUF_SIZE - OVERSAMPLE) drain();
    return true;
  }

  uint16_t ConsumeSamples(int16_t *samples, uint16_t count) override {
    // count = number of stereo frames (interleaved L,R)
    for (uint16_t i = 0; i < count; i++) {
      if (!ConsumeSample(samples + i * 2)) return i;
    }
    return count;
  }

  void flush() override {
    // pad with silence and push out the rest
    if (dac && fill) {
      while (fill < BUF_SIZE) buf[fill++] = 128;
      for (int i = 0; i < 20 && fill; i++) drain(20);
    }
    fill = 0;
  }

  bool stop() override {
    flush();
    return true;
  }
};
