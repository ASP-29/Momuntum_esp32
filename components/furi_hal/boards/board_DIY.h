/**
 * @file board_DIY.h
 * @brief ZeroX32 custom board profile.
 *
 * MCU:      ESP32-S3 N16R8 (16 MB Flash, 8 MB Octal PSRAM)
 * Display:  SH1106 128x64 monochrome via I2C
 * Input:    6 active-low GPIO buttons with internal pull-ups
 */

#pragma once

#include <stdint.h>

/* ---- Board metadata ---- */
#define BOARD_NAME          "ZeroX32"
#define BOARD_ID            "zerox32"
#define BOARD_TARGET        "esp32s3"

/* ---- Six-button input ---- */
#define BOARD_PIN_BTN_UP    38
#define BOARD_PIN_BTN_DOWN  4
#define BOARD_PIN_BTN_LEFT  6
#define BOARD_PIN_BTN_RIGHT 8
#define BOARD_PIN_BTN_OK    47
#define BOARD_PIN_BTN_BACK  48

#define BOARD_HAS_BUTTONS   1
#define BOARD_HAS_ENCODER   0
#define BOARD_PIN_BUTTON_BOOT UINT16_MAX
#define BOARD_PIN_BATTERY_ADC UINT16_MAX

/* ---- OLED: SH1106, I2C ---- */
#define BOARD_DISPLAY_SH1106       1
#define BOARD_DISPLAY_MONOCHROME   1
#define BOARD_DISPLAY_I2C_ADDR     0x3C
#define BOARD_PIN_DISPLAY_SDA      18
#define BOARD_PIN_DISPLAY_SCL      17
#define BOARD_DISPLAY_I2C_PORT     I2C_NUM_0
#define BOARD_DISPLAY_I2C_FREQ_HZ  400000
#define BOARD_DISPLAY_WIDTH        128
#define BOARD_DISPLAY_HEIGHT       64

/* Keep common resolution aliases for code that expects LCD dimensions. */
#define BOARD_LCD_H_RES            128
#define BOARD_LCD_V_RES            64

/* ---- Features confirmed for this first hardware profile ---- */
#define BOARD_HAS_TOUCH       0
#define BOARD_HAS_SD_CARD     1
#define BOARD_HAS_BLE         1
#define BOARD_HAS_RGB_LED     0
#define BOARD_HAS_VIBRO       0
#define BOARD_HAS_SPEAKER     0
/* No I2S speaker is wired on this board; sentinel pins keep shared audio code buildable. */
#define BOARD_PIN_SPEAKER_WCLK UINT16_MAX
#define BOARD_PIN_SPEAKER_BCLK UINT16_MAX
#define BOARD_PIN_SPEAKER_DOUT UINT16_MAX
#define BOARD_HAS_MIC         0
#define BOARD_HAS_BQ27220     0
#define BOARD_HAS_BQ25896     0
#define BOARD_HAS_IR          1
#define BOARD_HAS_IBUTTON     0
#define BOARD_HAS_RFID        0
#define BOARD_HAS_NFC         0
#define BOARD_HAS_SUBGHZ      1
#define BOARD_HAS_NRF24       1

/* Audio input is not wired on this ZeroX32 profile. */
#define BOARD_PIN_MIC_CLK      UINT16_MAX
#define BOARD_PIN_MIC_DATA     UINT16_MAX

/* ---- Infrared ---- */
#define BOARD_PIN_IR_TX         41
#define BOARD_PIN_IR_RX         42

/* ---- SPI buses ---- */
/* SPI2: shared CC1101 + NRF24 */
#define BOARD_CC1101_SPI_SHARED 1
#define BOARD_PIN_CC1101_SCK    14
#define BOARD_PIN_CC1101_MOSI   13
#define BOARD_PIN_CC1101_MISO   12
#define BOARD_PIN_CC1101_CSN    10
#define BOARD_PIN_CC1101_GDO0   11
#define BOARD_PIN_CC1101_GDO2   9
#define BOARD_PIN_NRF24_CSN     3
#define BOARD_PIN_NRF24_CE      46

/* SPI3: dedicated microSD bus */
#define BOARD_PIN_SD_SCK        15
#define BOARD_PIN_SD_MOSI       16
#define BOARD_PIN_SD_MISO       7
#define BOARD_PIN_SD_CS         5

/* Unused resources: ZeroX32 uses an I2C OLED and has no LCD SPI panel. */
#define BOARD_PIN_TOUCH_SCL     UINT16_MAX
#define BOARD_PIN_TOUCH_SDA     UINT16_MAX
#define BOARD_PIN_TOUCH_RST     UINT16_MAX
#define BOARD_PIN_TOUCH_INT     UINT16_MAX
#define BOARD_TOUCH_I2C_ADDR    0x00
#define BOARD_TOUCH_I2C_PORT    I2C_NUM_0
#define BOARD_TOUCH_I2C_FREQ_HZ 0
#define BOARD_TOUCH_I2C_TIMEOUT 0
#define BOARD_PIN_LCD_MOSI      UINT16_MAX
#define BOARD_PIN_LCD_SCLK      UINT16_MAX
#define BOARD_PIN_LCD_DC        UINT16_MAX
#define BOARD_PIN_LCD_CS        UINT16_MAX
#define BOARD_PIN_LCD_RST       UINT16_MAX
#define BOARD_PIN_LCD_BL        UINT16_MAX
#define BOARD_LCD_BL_ACTIVE_LOW 0
/* No ST7789/LCD SPI interface is present on ZeroX32. */
