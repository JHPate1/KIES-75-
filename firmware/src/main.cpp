#include <Arduino.h>
#include <Wire.h>
#include <Keyboard.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_NeoPixel.h>

#include "config.h"
#include "keymap.h"

Adafruit_SSD1306 oled(128, 64, &Wire1, -1);
Adafruit_NeoPixel strip(NUM_LEDS, RGB_PIN, NEO_GRB + NEO_KHZ800);

bool keyDown[NUM_ROWS][NUM_COLS] = {};
bool rawPrev[NUM_ROWS][NUM_COLS] = {};
uint32_t rawChangeAt[NUM_ROWS][NUM_COLS] = {};
uint16_t activeCode[NUM_ROWS][NUM_COLS] = {};
bool fnHeld = false;
bool capsOn = false;

constexpr uint8_t WPM_BUCKETS = 10;
uint16_t keyHits[WPM_BUCKETS] = {};
uint8_t wpmBucketIdx = 0;
uint32_t lastWpmTick = 0;

enum RgbMode : uint8_t { RGB_REACTIVE = 0, RGB_WAVE, RGB_WARM_WHITE, RGB_OFF, RGB_MODE_COUNT };
uint8_t rgbMode = RGB_REACTIVE;
uint8_t rgbBrightness = 55;
uint8_t reactiveHeat[NUM_LEDS] = {};
uint16_t rainbowHue = 0;

bool oledOk = false;
bool oledEnabled = true;
uint32_t lastOledMs = 0;
uint32_t lastRgbMs = 0;

void pcaWriteReg(uint8_t reg, uint16_t val) {
    Wire1.beginTransmission(PCA9555_ADDR);
    Wire1.write(reg);
    Wire1.write(val & 0xFF);
    Wire1.write((val >> 8) & 0xFF);
    Wire1.endTransmission();
}

void pcaInit() {
    pcaWriteReg(0x02, 0x0000);
    pcaWriteReg(0x06, 0xFFFF);
}

void pcaDriveCol(uint8_t col) {
    uint16_t dirMask = ~(1u << col);
    pcaWriteReg(0x06, dirMask);
}

void handleSpecialKey(uint16_t code, bool pressed) {
    if (!pressed) return;
    switch (code) {
        case KC_RGB_MODE:
            rgbMode = (rgbMode + 1) % RGB_MODE_COUNT;
            break;
        case KC_RGB_BR_U:
            rgbBrightness = min<uint8_t>(RGB_MAX_BRIGHT, rgbBrightness + 15);
            strip.setBrightness(rgbBrightness);
            break;
        case KC_RGB_BR_D:
            rgbBrightness = (rgbBrightness > 15) ? (rgbBrightness - 15) : 5;
            strip.setBrightness(rgbBrightness);
            break;
        case KC_OLED_TOG:
            oledEnabled = !oledEnabled;
            if (oledOk) {
                oled.ssd1306_command(oledEnabled ? SSD1306_DISPLAYON : SSD1306_DISPLAYOFF);
            }
            break;
        case KC_MUTE:   Keyboard.consumerPress(KEY_MUTE);           Keyboard.consumerRelease(); break;
        case KC_VOL_DN: Keyboard.consumerPress(KEY_VOLUME_DOWN);    Keyboard.consumerRelease(); break;
        case KC_VOL_UP: Keyboard.consumerPress(KEY_VOLUME_UP);      Keyboard.consumerRelease(); break;
        case KC_PLAY:   Keyboard.consumerPress(KEY_PLAY_PAUSE);     Keyboard.consumerRelease(); break;
        case KC_PREV:   Keyboard.consumerPress(KEY_MEDIA_PREVIOUS); Keyboard.consumerRelease(); break;
        case KC_NEXT:   Keyboard.consumerPress(KEY_MEDIA_NEXT);     Keyboard.consumerRelease(); break;
        default: break;
    }
}

void onKeyEvent(uint8_t r, uint8_t c, bool pressed) {
    if (pressed) {
        keyHits[wpmBucketIdx]++;
        int8_t led = LED_INDEX[r][c];
        if (led >= 0) {
            reactiveHeat[led] = 255;
        }
    }

    uint16_t baseCode = KEYMAP_BASE[r][c];
    if (baseCode == KC_FN) {
        fnHeld = pressed;
        return;
    }

    if (pressed) {
        uint16_t code = fnHeld ? KEYMAP_FN[r][c] : baseCode;
        if (code == KC_NONE) code = baseCode;
        activeCode[r][c] = code;

        if (code == KEY_CAPS_LOCK) capsOn = !capsOn;

        if (code >= 0xF000) {
            handleSpecialKey(code, true);
        } else if (code != KC_NONE) {
            Keyboard.press((uint8_t)code);
        }
    } else {
        uint16_t code = activeCode[r][c];
        activeCode[r][c] = KC_NONE;
        if (code > 0 && code < 0xF000) {
            Keyboard.release((uint8_t)code);
        }
    }
}

