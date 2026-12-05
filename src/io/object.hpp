#pragma once
#include "math/geometry_structures.hpp"
#include "io/png_reader.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>

#ifdef SOFTRENDER_INPUT_DIR
const std::string inDir = SOFTRENDER_INPUT_DIR;
#else
const std::string inDir = "inputs";
#endif


class Model {
public:
	Model(std::string path) {
		std::ifstream in(inDir + path);
		std::string line;
		while (std::getline(in, line)) {
			std::istringstream ss(line);
			std::string type;
			ss >> type;
			if (type == "v") {
				vec3 v;
				for (int i = 0; i < 3; i++)
					ss >> v[i];
				vertices_.push_back(v);
			}
			else if (type == "vt") {
				double u, v;
				ss >> u >> v;
				uvs_.push_back({ u, v });
			}
			else if (type == "f") {
				char trash;
				int f, t, n;
				int cnt = 0;
				while (ss >> f >> trash >> t >> trash >> n) {
					faces_.push_back(--f); //OBJ starts indexing vertices from 0 
					facest_.push_back(--t);
					cnt++;
				}
			}
		}
	}

	int vertices() { return vertices_.size(); }
	int faces() { return faces_.size() / 3; }

	vec3 give_vertex(int i) { return vertices_[i]; }
	vec3 give_vertex(int i, int j) { return vertices_[faces_[j * 3 + i]]; }
	vec2 give_uv(int i, int j) { return uvs_[facest_[j * 3 + i]]; }

private:
	std::vector<vec3>vertices_ = {};
	std::vector<vec2>uvs_ = {};
	std::vector<int> faces_ = {};
	std::vector<int> facest_ = {};
};

class Texture {
public:
	Texture(std::string path) {
		readPNG(c_, inDir + path, width_, height_, channels_);
		std::cout << inDir + path;
	}
	int width() {
		return width_;
	}
	int height() {
		return height_;
	}
	Color give_color(int x, int y) {
		return c_[size_t(y) * width_ + x];
	}
	Color give_sample(float u, float v) {
		int x = int(u * (width_ - 1) + 0.5);
		int y = int(v * (height_ - 1) + 0.5);
		return give_color(x, y);
	}

private:
	int width_;
	int height_;
	int channels_;
	std::vector<Color>c_;
};