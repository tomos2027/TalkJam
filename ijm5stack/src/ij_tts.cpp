// ij_tts.cpp - IchigoJam BASIC "TALK" bridge for M5AtomS3 + Atomic Echo Base
// Speech synthesis: Koyori-TTS Nano (https://github.com/yossy79/Koyori-TTS-Nano)
// Voice model: Tsukuyomi-chan (non-official project, (c) Rei Yumesaki)
//
// Audio: M5Unified M5.Speaker -> Atomic Echo Base ES8311 (I2S)
// Input: half-width kana (JIS X 0201 0xA1-0xDF) and ASCII romaji.
// Unknown romaji words are passed to Koyori as ASCII for English fallback.

#include <Arduino.h>
#include <M5Unified.h>
#include <esp_heap_caps.h>
#include <string>
#include <vector>
#include <string.h>

#include "talk.h"
#include "talk_text.h"
#include "koyori.h"
#include "KoyoriVoice.h"
#include "voice_notice.h"

extern "C" {
void ij_push_key(unsigned char ch);
void ij_led_set(int st);
void ij_sound_tone(int period_us);
int ij_sound_get_vol(void);
int ij_serial_read_byte(void);
void ij_tts_init(void);
void ij_tts_print_terms(void);
int ij_tts_busy(void);
int ij_tts_speak(const char* text, int example);
}

namespace {

constexpr int kSampleRate = 24000;
constexpr int kBufSamples = 4096;
constexpr int kTextLimit = talkjam::kMaxTextBytes;

static koyori::Voice g_voice;
static bool g_inited = false;
static bool g_speaking = false;
static volatile bool g_abort = false;

// 3 x kBufSamples (~24 KB) triple buffer; allocated at runtime so builds with
// a small static DRAM budget (e.g. M5Stack Core2) still link.  PSRAM is used
// when available, plain heap otherwise.
static int16_t (*s_buf)[kBufSamples] = nullptr;
static int s_slot = 0;
static int s_used = 0;

static bool alloc_buffers(void) {
  if (s_buf) return true;
  s_buf = (int16_t (*)[kBufSamples])heap_caps_calloc(
      3, (size_t)kBufSamples * sizeof(int16_t), MALLOC_CAP_8BIT | MALLOC_CAP_SPIRAM);
  if (!s_buf) {
    s_buf = (int16_t (*)[kBufSamples])calloc(3, (size_t)kBufSamples * sizeof(int16_t));
  }
  return s_buf != nullptr;
}

enum LastKind { LAST_NONE, LAST_TEXT, LAST_EXAMPLE };
static LastKind g_last_kind = LAST_NONE;
static char g_last_raw[kTextLimit + 1];
static int g_last_len = 0;
static int g_last_example = 0;

static void poll_serial() {
  int c;
  while ((c = ij_serial_read_byte()) >= 0) {
    if (c == 0x1B) {
      ij_push_key((unsigned char)0x1B);
      g_abort = true;
      return;
    }
    ij_push_key((unsigned char)c);
  }
}

static bool flush_buffer() {
  if (!s_used) return true;
  uint32_t t = millis();
  while (M5.Speaker.isPlaying(0) >= 2) {
    if (g_abort) return false;
    if (millis() - t > 3000) return false;
    poll_serial();
    delay(1);
  }
  if (g_abort) return false;
  if (!M5.Speaker.playRaw(s_buf[s_slot], (size_t)s_used, kSampleRate, false, 1, 0)) {
    return false;
  }
  s_slot = (s_slot + 1) % 3;
  s_used = 0;
  return true;
}

static bool feed(const int16_t* samples, int count) {
  for (int i = 0; i < count; i++) {
    if ((i & 63) == 0) {
      poll_serial();
      if (g_abort) return false;
    }
    s_buf[s_slot][s_used++] = samples[i];
    if (s_used == kBufSamples) {
      if (!flush_buffer()) return false;
    }
  }
  return true;
}

static bool tts_sink(const int16_t* samples, int count) {
  if (g_abort) return false;
  poll_serial();
  if (g_abort) return false;
  return feed(samples, count);
}

static bool add_silence(int samples) {
  static int16_t zeros[256] = {0};
  while (samples > 0 && !g_abort) {
    int n = samples > 256 ? 256 : samples;
    if (!feed(zeros, n)) return false;
    samples -= n;
  }
  return !g_abort;
}

static bool finish_audio() {
  if (g_abort) return false;
  if (!flush_buffer()) return false;
  uint32_t t = millis();
  while (M5.Speaker.isPlaying(0)) {
    if (g_abort) return false;
    if (millis() - t > 3000) return false;
    poll_serial();
    delay(1);
  }
  return !g_abort;
}

static void stop_audio() {
  M5.Speaker.stop(0);
  s_slot = 0;
  s_used = 0;
}

static bool stop_existing_sound() {
  ij_sound_tone(0);
  M5.Speaker.stop(0);
  uint32_t t = millis();
  while (M5.Speaker.isPlaying(0) && millis() - t < 100) {
    poll_serial();
    if (g_abort) return false;
    delay(1);
  }
  M5.Speaker.setVolume((uint8_t)((ij_sound_get_vol() * 255) / 100));
  M5.Speaker.setChannelVolume(0, 255);
  s_slot = 0;
  s_used = 0;
  return !M5.Speaker.isPlaying(0);
}

static void remember_text(const std::string& raw) {
  int n = (int)raw.size();
  if (n > kTextLimit) n = kTextLimit;
  memcpy(g_last_raw, raw.data(), (size_t)n);
  g_last_raw[n] = '\0';
  g_last_len = n;
  g_last_kind = LAST_TEXT;
}

static bool speak_text(const std::string& raw, bool remember) {
  std::string kat;
  std::string err;
  if (!talkjam::convert(raw, kat, err)) {
    Serial.printf("[TALK] ERR: %s\r\n", err.c_str());
    return false;
  }

  std::vector<std::string> chunks;
  talkjam::split_chunks(kat, chunks);
  if (chunks.empty()) {
    Serial.println("[TALK] ERR: empty text");
    return false;
  }

  if (!stop_existing_sound()) {
    if (!g_abort) Serial.println("[TALK] ERR: speaker busy");
    return false;
  }

  bool ok = false;
  for (size_t ci = 0; ci < chunks.size() && !g_abort; ci++) {
    if (!g_voice.prepare(chunks[ci])) {
      Serial.printf("[TALK] ERR: %s (%s)\r\n", g_voice.error().c_str(),
                    g_voice.kana().c_str());
      break;
    }
    if (g_voice.phoneCount() <= 0) continue;
    if (!g_voice.play(tts_sink)) {
      if (!g_abort) Serial.println("[TALK] ERR: render");
      break;
    }
    ok = true;
    if (ci + 1 < chunks.size() && !g_abort) {
      if (!add_silence(kSampleRate / 10)) {
        ok = false;
        break;
      }
    }
  }

  if (ok && !g_abort) ok = finish_audio();
  if (g_abort) ok = false;
  if (!ok) {
    stop_audio();
    return false;
  }
  if (remember) remember_text(raw);
  return true;
}

static bool speak_example(int example, bool remember) {
  if (example < 1 || example > koyori::exampleCount) return false;
  if (!stop_existing_sound()) {
    if (!g_abort) Serial.println("[TALK] ERR: speaker busy");
    return false;
  }
  bool ok = koyori::render(koyori::example(example - 1), tts_sink);
  if (ok && !g_abort) ok = finish_audio();
  if (g_abort) ok = false;
  if (!ok) {
    stop_audio();
    return false;
  }
  if (remember) {
    g_last_kind = LAST_EXAMPLE;
    g_last_example = example;
  }
  return true;
}

static bool speak_last() {
  if (g_last_kind == LAST_TEXT) {
    std::string raw(g_last_raw, (size_t)g_last_len);
    return speak_text(raw, false);
  }
  if (g_last_kind == LAST_EXAMPLE) {
    return speak_example(g_last_example, false);
  }
  Serial.println("[TALK] ERR: no previous speech");
  return false;
}

} // namespace

