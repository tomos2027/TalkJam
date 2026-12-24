#include <Arduino.h>
#if defined(CONFIG_BT_ENABLED) && defined(CONFIG_IDF_TARGET_ESP32)
#include <esp_bt.h>
#endif
#include "src/board_config.h"
#include "src/ij_micjack.h"
#if defined(IJ_HAS_TTS)
#include "src/talk.h"
#endif

#if IJ_IS_CARDPUTER
#include <M5Cardputer.h>
#elif IJ_HAS_LCD || defined(IJ_USE_M5_SPEAKER)
#include <M5Unified.h>
#endif

#if IJ_EXT_ILI9341
#ifndef IJ_ILI_SCK
#error "External ILI9341 is not supported on this board (insufficient free GPIO pins)."
#endif
#include <M5GFX.h>
#include <Preferences.h>
#include <lgfx/v1/panel/Panel_LCD.hpp>

class Panel_ILI9341_IJ : public lgfx::Panel_LCD {
public:
  Panel_ILI9341_IJ(void) {
    _cfg.memory_width  = _cfg.panel_width  = 240;
    _cfg.memory_height = _cfg.panel_height = 320;
  }
protected:
  const uint8_t* getInitCommands(uint8_t listno) const override {
    static constexpr uint8_t list0[] = {
      0xEF, 3, 0x03, 0x80, 0x02,
      0xCF, 3, 0x00, 0xC1, 0x30,
      0xED, 4, 0x64, 0x03, 0x12, 0x81,
      0xE8, 3, 0x85, 0x00, 0x78,
      0xCB, 5, 0x39, 0x2C, 0x00, 0x34, 0x02,
      0xF7, 1, 0x20,
      0xEA, 2, 0x00, 0x00,
      0xC0, 1, 0x23,
      0xC1, 1, 0x10,
      0xC5, 2, 0x3E, 0x28,
      0xC7, 1, 0x86,
      0x3A, 1, 0x55,
      0xB1, 2, 0x00, 0x18,
      0xB6, 3, 0x08, 0x82, 0x27,
      0xF2, 1, 0x00,
      0x26, 1, 0x01,
      0xE0, 15, 0x0F,0x31,0x2B,0x0C,0x0E,0x08,0x4E,0xF1,0x37,0x07,0x10,0x03,0x0E,0x09,0x00,
      0xE1, 15, 0x00,0x0E,0x14,0x03,0x11,0x07,0x31,0xC1,0x48,0x08,0x0F,0x0C,0x31,0x36,0x0F,
      0x11, 0 + 0x80, 120,
      0x29, 0,
      0xFF, 0xFF
    };
    return (listno == 0) ? list0 : nullptr;
  }
  uint8_t getMadCtl(uint8_t r) const override {
    static constexpr uint8_t madctl_table[] = {
      MAD_MX | MAD_MH,
      MAD_MV | MAD_MX | MAD_MY | MAD_MH | MAD_ML,
      MAD_MY | MAD_ML,
      MAD_MV,
      0,
      MAD_MV | MAD_MX | MAD_MH,
      MAD_MX | MAD_MH | MAD_MY | MAD_ML,
      MAD_MV | MAD_MY | MAD_ML,
    };
    return madctl_table[r & 7];
  }
};

class Panel_ST7796_IJ : public lgfx::Panel_LCD {
public:
  Panel_ST7796_IJ(void) {
    _cfg.memory_width  = _cfg.panel_width  = 320;
    _cfg.memory_height = _cfg.panel_height = 480;
  }
protected:
  const uint8_t* getInitCommands(uint8_t listno) const override {
    static constexpr uint8_t list0[] = {
      0xF0, 1, 0xC3,
      0xF0, 1, 0x96,
      0x36, 1, 0x48,
      0x3A, 1, 0x55,
      0xB4, 1, 0x01,
      0xB6, 3, 0x80, 0x02, 0x3B,
      0xE8, 8, 0x40, 0x8A, 0x00, 0x00, 0x29, 0x19, 0xA5, 0x33,
      0xC1, 1, 0x06,
      0xC2, 1, 0xA7,
      0xC5, 1, 0x18,
      0xE0, 14, 0xF0,0x09,0x0B,0x06,0x04,0x15,0x2F,0x54,0x42,0x3C,0x17,0x14,0x18,0x1B,
      0xE1, 14, 0xE0,0x09,0x0B,0x06,0x04,0x03,0x2B,0x43,0x42,0x3B,0x16,0x14,0x17,0x1B,
      0xF0, 1, 0x3C,
      0xF0, 1, 0x69,
      0x11, 0 + 0x80, 120,
      0x29, 0,
      0xFF, 0xFF
    };
    return (listno == 0) ? list0 : nullptr;
  }
};

