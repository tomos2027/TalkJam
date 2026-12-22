// Copyright 2014-2026 the IchigoJam authors. All rights reserved. MIT license.
#ifndef __CONFIG_H__
#define __CONFIG_H__

#define NO_MEMCPY
#include <string.h>
#include "ichigojam-stddef.h"
#include <stdint.h>

#define PSG_TICK_FREQ 60
#define PSG_TICK_PER_SEC 60
#define PSG_TRUE_TONE

#ifndef IJ_4K_MODE
#define IJ_4K_MODE 0
#endif

#if IJ_4K_MODE
#define IJB_VER_STR 1.4 4K
#else
#define IJB_VER_STR 1.4
#endif
#if defined(IJ_BOARD_GENERIC_ESP32)
#define IJB_TITLE "IJM5Stack " STRING2(IJB_VER_STR) " (ESP32)\n"
#elif defined(IJ_BOARD_GENERIC_ESP32C3)
#define IJB_TITLE "IJM5Stack " STRING2(IJB_VER_STR) " (ESP32-C3)\n"
#elif defined(IJ_BOARD_GENERIC_ESP32S3)
#define IJB_TITLE "IJM5Stack " STRING2(IJB_VER_STR) " (ESP32-S3)\n"
#elif defined(CONFIG_IDF_TARGET_ESP32C3)
#define IJB_TITLE "IJM5Stack " STRING2(IJB_VER_STR) " (M5Stamp C3U)\n"
#elif defined(IJ_BOARD_CARDPUTER_ADV)
#define IJB_TITLE "IJM5Stack " STRING2(IJB_VER_STR) " (Cardputer-Adv)\n"
#elif defined(IJ_BOARD_CARDPUTER) || defined(ARDUINO_m5stack_cardputer)
#define IJB_TITLE "IJM5Stack " STRING2(IJB_VER_STR) " (M5Cardputer)\n"
#elif defined(IJ_BOARD_STICK_S3)
#define IJB_TITLE "IJM5Stack " STRING2(IJB_VER_STR) " (M5StickS3)\n"
#elif defined(ARDUINO_m5stack_stamp_s3)
#define IJB_TITLE "IJM5Stack " STRING2(IJB_VER_STR) " (M5Stamp S3)\n"
#elif defined(ARDUINO_m5stack_stamp_pico)
#define IJB_TITLE "IJM5Stack " STRING2(IJB_VER_STR) " (M5Stamp Pico)\n"
#elif defined(ARDUINO_m5stack_atoms3)
#define IJB_TITLE "IJM5Stack " STRING2(IJB_VER_STR) " (M5AtomS3)\n"
#elif defined(IJ_BOARD_STICKC_PLUS2) || defined(ARDUINO_m5stack_stickc_plus2)
#define IJB_TITLE "IJM5Stack " STRING2(IJB_VER_STR) " (M5StickC+2)\n"
#elif defined(ARDUINO_m5stack_stickc_plus)
#define IJB_TITLE "IJM5Stack " STRING2(IJB_VER_STR) " (M5StickC+)\n"
#elif defined(IJ_BOARD_STICKC) || defined(ARDUINO_m5stack_stickc)
#define IJB_TITLE "IJM5Stack " STRING2(IJB_VER_STR) " (M5StickC)\n"
#elif defined(IJ_BOARD_CORES3) || defined(ARDUINO_m5stack_cores3)
#define IJB_TITLE "IJM5Stack " STRING2(IJB_VER_STR) " (M5 CoreS3)\n"
#elif defined(IJ_BOARD_CORE2) || defined(ARDUINO_m5stack_core2)
#define IJB_TITLE "IJM5Stack " STRING2(IJB_VER_STR) " (M5 Core2)\n"
#elif defined(ARDUINO_m5stack_core)
#define IJB_TITLE "IJM5Stack " STRING2(IJB_VER_STR) " (M5 Core)\n"
#elif defined(IJ_BOARD_ATOM_ECHO)
#define IJB_TITLE "IJM5Stack " STRING2(IJB_VER_STR) " (M5Atom Echo)\n"
#else
#define IJB_TITLE "IJM5Stack " STRING2(IJB_VER_STR) " (M5Atom)\n"
#endif

#define VER_PLATFORM PLATFORM_CONSOLE
#define USE_EXTENSION

#endif // __CONFIG_H__
