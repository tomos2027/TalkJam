#ifndef __DISPLAY_H__
#define __DISPLAY_H__

void video_on(void) {
  int big = _g.screen_big;
  if (big < 0) big = 0;
  if (big > 2) big = 2; // 0:32x24, 1:16x12 (VIDEO 3), 2:8x6 (VIDEO 5)
  SCREEN_W = 32 >> big;
  SCREEN_H = 24 >> big;
}

INLINE void video_off(int clkdiv) {
  (void)clkdiv;
}

INLINE int video_active(void) {
  return 0;
}

INLINE void IJB_lcd(uint mode) {
  (void)mode;
}

INLINE void video_waitSync(uint n) {
  (void)n;
}

#endif