class Panel_ILI9488_IJ : public lgfx::Panel_LCD {
public:
  Panel_ILI9488_IJ(void) {
    _cfg.memory_width  = _cfg.panel_width  = 320;
    _cfg.memory_height = _cfg.panel_height = 480;
  }
  void setColorDepth_impl(lgfx::color_depth_t depth) override {
    (void)depth;
    _write_depth = lgfx::color_depth_t::rgb666_3Byte;
    _read_depth  = lgfx::color_depth_t::rgb666_3Byte;
  }
protected:
  const uint8_t* getInitCommands(uint8_t listno) const override {
    static constexpr uint8_t list0[] = {
      0xE0, 15, 0x00,0x03,0x09,0x08,0x16,0x0A,0x3F,0x78,0x4C,0x09,0x0A,0x08,0x16,0x1A,0x0F,
      0xE1, 15, 0x00,0x16,0x19,0x03,0x0F,0x05,0x32,0x45,0x46,0x04,0x0E,0x0D,0x35,0x37,0x0F,
      0xC0, 2, 0x17, 0x15,
      0xC1, 1, 0x41,
      0xC5, 3, 0x00, 0x12, 0x80,
      0x36, 1, 0x48,
      0x3A, 1, 0x66,
      0xB0, 1, 0x00,
      0xB1, 1, 0xA0,
      0xB4, 1, 0x02,
      0xB6, 3, 0x02, 0x02, 0x3B,
      0xB7, 1, 0xC6,
      0xF7, 4, 0xA9, 0x51, 0x2C, 0x82,
      0x11, 0 + 0x80, 120,
      0x29, 0,
      0xFF, 0xFF
    };
    return (listno == 0) ? list0 : nullptr;
  }
};

class LGFX_ExtILI9341 : public lgfx::LGFX_Device {
  lgfx::Panel_LCD* _panel_ptr = nullptr;
  lgfx::Bus_SPI    _bus_instance;
public:
  LGFX_ExtILI9341(void) {}
  void setupPanel(uint8_t lcd_type) {
    int pin_sck = -1, pin_mosi = -1, pin_dc = -1, pin_cs = -1, pin_rst = -1;
    ij_get_ext_lcd_pins(&pin_sck, &pin_mosi, &pin_dc, &pin_cs, &pin_rst);
    if (lcd_type == 1) _panel_ptr = new Panel_ST7796_IJ();
    else if (lcd_type == 2) _panel_ptr = new Panel_ILI9488_IJ();
    else _panel_ptr = new Panel_ILI9341_IJ();
    {
      auto cfg = _bus_instance.config();
#if defined(CONFIG_IDF_TARGET_ESP32)
      cfg.spi_host = SPI3_HOST;
#else
      cfg.spi_host = SPI2_HOST;
#endif
      cfg.spi_mode = 0;
      cfg.freq_write = 27000000;
      cfg.freq_read  = 16000000;
      cfg.spi_3wire  = false;
      cfg.use_lock   = true;
      cfg.dma_channel = SPI_DMA_CH_AUTO;
      cfg.pin_sclk = pin_sck;
      cfg.pin_mosi = pin_mosi;
      cfg.pin_miso = -1;
      cfg.pin_dc   = pin_dc;
      _bus_instance.config(cfg);
      _panel_ptr->setBus(&_bus_instance);
    }
    {
      auto cfg = _panel_ptr->config();
      cfg.pin_cs   = pin_cs;
      cfg.pin_rst  = pin_rst;
      cfg.pin_busy = -1;
      if (lcd_type == 1 || lcd_type == 2) {
        cfg.panel_width  = 320;
        cfg.panel_height = 480;
        cfg.memory_width  = 320;
        cfg.memory_height = 480;
      } else {
        cfg.panel_width  = 240;
        cfg.panel_height = 320;
        cfg.memory_width  = 240;
        cfg.memory_height = 320;
      }
      cfg.offset_x = 0;
      cfg.offset_y = 0;
      cfg.offset_rotation = 0;
      cfg.readable = false;
      cfg.invert   = false;
      cfg.rgb_order = false;
      cfg.dlen_16bit = false;
      cfg.bus_shared = false;
      _panel_ptr->config(cfg);
    }
    setPanel(_panel_ptr);
  }
};
static LGFX_ExtILI9341 g_ext_lcd;
#define IJ_DISPLAY g_ext_lcd
#elif IJ_HAS_LCD
#define IJ_DISPLAY M5.Display
#endif