void scanMatrix() {
    uint32_t now = millis();
    for (uint8_t c = 0; c < NUM_COLS; c++) {
        pcaDriveCol(c);
        delayMicroseconds(15);

        for (uint8_t r = 0; r < NUM_ROWS; r++) {
            bool raw = (digitalRead(ROW_PINS[r]) == LOW);
            if (raw != rawPrev[r][c]) {
                rawPrev[r][c] = raw;
                rawChangeAt[r][c] = now;
            } else if ((now - rawChangeAt[r][c]) >= DEBOUNCE_MS && raw != keyDown[r][c]) {
                keyDown[r][c] = raw;
                if (KEYMAP_BASE[r][c] != KC_NONE) {
                    onKeyEvent(r, c, raw);
                }
            }
        }
    }
    pcaWriteReg(0x06, 0xFFFF);
}

void updateRgb(uint32_t now) {
    if (now - lastRgbMs < RGB_FRAME_MS) return;
    lastRgbMs = now;

    if (rgbMode == RGB_OFF) {
        strip.clear();
        strip.show();
        return;
    }

    if (rgbMode == RGB_WARM_WHITE) {
        strip.fill(strip.Color(255, 195, 130));
        strip.show();
        return;
    }

    if (rgbMode == RGB_WAVE) {
        rainbowHue += 280;
        for (uint8_t i = 0; i < NUM_LEDS; i++) {
            uint16_t h = rainbowHue + (uint16_t)i * 750;
            strip.setPixelColor(i, strip.gamma32(strip.ColorHSV(h, 230, 255)));
        }
        strip.show();
        return;
    }

    for (uint8_t i = 0; i < NUM_LEDS; i++) {
        uint8_t h = reactiveHeat[i];
        reactiveHeat[i] = (h > 6) ? (h - 7) : 0;
        uint8_t r = h / 2;
        uint8_t g = 28 + (h * 220) / 255;
        uint8_t b = 45 + (h * 210) / 255;
        strip.setPixelColor(i, strip.Color(r, g, b));
    }
    strip.show();
}

uint16_t calcWpm() {
    uint32_t sum = 0;
    for (uint8_t i = 0; i < WPM_BUCKETS; i++) sum += keyHits[i];
    return (uint16_t)((sum * 6) / 5);
}

void updateOled(uint32_t now) {
    if (!oledOk || !oledEnabled || (now - lastOledMs < OLED_REFRESH_MS)) return;
    lastOledMs = now;

    if (now - lastWpmTick >= 1000) {
        lastWpmTick = now;
        wpmBucketIdx = (wpmBucketIdx + 1) % WPM_BUCKETS;
        keyHits[wpmBucketIdx] = 0;
    }

    static const char* MODE_NAMES[] = {"REACTIVE", "WAVE", "WARM", "OFF"};

    oled.clearDisplay();
    oled.setTextColor(SSD1306_WHITE);

    oled.setTextSize(2);
    oled.setCursor(0, 0);
    oled.print(F("kies"));

    if (capsOn) {
        oled.fillRoundRect(92, 1, 36, 14, 2, SSD1306_WHITE);
        oled.setTextColor(SSD1306_BLACK);
        oled.setTextSize(1);
        oled.setCursor(98, 4);
        oled.print(F("CAPS"));
        oled.setTextColor(SSD1306_WHITE);
    } else {
        oled.drawRoundRect(92, 1, 36, 14, 2, SSD1306_WHITE);
        oled.setTextSize(1);
        oled.setCursor(98, 4);
        oled.print(F("caps"));
    }

    oled.drawFastHLine(0, 20, 128, SSD1306_WHITE);

    oled.setTextSize(1);
    oled.setCursor(0, 27);
    oled.print(F("LAYER: "));
    oled.println(fnHeld ? F("FN") : F("BASE"));

    oled.setCursor(0, 39);
    oled.print(F("WPM:   "));
    oled.println(calcWpm());

    oled.setCursor(0, 51);
    oled.print(F("RGB:   "));
    oled.print(MODE_NAMES[rgbMode]);

    oled.display();
}

void setup() {
    for (uint8_t r = 0; r < NUM_ROWS; r++) {
        pinMode(ROW_PINS[r], INPUT_PULLUP);
    }

    Wire1.setSDA(I2C_SDA_PIN);
    Wire1.setSCL(I2C_SCL_PIN);
    Wire1.begin();
    Wire1.setClock(400000);

    pcaInit();

    oledOk = oled.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR);
    if (oledOk) {
        oled.clearDisplay();
        oled.display();
    }

    strip.begin();
    strip.setBrightness(rgbBrightness);
    strip.clear();
    strip.show();

    Keyboard.begin();
    lastWpmTick = millis();
}

void loop() {
    uint32_t now = millis();
    scanMatrix();
    updateRgb(now);
    updateOled(now);
}
