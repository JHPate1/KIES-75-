#pragma once
#include <Arduino.h>

constexpr uint8_t NUM_ROWS = 6;
constexpr uint8_t NUM_COLS = 15;
constexpr uint8_t NUM_LEDS = 83;

constexpr uint8_t ROW_PINS[NUM_ROWS] = { 26, 27, 28, 29, 1, 0 };

constexpr uint8_t I2C_SDA_PIN  = 6;
constexpr uint8_t I2C_SCL_PIN  = 7;
constexpr uint8_t PCA9555_ADDR = 0x20;
constexpr uint8_t OLED_ADDR    = 0x3C;

constexpr uint8_t RGB_PIN = 3;

constexpr uint32_t DEBOUNCE_MS     = 5;
constexpr uint32_t OLED_REFRESH_MS = 100;
constexpr uint32_t RGB_FRAME_MS    = 22;
constexpr uint8_t  RGB_MAX_BRIGHT  = 90;
