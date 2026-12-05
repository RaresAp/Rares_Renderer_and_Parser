#include "render/text.hpp"

void DrawChar(Framebuffer& fb, int x, int y, char ch, Color color, int scale) {
    unsigned char c = static_cast<unsigned char>(ch);
    if (c >= 128) return;
    for (int row = 0; row < 8; row++) {
        unsigned char bits = font8x8_basic[c][row];
        for (int col = 0; col < 8; col++)
            if (bits & (1 << col))
                for (int dy = 0; dy < scale; dy++)
                    for (int dx = 0; dx < scale; dx++)
                        fb.set(x + col * scale + dx, y + row * scale + dy, color);
    }
}

void DrawText(Framebuffer& fb, int x, int y, std::string& s, Color color, int scale) {
    for (char ch : s) { DrawChar(fb, x, y, ch, color, scale); x += 8 * scale; }
}