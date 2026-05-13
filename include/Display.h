#pragma once
#include <Arduino.h>
#include <U8g2lib.h>

class Display {
    public:
        void begin();
        void clear();
        void draw_text(int x, int y, const char* text, const uint8_t* font = nullptr, bool inverted = false);
        void fill_rect(int x, int y, int w, int h);
        void draw_rect(int x, int y, int w, int h);
        int  string_width(const char* text, const uint8_t* font = nullptr);
        void draw_circle(int x, int y, int r, bool filled = false);
        void draw_bitmap(int x, int y, int w, int h, const uint8_t* bitmap);
        void render();
    private:
        U8G2_SSD1306_128X64_NONAME_F_SW_I2C _u8g2{U8G2_R0, 12, 13, U8X8_PIN_NONE};
};