#if IJ_USE_DISPLAY
static M5Canvas g_canvas(&IJ_DISPLAY);
static uint8_t g_prev_vram[32 * 24];
static uint8_t g_prev_pcg[32 * 8];
static int g_prev_cx = -1;
static int g_prev_cy = -1;
static int g_prev_sw = -1;
static int g_prev_sh = -1;
static int g_prev_inv = -1;
static int g_prev_disp_mode = -1;
static int g_prev_disp_rot = -1;
static int g_view_x = 0;
static int g_view_y = 0;
static bool g_prev_blink = false;
static uint32_t g_prev_led = 0xFFFFFFFF;
static int g_qr_mode = 0; // 0=normal, 1=Wi-Fi QR, 2=WebKbd URL QR
static bool g_qr_dirty = false;
#endif

static bool g_btn_prev = false;
static uint32_t g_btn_down_ms = 0;
static bool g_btn_long_handled = false;

extern "C" {
  void ichigojam_main(void);
  void ij_led_set(int st);
  void ij_push_key(unsigned char ch);
  int ij_btn_get(void);
  int ij_btn_physical_get(void);
  void ij_set_boot_btn(int pressed);
  void ij_cardkb_loop(void);
  const uint8_t* ij_get_vram(void);
  int ij_get_cursor_x(void);
  int ij_get_cursor_y(void);
  int ij_get_cursor_flg(void);
  int ij_get_screen_w(void);
  int ij_get_screen_h(void);
  int ij_get_screen_invert(void);
  int ij_get_disp_mode(void);
  int ij_get_disp_rot(void);
  const uint8_t* ij_get_font_rom(void);
  const uint8_t* ij_get_pcg_ram(void);
  int ij_get_pcg_start(void);
  uint32_t ij_get_virtual_led_rgb(void);
  int ij_sound_get_vol(void);
}

static void ij_task(void* arg) {
  (void)arg;
  while (!Serial && millis() < 5000) {
    delay(10);
  }
  delay(200);
  Serial.printf("\n[IJM5Stack %s Boot]\r\n", IJ_BOARD_NAME);
#if IJ_HAS_LCD || defined(IJ_USE_M5_SPEAKER)
  Serial.printf("[M5] board=%d pmic=%d spk=%d vol=%d\r\n",
                (int)M5.getBoard(), (int)M5.Power.getType(),
                (int)M5.Speaker.isEnabled(), (int)M5.Speaker.getVolume());
#endif
  ichigojam_main();
  vTaskDelete(NULL);
}

