#include "platform/runwindow.hpp"

#include <SDL.h>
#include <iostream>

int RunWindow(std::vector<Model>& MeshVector, std::vector<Texture>& TextureVector, Framebuffer& fb) {
	SDL_SetMainReady();
	if (SDL_Init(SDL_INIT_VIDEO) != 0) {
		std::cout << "SDL_INIT failed: " << SDL_GetError();
		return 0;
	}

	SDL_Window* window = SDL_CreateWindow("Renderer & Parser by Apostol Rares", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 800, 800, SDL_WINDOW_SHOWN);
	if (!window) {
		std::cout << "Window creation failed: " << SDL_GetError();
		SDL_Quit();
		return 0;
	}

	SDL_Event e;
	SDL_Surface* fbSurface = SDL_CreateRGBSurfaceWithFormatFrom(fb.pixels(), fb.width(), fb.height(), 32, fb.width() * 4, SDL_PIXELFORMAT_ARGB8888);

	double pitch = 1.0, yaw = 1.0, dist = 1.0;
	bool dragging = false;

	bool run = 1; int view_method = 1; int nrm = 0;

	std::string Line1 = "CONTROLS:";
	std::string Line2 = "1 - Texture View";
	std::string Line3 = "2 - Depth View";
	std::string Line4 = "3 - Triangle View";
	std::string Line5 = "4 - Wireframe View";
	std::string Line6 = "A and D - Change Model";
	std::string Line7 = "I - Generate PNG";
	std::string Line8 = "Mouse - Move and Rotate";

	while (run) {

		while (SDL_PollEvent(&e)) {
			if (e.type == SDL_QUIT) run = 0;
			else if (e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT) dragging = true;
			else if (e.type == SDL_MOUSEBUTTONUP && e.button.button == SDL_BUTTON_LEFT) dragging = false;
			else if (e.type == SDL_MOUSEMOTION && dragging) {
				yaw += e.motion.xrel * 0.01;
				pitch += e.motion.yrel * 0.01;
				if (pitch > M_PI / 2) pitch = M_PI / 2;
				if (pitch < -M_PI / 2) pitch = -M_PI / 2;
			}
			else if (e.type == SDL_MOUSEWHEEL) {
				int scroll = e.wheel.y;
				dist += scroll * 0.05;
				if (dist > 1) dist = 1;
				if (dist < 0.5) dist = 0.5;
			}
			else if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_1) view_method = 1;
			else if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_2) view_method = 2;
			else if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_3) view_method = 3;
			else if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_4) view_method = 4;
			else if (e.type == SDL_KEYDOWN && e.key.repeat == 0 && e.key.keysym.scancode == SDL_SCANCODE_A) {
				if (nrm > 0) nrm--;
				else if (nrm == 0) nrm = 4;
			}
			else if (e.type == SDL_KEYDOWN && e.key.repeat == 0 && e.key.keysym.scancode == SDL_SCANCODE_D) {
				if (nrm < 4) nrm++;
				else if (nrm == 4) nrm = 0;
			}
			else if (e.type == SDL_KEYDOWN && e.key.repeat == 0 && e.key.keysym.scancode == SDL_SCANCODE_I) {
				fb.clear(Color{ 0, 0, 0, 255 });
				DrawPixelsToPNG(fb, MeshVector[nrm], TextureVector[nrm], pitch, yaw, dist);
			}
		}

		fb.clear(Color{ 0, 0, 0, 255 });


		//DrawPixels(fb, MeshVector[0], TextureVector[0], pitch, yaw, dist, view_method);
		//DrawPixels(fb, MeshVector[1], TextureVector[1], pitch, yaw);
		//DrawPixels(fb, MeshVector[2], TextureVector[2], pitch, yaw, dist, view_method);
		DrawPixels(fb, MeshVector[nrm], TextureVector[nrm], pitch, yaw, dist, view_method);
		DrawText(fb, 8, 8, Line1, Color{ 255,255,255 }, 2);
		DrawText(fb, 8, 24, Line2, Color{ 255,255,255 }, 2);
		DrawText(fb, 8, 40, Line3, Color{ 255,255,255 }, 2);
		DrawText(fb, 8, 56, Line4, Color{ 255,255,255 }, 2);
		DrawText(fb, 8, 72, Line5, Color{ 255,255,255 }, 2);
		DrawText(fb, 8, 88, Line6, Color{ 255,255,255 }, 2);
		DrawText(fb, 8, 104, Line7, Color{ 255,255,255 }, 2);
		DrawText(fb, 8, 120, Line8, Color{ 255,255,255 }, 2);

		SDL_BlitSurface(fbSurface, nullptr, SDL_GetWindowSurface(window), nullptr);
		SDL_UpdateWindowSurface(window);

	}

	SDL_FreeSurface(fbSurface);
	SDL_DestroyWindow(window);
	SDL_Quit();
	return 0;
}