extern "C" void ij_tts_init(void) {
  if (g_inited) return;
  // Allocate the Koyori synthesis planes eagerly: on PSRAM-less boards
  // (M5Atom Echo) the internal heap is too fragmented at first render time.
  koyori::prealloc();
  if (!alloc_buffers()) {
    Serial.println("[TTS] ERR: buffer allocation failed");
    return;
  }
  if (!M5.Speaker.isEnabled()) {
    if (!M5.Speaker.begin()) {
      Serial.println("[TTS] M5.Speaker init failed (Atomic Echo Base?)");
      return;
    }
  }
  (void)ij_sound_get_vol();
  g_inited = true;
  Serial.println("[TTS] Koyori-TTS Nano (yossy) / Voice: Tsukuyomi-chan");
  Serial.println("[TTS] TALK \"ROMAJI/KANA\" | TALK:repeat | TALK 1-7 | TALK 0:terms");
}

extern "C" void ij_tts_print_terms(void) {
  Serial.println();
  Serial.println(voiceNotice);
  Serial.println("音声合成: Koyori-TTS Nano（開発: yossy）／話者: つくよみちゃん");
}

extern "C" int ij_tts_busy(void) {
  return g_speaking ? 1 : 0;
}

extern "C" int ij_tts_speak(const char* text, int example) {
  if (text == NULL && example == 0) {
    ij_tts_print_terms();
    return 1;
  }
  if (!g_inited) ij_tts_init();
  if (!g_inited) {
    Serial.println("[TALK] ERR: speaker unavailable");
    return 0;
  }
  if (g_speaking) return 0;

  g_speaking = true;
  g_abort = false;
  int ok = 0;
  ij_led_set(7);

  if (text != NULL) {
    size_t len = 0;
    while (len <= (size_t)kTextLimit && text[len] && text[len] != '"') len++;
    if (len > (size_t)kTextLimit) {
      Serial.println("[TALK] ERR: text exceeds 1024 bytes");
    } else if (len == 0) {
      Serial.println("[TALK] ERR: empty text");
    } else {
      std::string raw(text, len);
      ok = speak_text(raw, true) ? 1 : 0;
    }
  } else if (example == -1) {
    ok = speak_last() ? 1 : 0;
  } else if (example >= 1 && example <= koyori::exampleCount) {
    ok = speak_example(example, true) ? 1 : 0;
  } else {
    Serial.printf("[TALK] example 1-%d\r\n", koyori::exampleCount);
  }

  if (g_abort) stop_audio();
  ij_led_set(0);
  g_speaking = false;
  return ok;
}