void setup() {
#if defined(CONFIG_BT_ENABLED) && defined(CONFIG_IDF_TARGET_ESP32)
  esp_bt_controller_mem_release(ESP_BT_MODE_CLASSIC_BT);
#endif
#if IJ_IS_CARDPUTER
  auto cfg = M5.config();
#ifdef IJ_BOARD_CARDPUTER_ADV
  cfg.fallback_board = m5::board_t::board_M5CardputerADV;
#else
  cfg.fallback_board = m5::board_t::board_M5Cardputer;
#endif
  M5Cardputer.begin(cfg, true);
  ij_sound_get_vol();
#elif IJ_HAS_LCD || defined(IJ_USE_M5_SPEAKER)
  auto cfg = M5.config();
#ifdef ARDUINO_m5stack_atoms3
  cfg.fallback_board = m5::board_t::board_M5AtomS3;
#endif
#ifdef IJ_TALK_ECHO_BASE
  cfg.external_speaker.atomic_echo = true;
  cfg.internal_mic = false;
#endif
#if defined(IJ_BOARD_STICKC) || defined(ARDUINO_m5stack_stickc)
  cfg.fallback_board = m5::board_t::board_M5StickC;
#endif
#if defined(IJ_BOARD_STICKC_PLUS2) || defined(ARDUINO_m5stack_stickc_plus2)
  cfg.fallback_board = m5::board_t::board_M5StickCPlus2;
#endif
#ifdef IJ_BOARD_STICK_S3
  cfg.fallback_board = m5::board_t::board_M5StickS3;
#endif
#if defined(IJ_BOARD_CORE2) || defined(ARDUINO_m5stack_core2)
  cfg.fallback_board = m5::board_t::board_M5StackCore2;
#endif
#if defined(IJ_BOARD_CORES3) || defined(ARDUINO_m5stack_cores3)
  cfg.fallback_board = m5::board_t::board_M5StackCoreS3;
#endif
#ifdef IJ_BOARD_ATOM_ECHO
  cfg.fallback_board = m5::board_t::board_M5AtomEcho;
#endif
#if defined(IJ_BOARD_ATOM_ECHO) && defined(IJ_HAS_TTS)
  cfg.internal_mic = false; // mic shares the speaker I2S port on Atom Echo
#endif
#ifdef ARDUINO_m5stack_core
  cfg.internal_spk = false; // Use direct LEDC PWM on GPIO 25 for crisp IchigoJam tone/MML
#endif
  M5.begin(cfg);
#ifdef IJ_TALK_ECHO_BASE
  if (!M5.Speaker.isEnabled()) {
    M5.Speaker.begin();
  }
#endif
#ifdef IJ_BOARD_ATOM_ECHO
  // Speaker/mic power routing per the official M5Stack ATOM-ECHO Factory_Test:
  // G21 LOW (mic path off) and G25 HIGH (speaker path on). Without this the
  // NS4168 amp stays muted even though I2S is running.
  pinMode(GPIO_NUM_21, OUTPUT);
  digitalWrite(GPIO_NUM_21, LOW);
  pinMode(GPIO_NUM_25, OUTPUT);
  digitalWrite(GPIO_NUM_25, HIGH);
  // M5Unified auto-detects Atom Lite (128) for Atom Echo and skips fallback_board,
  // leaving M5.Speaker unconfigured. Apply Atom Echo's internal I2S speaker config directly.
  if (!M5.Speaker.isEnabled()) {
    auto spk_cfg = M5.Speaker.config();
    spk_cfg.pin_bck = GPIO_NUM_19;
    spk_cfg.pin_ws = GPIO_NUM_33;
    spk_cfg.pin_data_out = GPIO_NUM_22;
    spk_cfg.magnification = 12;
    M5.Speaker.config(spk_cfg);
    M5.Speaker.begin();
  }
#endif
#endif
#if IJ_EXT_ILI9341
  {
    Preferences p;
    uint8_t lcd_type = 0;
    uint8_t lcd_pin_mode = 0;
    if (p.begin("micjack", true)) {
      lcd_type = p.getUChar("ext_lcd", 0);
      lcd_pin_mode = p.getUChar("ext_lcd_pin", 0);
      p.end();
    }
    ij_set_ext_lcd_pin_mode(lcd_pin_mode);
    g_ext_lcd.setupPanel(lcd_type);
  }
  g_ext_lcd.init();
#endif
#if IJ_USE_DISPLAY
#if IJ_EXT_ILI9341
  IJ_DISPLAY.setRotation(1);
#else
  IJ_DISPLAY.setRotation(IJ_LCD_ROTATION);
  IJ_DISPLAY.setBrightness(200);
#endif
  IJ_DISPLAY.fillScreen(TFT_BLACK);
  g_canvas.setColorDepth(1);
  g_canvas.createSprite(256, 192);
  g_canvas.setPaletteColor(0, TFT_BLACK);
  g_canvas.setPaletteColor(1, TFT_WHITE);
  g_canvas.setFont(&fonts::Font0);
  g_canvas.setTextSize(1);
#endif
  if (IJ_BTN_PIN >= 0) {
    pinMode(IJ_BTN_PIN, IJ_BTN_PULLUP ? INPUT_PULLUP : INPUT);
  }
#if IJ_IS_CARDPUTER
  M5Cardputer.update();
#elif IJ_HAS_LCD || defined(IJ_USE_M5_SPEAKER)
  delay(30);
  M5.update();
#endif
  {
    bool boot_btn = (ij_btn_get() != 0);
    ij_set_boot_btn(boot_btn ? 1 : 0);
    if (boot_btn) {
      // Suppress 1.5s QR long-press until button is released after boot
      g_btn_prev = true;
      g_btn_long_handled = true;
    }
  }
  ij_led_set(0);
  ij_micjack_init();
  Serial.begin(115200);
  delay(500);
#if defined(IJ_HAS_TTS)
  ij_tts_init();
  ij_tts_print_terms();
#if defined(IJ_BOARD_ATOM_ECHO)
  // PSRAM-less board: the Koyori planes + PCM buffers already take ~73 KB of
  // internal heap at init time, so a 48 KB task stack would no longer fit.
  const uint32_t ij_task_stack = 32768;
#else
  const uint32_t ij_task_stack = 49152;
#endif
#else
  const uint32_t ij_task_stack = 16384;
#endif
  xTaskCreate(ij_task, "ij_task", ij_task_stack, NULL, 1, NULL);
}

