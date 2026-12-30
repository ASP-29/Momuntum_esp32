/**
 * @file board.h
 * Board selection header — includes the active board definition.
 *
 * Select board via CMake: -DFLIPPER_BOARD=<board_name>
 * The build system defines BOARD_INCLUDE to the correct header path.
 */

#pragma once

#if defined(BOARD_INCLUDE)
#include BOARD_INCLUDE
#elif defined(BOARD_WAVESHARE_C6_1_9)
#include "board_waveshare_c6_1.9.h"
#else
/* Default board */
#include "board_waveshare_c6_1.9.h"
#endif

/* Sanity check: every board must define these */
#ifndef BOARD_NAME
#error "Board header must define BOARD_NAME"
#endif
#ifndef BOARD_ID
#define BOARD_ID "unknown"
#endif

/*
 * Display-specific sanity checks.
 * SPI LCD boards must define their MOSI pin; monochrome I2C OLED boards
 * intentionally do not have an LCD SPI bus.
 */
#if !defined(BOARD_DISPLAY_SH1106)
#ifndef BOARD_PIN_LCD_MOSI
#error "SPI LCD board header must define BOARD_PIN_LCD_MOSI"
#endif
#endif
