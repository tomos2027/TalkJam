#pragma once
// Cheapest audio output for ESP32-S3 (XIAO ESP32S3):
//   ESP32-S3 has no DAC, so use the I2S PDM TX "one-line DAC" mode and an
//   external RC low-pass filter.  The hardware converts 16-bit PCM to a 1-bit
//   PDM stream with DMA, so the CPU needs no audio interrupt.
//
// Wiring (example):
//   GPIO1 (XIAO D0) -- R 1k --+-- R 1k --+-- C 1uF -- analog amp in (PAM8302, LM386, ...)
//                             C 4.7nF    C 4.7nF
//                             |          |
//                            GND        GND
//   amp OUT -> 8 ohm 0.5-1W speaker (amp VIN = 5V, GND common)
//
// An RC only (no amp) can drive a piezo sounder directly, but voice quality is
// much worse; a small analog amplifier module (~150 yen) is recommended.

#include <Arduino.h>
#include "driver/i2s_pdm.h"
#include "driver/gpio.h"
#include "esp_err.h"

#ifndef KOYORI_PDM_PIN
  #define KOYORI_PDM_PIN 1  // XIAO D0 (GPIO1)
#endif
#ifndef KOYORI_PDM_CLK_PIN
  #define KOYORI_PDM_CLK_PIN GPIO_NUM_NC  // not needed in one-line DAC mode
#endif
#ifndef KOYORI_SAMPLE_RATE
  #define KOYORI_SAMPLE_RATE 24000
#endif

namespace koyori_out {

static i2s_chan_handle_t txHandle = nullptr;
static bool lastOk = false;

inline bool begin() {
    if (txHandle) return true;

    i2s_chan_config_t chanCfg = I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_0, I2S_ROLE_MASTER);
    chanCfg.auto_clear = true;  // output silence instead of repeating the last block
    if (i2s_new_channel(&chanCfg, &txHandle, nullptr) != ESP_OK) {
        txHandle = nullptr;
        return false;
    }

    i2s_pdm_tx_config_t pdmCfg = {};
    pdmCfg.clk_cfg = I2S_PDM_TX_CLK_DAC_DEFAULT_CONFIG(KOYORI_SAMPLE_RATE);
    pdmCfg.slot_cfg = I2S_PDM_TX_SLOT_DAC_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_16BIT,
                                                         I2S_SLOT_MODE_MONO);
    pdmCfg.gpio_cfg.clk = (gpio_num_t)KOYORI_PDM_CLK_PIN;
    pdmCfg.gpio_cfg.dout = (gpio_num_t)KOYORI_PDM_PIN;
    pdmCfg.gpio_cfg.invert_flags.clk_inv = false;

    if (i2s_channel_init_pdm_tx_mode(txHandle, &pdmCfg) != ESP_OK) {
        i2s_del_channel(txHandle);
        txHandle = nullptr;
        return false;
    }
    if (i2s_channel_enable(txHandle) != ESP_OK) {
        i2s_del_channel(txHandle);
        txHandle = nullptr;
        return false;
    }
    return true;
}

inline bool write(const int16_t* samples, int count) {
    if (!txHandle || !samples || count <= 0) return false;
    const size_t bytes = (size_t)count * sizeof(int16_t);
    size_t written = 0;
    esp_err_t err = i2s_channel_write(txHandle, samples, bytes, &written,
                                      pdMS_TO_TICKS(1000));
    lastOk = (err == ESP_OK && written == bytes);
    return lastOk;
}

// Matches koyori::Sink. Blocking write provides real-time pacing.
inline bool playBlock(const int16_t* samples, int count) {
    return write(samples, count);
}

inline bool ok() { return lastOk; }

inline void end() {
    if (!txHandle) return;
    i2s_channel_disable(txHandle);
    i2s_del_channel(txHandle);
    txHandle = nullptr;
}

}  // namespace koyori_out