#if IJ_USE_DISPLAY
static void draw_qr_screen(int mode) {
  bool is_ap = true;
  char ssid[48] = {0};
  char url[64] = {0};
  ij_micjack_get_qr_info(&is_ap, ssid, sizeof(ssid), url, sizeof(url));

  char qr_data[96] = {0};
  const char* title = "";
  const char* line1 = "";
  const char* line2 = "";
  if (mode == 1) {
    snprintf(qr_data, sizeof(qr_data), "WIFI:T:nopass;S:%s;;", ssid);
    title = "1/2 Wi-Fi AP";
    line1 = ssid;
    line2 = "BTN: Next URL";
  } else {
    snprintf(qr_data, sizeof(qr_data), "%s", url);
    title = is_ap ? "2/2 WebKbd" : "WebKbd URL";
    line1 = url;
    line2 = "micjack.local";
  }

  int w = IJ_DISPLAY.width();
  int h = IJ_DISPLAY.height();
  IJ_DISPLAY.fillScreen(TFT_BLACK);
  IJ_DISPLAY.setTextDatum(top_center);
  IJ_DISPLAY.setFont(&fonts::Font0);
  IJ_DISPLAY.setTextSize((w >= 200 && h >= 200) ? 2 : 1);
  IJ_DISPLAY.setTextColor(TFT_CYAN, TFT_BLACK);
  int header_h = (w >= 200 && h >= 200) ? 22 : 12;
  int footer_h = (w >= 200 && h >= 200) ? 38 : 22;
  IJ_DISPLAY.drawString(title, w / 2, 2);

  int avail_w = w - 12;
  int avail_h = h - header_h - footer_h - 8;
  int qr_size = (avail_w < avail_h) ? avail_w : avail_h;
  if (h < 100) {
    // Compact landscape (e.g. M5StickC 160x80): fit QR cleanly without clipping
    header_h = 10;
    qr_size = h - header_h - 6;
    if (qr_size > 60) qr_size = 60;
    int qx = 4;
    int qy = header_h + (h - header_h - qr_size) / 2;
    IJ_DISPLAY.fillRect(qx - 2, qy - 2, qr_size + 4, qr_size + 4, TFT_WHITE);
    uint8_t ver = (strlen(qr_data) > 48) ? 4 : 3;
    IJ_DISPLAY.qrcode(qr_data, qx, qy, qr_size, ver);
    IJ_DISPLAY.setTextDatum(top_left);
    IJ_DISPLAY.setTextSize(1);
    int tx = qx + qr_size + 6;
    IJ_DISPLAY.setTextColor(TFT_WHITE, TFT_BLACK);
    IJ_DISPLAY.drawString(line1, tx, qy + 4);
    IJ_DISPLAY.setTextColor(TFT_YELLOW, TFT_BLACK);
    IJ_DISPLAY.drawString(line2, tx, qy + 18);
    return;
  }
  if (qr_size < 58) qr_size = 58;
  int qx = (w - qr_size) / 2;
  int qy = header_h + (avail_h - qr_size) / 2;
  if (qy < header_h + 2) qy = header_h + 2;

  IJ_DISPLAY.fillRect(qx - 4, qy - 4, qr_size + 8, qr_size + 8, TFT_WHITE);
  uint8_t ver = (strlen(qr_data) > 48) ? 4 : 3;
  IJ_DISPLAY.qrcode(qr_data, qx, qy, qr_size, ver);

  IJ_DISPLAY.setTextSize(1);
  IJ_DISPLAY.setTextColor(TFT_WHITE, TFT_BLACK);
  int fy = qy + qr_size + 6;
  if (fy + 8 <= h) IJ_DISPLAY.drawString(line1, w / 2, fy);
  IJ_DISPLAY.setTextColor(TFT_YELLOW, TFT_BLACK);
  if (fy + 18 <= h) IJ_DISPLAY.drawString(line2, w / 2, fy + 10);
  IJ_DISPLAY.setTextDatum(top_left);
}
#endif

