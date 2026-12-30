/**
 * @file furi_hal_display_sh1106.inc
 * SH1106 monochrome I2C backend for ZeroX32.
 *
 * Furi/u8g2 framebuffer: 128x64, page-major, 1 bit per pixel (1024 bytes).
 */

#include "furi_hal_display.h"
#include "boards/board.h"

#include <string.h>
#include <esp_log.h>
#include <esp_err.h>
#include <driver/i2c.h>
#include <freertos/FreeRTOS.h>

static const char* TAG = "FuriHalSH1106";
static bool display_ready = false;
static uint16_t fg_color = 0xFFFF;
static uint16_t bg_color = 0x0000;

static esp_err_t sh1106_command(uint8_t command) {
    uint8_t packet[2] = {0x00, command};
    return i2c_master_write_to_device(
        BOARD_DISPLAY_I2C_PORT, BOARD_DISPLAY_I2C_ADDR,
        packet, sizeof(packet), pdMS_TO_TICKS(100));
}

static esp_err_t sh1106_commands(const uint8_t* commands, size_t count) {
    for(size_t i = 0; i < count; i++) {
        esp_err_t err = sh1106_command(commands[i]);
        if(err != ESP_OK) return err;
    }
    return ESP_OK;
}

void furi_hal_display_init(void) {
    i2c_config_t config = {
        .mode = I2C_MODE_MASTER,
        .sda_io_num = BOARD_PIN_DISPLAY_SDA,
        .scl_io_num = BOARD_PIN_DISPLAY_SCL,
        .sda_pullup_en = GPIO_PULLUP_ENABLE,
        .scl_pullup_en = GPIO_PULLUP_ENABLE,
        .master.clk_speed = BOARD_DISPLAY_I2C_FREQ_HZ,
        .clk_flags = 0,
    };
    ESP_ERROR_CHECK(i2c_param_config(BOARD_DISPLAY_I2C_PORT, &config));
    esp_err_t err = i2c_driver_install(BOARD_DISPLAY_I2C_PORT, I2C_MODE_MASTER, 0, 0, 0);
    if(err != ESP_OK && err != ESP_ERR_INVALID_STATE) ESP_ERROR_CHECK(err);

    /* SH1106 internal DC-DC, 128x64 multiplex, normal scan direction. */
    static const uint8_t init_sequence[] = {
        0xAE,       /* display off */
        0xD5, 0x80, /* clock */
        0xA8, 0x3F, /* multiplex: 1/64 */
        0xD3, 0x00, /* display offset */
        0x40,       /* start line 0 */
        0xAD, 0x8B, /* DC-DC on */
        0xA1,       /* segment remap */
        0xC8,       /* COM scan direction */
        0xDA, 0x12, /* COM pins */
        0x81, 0x7F, /* contrast */
        0xD9, 0x22, /* precharge */
        0xDB, 0x35, /* VCOM */
        0xA4,       /* resume RAM display */
        0xA6,       /* normal (not inverse) */
        0xAF        /* display on */
    };
    ESP_ERROR_CHECK(sh1106_commands(init_sequence, sizeof(init_sequence)));
    display_ready = true;
    ESP_LOGI(TAG, "SH1106 initialized: %dx%d I2C addr=0x%02X SDA=%d SCL=%d",
             BOARD_DISPLAY_WIDTH, BOARD_DISPLAY_HEIGHT, BOARD_DISPLAY_I2C_ADDR,
             BOARD_PIN_DISPLAY_SDA, BOARD_PIN_DISPLAY_SCL);
}

void furi_hal_display_commit(const uint8_t* data, uint32_t size) {
    if(!display_ready || !data || size < 1024) return;

    /* SH1106 has 132 columns. The visible 128-column window starts at column 2. */
    uint8_t packet[129];
    packet[0] = 0x40; /* data stream */
    for(uint8_t page = 0; page < 8; page++) {
        const uint8_t address[] = {
            (uint8_t)(0xB0 | page),
            0x02, /* lower column address */
            0x10  /* upper column address */
        };
        if(sh1106_commands(address, sizeof(address)) != ESP_OK) {
            ESP_LOGW(TAG, "SH1106 page %u address failed", page);
            return;
        }
        memcpy(&packet[1], &data[(size_t)page * 128], 128);
        esp_err_t err = i2c_master_write_to_device(
            BOARD_DISPLAY_I2C_PORT, BOARD_DISPLAY_I2C_ADDR,
            packet, sizeof(packet), pdMS_TO_TICKS(100));
        if(err != ESP_OK) {
            ESP_LOGW(TAG, "SH1106 page %u write failed: %s", page, esp_err_to_name(err));
            return;
        }
    }
}

void furi_hal_display_set_backlight(uint8_t brightness) {
    (void)brightness; /* SH1106 OLED has no separate backlight. */
}

void furi_hal_display_sleep(void) {
    if(display_ready) (void)sh1106_command(0xAE);
}

uint16_t furi_hal_display_get_h_res(void) { return BOARD_DISPLAY_WIDTH; }
uint16_t furi_hal_display_get_v_res(void) { return BOARD_DISPLAY_HEIGHT; }

/* A monochrome OLED has no RGB565 panel handle or direct-color blitter. */
esp_lcd_panel_handle_t furi_hal_display_get_panel_handle(void) { return NULL; }

void furi_hal_display_blit_rgb565(
    uint16_t x, uint16_t y, uint16_t width, uint16_t height, const uint16_t* data) {
    (void)x; (void)y; (void)width; (void)height; (void)data;
}

void furi_hal_display_set_fg_color(uint16_t color) { fg_color = color; }
uint16_t furi_hal_display_get_fg_color(void) { return fg_color; }
void furi_hal_display_set_bg_color(uint16_t color) { bg_color = color; }
uint16_t furi_hal_display_get_bg_color(void) { return bg_color; }

void furi_hal_display_set_bg_gradient(
    const uint32_t* stops_rgb888, uint8_t count, uint8_t mode, bool horizontal) {
    (void)stops_rgb888; (void)count; (void)mode; (void)horizontal;
    /* Gradient is not supported by a 1-bit monochrome panel. */
}
