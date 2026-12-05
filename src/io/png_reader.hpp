#pragma once 
#include <string>
#include "core/framebuffer.hpp"

bool readPNG(std::vector<Color>& c, std::string path, int& width, int& height, int& channels);
