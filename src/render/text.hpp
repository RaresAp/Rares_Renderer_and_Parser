#include "core/framebuffer.hpp"
#include "font8x8_basic.h"

#include <string>

void DrawChar(Framebuffer& fb, int x, int y, char ch, Color color, int scale = 1);
void DrawText(Framebuffer& fb, int x, int y, std::string& s, Color color, int scale = 1);