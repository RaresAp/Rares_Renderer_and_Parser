#pragma once 
#include "io/png_reader.hpp"
#include "core/framebuffer.hpp"

#include <string>
#include <iostream>

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>


bool readPNG(std::vector<Color>& c, std::string path, int& width, int& height, int& channels) {
	stbi_set_flip_vertically_on_load(1);
	unsigned char* data = stbi_load(path.c_str(), &width, &height, &channels, 4);
	if (data == NULL) {
		std::cout << "Image didn't load" << std::endl;
		return 0;
	}
	c.resize(size_t(width) * height);
	for (size_t i = 0; i < c.size(); i++) {
		c[i].r = data[i * 4 + 0];
		c[i].g = data[i * 4 + 1];
		c[i].b = data[i * 4 + 2];
		c[i].a = data[i * 4 + 3];
	}
	stbi_image_free(data);
	std::cout << "Image loaded!";
	return 1;

}