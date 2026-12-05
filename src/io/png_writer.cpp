#include "io/png_writer.hpp"
#include <vector>
#include <iostream>
#include <cstdint>

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <stb_image_write.h>


bool writePNG(Framebuffer& fb, std::string path) {

	if(path == "") std::cout << "Path does not exist";

	size_t n = fb.width() * fb.height();
	uint32_t* p = fb.pixels();
	std::vector<uint8_t> rgba(n * 4);

	for (auto i = 0; i < n; i++) {
		uint32_t px = p[i];
		rgba[i * 4 + 0] = (uint8_t)(px >> 16);
		rgba[i * 4 + 1] = (uint8_t)(px >> 8);
		rgba[i * 4 + 2] = (uint8_t)(px);
		rgba[i * 4 + 3] = (uint8_t)(px >> 24);
	}
	return stbi_write_png(path.c_str(), fb.width(), fb.height(), 4, rgba.data(), fb.width() * 4) != 0;
}
