// TALK command HAL bridge (IchigoJam core -> ij_tts.cpp)
// Koyori-TTS Nano (yossy) / Voice: Tsukuyomi-chan (non-official project)
#ifndef __TALK_H__
#define __TALK_H__

#ifdef __cplusplus
extern "C" {
#endif

// text != NULL: RAM string (ends at '"' or '\0')
// text == NULL and example == -1: repeat the last successful speech
// text == NULL and example == 0: print voice usage terms
// text == NULL and example 1..7: built-in examples
int ij_tts_speak(const char* text, int example);
void ij_tts_init(void);
void ij_tts_print_terms(void);
int ij_tts_busy(void);

#ifdef __cplusplus
}
#endif

static inline void talk_output(const char* s, int example) {
  ij_tts_speak(s, example);
}

#endif // __TALK_H__