void loop() {
  ij_micjack_loop();
  ij_cardkb_loop();
#if IJ_IS_CARDPUTER
  M5Cardputer.update();
  if (M5Cardputer.Keyboard.isChange() && M5Cardputer.Keyboard.isPressed()) {
    Keyboard_Class::KeysState status = M5Cardputer.Keyboard.keysState();
    for (auto c : status.word) {
      if (status.fn) {
        if (c == ';') { ij_push_key(30); continue; }       // Up
        if (c == '.') { ij_push_key(31); continue; }       // Down
        if (c == ',') { ij_push_key(28); continue; }       // Left
        if (c == '/') { ij_push_key(29); continue; }       // Right
        if (c == '`') { ij_push_key(27); continue; }       // ESC
      }
      if (status.ctrl && (c == 'c' || c == 'C')) {
        ij_push_key(27); // ESC / STOP
        continue;
      }
      ij_push_key((unsigned char)c);
    }
    if (status.del) ij_push_key(0x08);
    if (status.enter) ij_push_key('\n');
    if (status.tab) ij_push_key('\t');
  }
#elif IJ_HAS_LCD || defined(IJ_USE_M5_SPEAKER)
  M5.update();
#endif
  {
    bool btn_now = (ij_btn_physical_get() != 0);
    uint32_t now_ms = millis();
    if (btn_now && !g_btn_prev) {
      g_btn_down_ms = now_ms;
      g_btn_long_handled = false;
    } else if (btn_now && !g_btn_long_handled && (now_ms - g_btn_down_ms >= 1500)) {
      g_btn_long_handled = true;
      ij_micjack_start_web_ap();
#if IJ_USE_DISPLAY
      bool is_ap = true;
      ij_micjack_get_qr_info(&is_ap, NULL, 0, NULL, 0);
      g_qr_mode = is_ap ? 1 : 2;
      g_qr_dirty = true;
#endif
    } else if (!btn_now && g_btn_prev) {
#if IJ_USE_DISPLAY
      if (!g_btn_long_handled && g_qr_mode > 0 && (now_ms - g_btn_down_ms >= 40)) {
        if (g_qr_mode == 1) {
          g_qr_mode = 2;
          g_qr_dirty = true;
        } else {
          g_qr_mode = 0;
          g_prev_sw = -1;
        }
      }
#endif
    }
    g_btn_prev = btn_now;
  }
#if IJ_USE_DISPLAY
  if (g_qr_mode > 0) {
    if (g_qr_dirty) {
      draw_qr_screen(g_qr_mode);
      g_qr_dirty = false;
    }
    delay(33);
    return;
  }
  const uint8_t* v = ij_get_vram();
  if (v) {
    int sw = ij_get_screen_w();
    int sh = ij_get_screen_h();
    if (sw <= 0 || sw > 32) sw = 32;
    if (sh <= 0 || sh > 24) sh = 24;
    int inv = ij_get_screen_invert();
    int disp_mode = ij_get_disp_mode();
    int disp_rot = ij_get_disp_rot();
    int cx = ij_get_cursor_x();
    int cy = ij_get_cursor_y();
    bool blink = ij_get_cursor_flg() && ((millis() / 400) % 2 == 0);
    uint32_t led_rgb = ij_get_virtual_led_rgb();
    const uint8_t* font_rom = ij_get_font_rom();
    const uint8_t* pcg_ram = ij_get_pcg_ram();
    int pcg_start = ij_get_pcg_start();
    int pcg_bytes = (256 - pcg_start) * 8;
    if (pcg_bytes > (int)sizeof(g_prev_pcg)) pcg_bytes = (int)sizeof(g_prev_pcg);
    bool pcg_changed = (disp_mode > 0) && pcg_ram && (memcmp(g_prev_pcg, pcg_ram, (size_t)pcg_bytes) != 0);
    if (memcmp(g_prev_vram, v, (size_t)(sw * sh)) != 0 || pcg_changed ||
        cx != g_prev_cx || cy != g_prev_cy || blink != g_prev_blink ||
        sw != g_prev_sw || sh != g_prev_sh || inv != g_prev_inv ||
        disp_mode != g_prev_disp_mode || disp_rot != g_prev_disp_rot ||
        led_rgb != g_prev_led) {
      memcpy(g_prev_vram, v, (size_t)(sw * sh));
      if (pcg_ram && pcg_bytes > 0) memcpy(g_prev_pcg, pcg_ram, (size_t)pcg_bytes);
      g_prev_cx = cx;
      g_prev_cy = cy;
      g_prev_blink = blink;
      g_prev_led = led_rgb;
      if (disp_rot != g_prev_disp_rot && (disp_rot >= 0 || g_prev_disp_rot >= 0)) {
#if IJ_EXT_ILI9341
        int target_rot = (disp_rot >= 0) ? disp_rot : 1;
#else
        int target_rot = (disp_rot >= 0) ? disp_rot : IJ_LCD_ROTATION;
#endif
        IJ_DISPLAY.setRotation(target_rot);
        IJ_DISPLAY.fillScreen(inv ? TFT_WHITE : TFT_BLACK);
        g_view_x = 0;
        g_view_y = 0;
      }
      g_prev_disp_rot = disp_rot;
      if (sw != g_prev_sw || sh != g_prev_sh) {
        g_prev_sw = sw;
        g_prev_sh = sh;
        g_view_x = 0;
        g_view_y = 0;
        if (g_canvas.width() != sw * 8 || g_canvas.height() != sh * 8 || !g_canvas.getBuffer()) {
          g_canvas.deleteSprite();
          g_canvas.setColorDepth(1);
          g_canvas.createSprite(sw * 8, sh * 8);
          g_canvas.setPaletteColor(0, TFT_BLACK);
          g_canvas.setPaletteColor(1, TFT_WHITE);
          g_canvas.setFont(&fonts::Font0);
          g_canvas.setTextSize(1);
        }
        IJ_DISPLAY.fillScreen(inv ? TFT_WHITE : TFT_BLACK);
      } else if (inv != g_prev_inv || disp_mode != g_prev_disp_mode) {
        IJ_DISPLAY.fillScreen(inv ? TFT_WHITE : TFT_BLACK);
      }
      g_prev_inv = inv;
      g_prev_disp_mode = disp_mode;

      uint16_t fg = inv ? 0 : 1;
      uint16_t bg = inv ? 1 : 0;
      g_canvas.fillSprite(bg);
      if (disp_mode == 0) {
        for (int y = 0; y < sh; y++) {
          for (int x = 0; x < sw; x++) {
            uint8_t ch = v[y * sw + x];
            bool is_cur = blink && (x == cx && y == cy);
            if (is_cur) {
              g_canvas.fillRect(x * 8, y * 8, 8, 8, fg);
              g_canvas.setTextColor(bg, fg);
            } else {
              g_canvas.setTextColor(fg, bg);
            }
            if (ch >= 0x20 && ch <= 0x7E) {
              g_canvas.drawChar((char)ch, x * 8 + 1, y * 8);
            } else if (ch != 0 && ch != ' ') {
              g_canvas.drawChar('.', x * 8 + 1, y * 8);
            }
          }
        }
      } else {
        g_canvas.startWrite();
        for (int y = 0; y < sh; y++) {
          for (int x = 0; x < sw; x++) {
            uint8_t ch = v[y * sw + x];
            bool is_cur = blink && (x == cx && y == cy);
            if (is_cur) {
              g_canvas.fillRect(x * 8, y * 8, 8, 8, fg);
            }
            const uint8_t* glyph = (ch >= pcg_start && pcg_ram)
              ? &pcg_ram[(ch - pcg_start) * 8]
              : &font_rom[(int)ch * 8];
            uint16_t c = is_cur ? bg : fg;
            int px0 = x * 8;
            int py0 = y * 8;
            for (int row = 0; row < 8; row++) {
              uint8_t bits = glyph[row];
              if (!bits) continue;
              for (int col = 0; col < 8; col++) {
                if (bits & (0x80 >> col)) {
                  g_canvas.writePixel(px0 + col, py0 + row, c);
                }
              }
            }
          }
        }
        g_canvas.endWrite();
      }

      int w = IJ_DISPLAY.width();
      int h = IJ_DISPLAY.height();
      int cw = sw * 8;
      int ch_px = sh * 8;
      if (disp_mode >= 2) {
        int min_zoom = (disp_mode == 3) ? 2 : 1;
        int zx = w / cw;
        int zy = h / ch_px;
        int zoom = (zx < zy) ? zx : zy;
        if (zoom < min_zoom) zoom = min_zoom;
        int zw = cw * zoom;
        int zh = ch_px * zoom;
        if (w >= zw && h >= zh) {
          if (zoom <= 1) {
            g_canvas.pushSprite((w - cw) / 2, (h - ch_px) / 2);
          } else {
            g_canvas.pushRotateZoom(w / 2.0f, h / 2.0f, 0.0f, (float)zoom, (float)zoom);
          }
        } else {
          int vw_src = w / zoom;
          if (vw_src > cw) vw_src = cw;
          int vh_src = h / zoom;
          if (vh_src > ch_px) vh_src = ch_px;
          int vw = vw_src * zoom;
          int vh = vh_src * zoom;
          int cur_px = cx * 8;
          int cur_py = cy * 8;
          if (cur_px < g_view_x) g_view_x = cur_px;
          if (cur_px + 8 > g_view_x + vw_src) g_view_x = cur_px + 8 - vw_src;
          if (cur_py < g_view_y) g_view_y = cur_py;
          if (cur_py + 8 > g_view_y + vh_src) g_view_y = cur_py + 8 - vh_src;
          if (g_view_x < 0) g_view_x = 0;
          if (g_view_y < 0) g_view_y = 0;
          if (g_view_x > cw - vw_src) g_view_x = cw - vw_src;
          if (g_view_y > ch_px - vh_src) g_view_y = ch_px - vh_src;
          int dx = (w - vw) / 2;
          int dy = (h - vh) / 2;
          IJ_DISPLAY.setClipRect(dx, dy, vw, vh);
          if (zoom <= 1) {
            g_canvas.pushSprite(dx - g_view_x, dy - g_view_y);
          } else {
            float cx_dst = dx - g_view_x * (float)zoom + cw * (float)zoom * 0.5f;
            float cy_dst = dy - g_view_y * (float)zoom + ch_px * (float)zoom * 0.5f;
            g_canvas.pushRotateZoom(cx_dst, cy_dst, 0.0f, (float)zoom, (float)zoom);
          }
          IJ_DISPLAY.clearClipRect();
        }
      } else {
        if (w >= 400 && h >= 280) {
          float sx = (float)w / (float)cw;
          float sy = (float)h / (float)ch_px;
          float scale = (sx < sy) ? sx : sy;
          g_canvas.pushRotateZoom(w / 2.0f, h / 2.0f, 0.0f, scale, scale);
        } else if (w >= cw && h >= ch_px && sw == 32) {
          g_canvas.pushSprite((w - cw) / 2, (h - ch_px) / 2);
        } else {
          float sx = (float)w / (float)cw;
          float sy = (float)h / (float)ch_px;
          float scale = (sx < sy) ? sx : sy;
          g_canvas.pushRotateZoom(w / 2.0f, h / 2.0f, 0.0f, scale, scale);
        }
      }

#if IJ_LED_TYPE == IJ_LED_TYPE_VIRTUAL
      if (w >= 320 && h >= 240) {
        if (led_rgb) {
          uint16_t c565 = IJ_DISPLAY.color565((led_rgb >> 16) & 0xFF, (led_rgb >> 8) & 0xFF, led_rgb & 0xFF);
          IJ_DISPLAY.fillCircle(w - 6, 6, 4, c565);
        } else {
          IJ_DISPLAY.fillCircle(w - 6, 6, 4, TFT_BLACK);
          IJ_DISPLAY.drawCircle(w - 6, 6, 4, TFT_DARKGREY);
        }
      }
#endif
    }
  }
  delay(33);
#else
  delay(10);
#endif
}
