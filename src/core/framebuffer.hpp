#pragma once
#include <cstdint>
#include <vector>
#include <algorithm>

struct Color {
	///EN: Alpha represents the transparency, 255 is the max value for solid colors 
	///RO: Alfa reprezinta transparenta, 255 e valoarea maxima, care ne da o culoare solida
	uint8_t r, g, b, a = 255;
};




class Framebuffer {
public:
	Framebuffer(int w, int h) {
		width_ = w; height_ = h; color_.resize(w * h); depth_.resize(w * h);
	}

	int width() {
		return width_;
	}
	int height() {
		return height_;
	}
	int color_at(int x, int y) {
		return color_[y * width_ + x];
	}
	float depth_at(int x, int y) {
		return depth_[y * width_ + x];
	}
	uint32_t* pixels() {
		return color_.data();
	}

	void set(int x, int y, Color c) {
		if (x >= 0 && x < width_ && y >= 0 && y < height_)
			color_[y * width_ + x] = pack(c);
	}

	void set_depth(int x, int y, float z) {
		if (x >= 0 && x < width_ && y >= 0 && y < height_)
			depth_[y * width_ + x] = z;
	}

	void clear(Color c) {
		uint32_t x = pack(c);
		std::fill(color_.begin(), color_.end(), x);
		std::fill(depth_.begin(), depth_.end(), 0.0f);
	}

	void init_random_colors() {
		for (int i = 0; i < 70; i++) {
			Color random;
			random.r = std::rand() % 255;
			random.g = std::rand() % 255;
			random.b = std::rand() % 255;
			RNDColor.push_back(random);
		}
	}

	Color give_random_color(int i) {
		if (i >= 0 && i < 70)
			return RNDColor[i];
	}


private:
	int width_, height_;
	std::vector<uint32_t> color_;
	std::vector<float> depth_ = { 0.0f };
	std::vector<Color> RNDColor;

	///EN: When giving the framebuffer a color to work with, we give it 4 paramaters ( R G B A), each of type int with 8 bytes allocated. However, the framebuffer's color array
	///saves the color value as a single number, of type int with 32 bytes allocated. What the function pack() does is combine the 4, small values, into a single, big value.
	///we do this via bit-shifting. Since each value is 8 bits, and we have 4 values, the 'furthest' value will be 24 bits away from the 'nearest' value. 
	///it's like stacking books on top of one another.

	///RO: Atunci cand ii trimitem framebufferului o culoare pe care sa o foloseasca/prelucreze, ii oferim 4 parametrii ( R G B A), fiecare de tip int, cu 8 biti alocati.
	///Totusi, vectorul intern al framebuferrului salveaza culoarea ca o singura valoare. Functia pack() combina cele 4 valori mici intr-o singura valoare mai mare. 
	///in acest sens, folosim bit-shifting. Intrucat fiecare valoare mica are 8 biti, si noi avem 4 valori, atunci cea mai "indepartata" valoare va fi la 24 de biti distanta 
	///fata de cea mai "apropiata" valoare. E ca si cum am aseza un teanc de carti, una peste cealalta.

	uint32_t pack(Color c) {
		return (uint32_t(c.a) << 24) | (uint32_t(c.r) << 16) | (uint32_t(c.g) << 8) | (uint32_t(c.b));
	}

};