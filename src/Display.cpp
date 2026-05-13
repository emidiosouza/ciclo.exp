#include "Display.h"

void Display::begin() {
    _u8g2.begin();
    _u8g2.setFont(u8g2_font_6x10_tf); // tf → te
    _u8g2.enableUTF8Print();           // habilita UTF-8 globalmente
}

void Display::clear() {
    _u8g2.clearBuffer();
}

void Display::draw_text(int x, int y, const char* text, const uint8_t* font, bool inverted) {
    if (font) _u8g2.setFont(font);
    if (inverted) _u8g2.setDrawColor(0);
    _u8g2.drawUTF8(x, y, text); // drawStr → drawUTF8
    if (inverted) _u8g2.setDrawColor(1);
}

void Display::fill_rect(int x, int y, int w, int h) {
    _u8g2.drawBox(x, y, w, h);
}

void Display::draw_rect(int x, int y, int w, int h) {
    _u8g2.drawFrame(x, y, w, h);
}

int Display::string_width(const char* text, const uint8_t* font) {
    if (font) _u8g2.setFont(font);
    return _u8g2.getUTF8Width(text);
}

void Display::draw_circle(int x, int y, int r, bool filled) {
    if (filled) _u8g2.drawDisc(x, y, r);
    else        _u8g2.drawCircle(x, y, r);
}

void Display::draw_bitmap(int x, int y, int w, int h, const uint8_t* bitmap) {
    _u8g2.drawBitmap(x, y, w / 8, h, bitmap);
}

void Display::render() {
    _u8g2.sendBuffer();
}
