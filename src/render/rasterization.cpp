#pragma once
#include "render/rasterization.hpp"
#include <cmath>
#include <iostream>

#define _USE_MATH_DEFINES
#include <math.h>

#ifdef SOFTRENDER_OUTPUT_DIR
const std::string outDir = SOFTRENDER_OUTPUT_DIR;
#else
const std::string outDir = "outputs";
#endif


mat<3, 3> RotY(double yaw) {
	double a = yaw;
	mat<3, 3> Ry = { { { std::cos(a), 0, std::sin(a) },{ 0,1,0 },{ -std::sin(a), 0, std::cos(a) } } };
	return Ry;
}

mat<3, 3> RotX(double pitch) {
	double a = pitch;
	mat<3, 3> Rx = { { { 1,0,0 },{ 0, std::cos(a),-std::sin(a) }, { 0, std::sin(a), std::cos(a) } } };
	return Rx;
}

mat<3, 3> ScaleU(double d) {
	mat<3, 3> S = { { { d,0,0 },{ 0,d,0 },{ 0,0,d } } };
	return S;
}

vec3 persp(vec3 v) {
	double c = 10;
	c = 1 - v.z / c;
	return v / c;
}


std::tuple<int, int, float> project(vec3 v, int width, int height) {
	double aspect_ratio = std::min(width, height) / 2;
	return{
		v.x * aspect_ratio + width / 2,
		height / 2 - v.y * aspect_ratio,
		(v.z + 1) / 2
	};
}

std::tuple<float, float> project_uv(vec2 v) {
	return{
		v.x,
		v.y
	};
}

void DrawLine(Framebuffer& fb, Vertex a, Vertex b, Color color) {
	bool steep;
	if (abs(b.x - a.x) >= abs(b.y - a.y))
		steep = 0;
	else steep = 1;

	if (!steep && a.x > b.x) {
		std::swap(a.x, b.x);
		std::swap(a.y, b.y);
	}
	else if (steep && a.y > b.y) {
		std::swap(a.x, b.x);
		std::swap(a.y, b.y);
	}

	if (!steep) {
		for (int x = a.x; x <= b.x; x++) {
			float t = (x - a.x) / (float)(b.x - a.x);
			int y = std::round(a.y + t * (b.y - a.y));
			fb.set(x, y, color);
		}
	}
	else if (steep) {
		for (int y = a.y; y <= b.y; y++) {
			float t = (y - a.y) / (float)(b.y - a.y);
			int x = std::round(a.x + t * (b.x - a.x));
			fb.set(x, y, color);
		}
	}
}

void DrawTriangle(Framebuffer& fb, Vertex a, Vertex b, Vertex c, Texture& tex, Color pixelcolor, int ColorMethod) {
	int minx = std::min(std::min(a.x, b.x), c.x);
	int miny = std::min(std::min(a.y, b.y), c.y);
	int maxx = std::max(std::max(a.x, b.x), c.x);
	int maxy = std::max(std::max(a.y, b.y), c.y);

	minx = std::max(minx, 0);
	miny = std::max(miny, 0);
	maxx = std::min(maxx, fb.width() - 1);
	maxy = std::min(maxy, fb.height() - 1);
	if (minx > maxx || miny > maxy) return;
	
	float max_area = barycenter_area(a.x, a.y, b.x, b.y, c.x, c.y);
	if (max_area < 1) return;


	for(int x = minx; x<=maxx; x++)
		for (int y = miny; y <= maxy; y++) {
			float alpha = barycenter_area(x, y, b.x, b.y, c.x, c.y) / max_area;
			float beta = barycenter_area(x, y, c.x, c.y, a.x, a.y) / max_area;
			float gamma = barycenter_area(x, y, a.x, a.y, b.x, b.y) / max_area;
			if (alpha < 0 || beta < 0 || gamma < 0) continue;

			float z = alpha * a.z + beta * b.z + gamma * c.z;
			if (z < fb.depth_at(x, y)) continue;
			fb.set_depth(x, y, z);

			if (ColorMethod == 1) {
				float u = alpha * a.u + beta * b.u + gamma * c.u;
				float v = alpha * a.v + beta * b.v + gamma * c.v;
				Color color = tex.give_sample(u, v);
				fb.set(x, y, color);
			}
			else {
				fb.set(x, y, pixelcolor);
			}
		}
}

void DrawPixels(Framebuffer& fb, Model& mesh, Texture& tex, double pitch, double yaw, double dist, int view_method) {

	Color white;
	white.r = 255, white.g = 255, white.b = 255, white.a = 255;
	Color black;
	black.r = 0, black.g = 0, black.b = 0, black.a = 255;
	Color red;
	red.r = 255, red.g = 0, red.b = 0, red.a = 255;
	Color blue;
	blue.r = 0, blue.g = 0, blue.b = 255, blue.a = 255;
	Color green;
	green.r = 0, green.g = 255, green.b = 0, green.a = 255;
	Color random;

	mat<3, 3> RotationMatrix = RotY(yaw);
	RotationMatrix = RotX(pitch) * RotationMatrix;
	mat<3, 3> ScaleMatrix = ScaleU(dist);

	Vertex a, b, c;

	int k = 0;

	for (int i = 0; i < mesh.faces(); i++) {
		std::tie(a.x, a.y, a.z) = project(RotationMatrix * ( ScaleMatrix * mesh.give_vertex(0, i) ), fb.width(), fb.height());
		a.u = mesh.give_uv(0, i).x, a.v = mesh.give_uv(0, i).y;
		std::tie(b.x, b.y, b.z) = project(RotationMatrix * (ScaleMatrix * mesh.give_vertex(1, i)), fb.width(), fb.height());
		b.u = mesh.give_uv(1, i).x, b.v = mesh.give_uv(1, i).y;
		std::tie(c.x, c.y, c.z) = project(RotationMatrix * (ScaleMatrix * mesh.give_vertex(2, i)), fb.width(), fb.height());
		c.u = mesh.give_uv(2, i).x, c.v = mesh.give_uv(2, i).y;

	

		if(view_method == 1)
			DrawTriangle(fb, a, b, c, tex, white, 1);

		else if (view_method == 2) {
			float flat = (a.z + b.z + c.z) / 3;
			uint8_t g = static_cast<uint8_t>(flat * 140);
			Color flatcolor{ g , g, g, 255 };
			DrawTriangle(fb, a, b, c, tex, flatcolor, 2);
		}

		else if (view_method == 3) {
			DrawTriangle(fb, a, b, c, tex, fb.give_random_color(k), 2);
			k++;
			if (k == 70) k = 0;
		}

		else if (view_method == 4) {
			DrawLine(fb, a, b, white);
			DrawLine(fb, b, c, white);
			DrawLine(fb, c, a, white);
		}
	}
}

void DrawPixelsToPNG(Framebuffer& fb, Model& mesh, Texture& tex, double pitch, double yaw, double dist) {

	Color white;
	white.r = 255, white.g = 255, white.b = 255, white.a = 255;
	Color black;
	black.r = 0, black.g = 0, black.b = 0, black.a = 255;
	Color red;
	red.r = 255, red.g = 0, red.b = 0, red.a = 255;
	Color blue;
	blue.r = 0, blue.g = 0, blue.b = 255, blue.a = 255;
	Color green;
	green.r = 0, green.g = 255, green.b = 0, green.a = 255;
	Color random;

	mat<3, 3> RotationMatrix = RotY(yaw);
	RotationMatrix = RotX(pitch) * RotationMatrix;
	mat<3, 3> ScaleMatrix = ScaleU(dist);

	Vertex a, b, c;

	int k = 0;

	for (int i = 0; i < mesh.faces(); i++) {
		std::tie(a.x, a.y, a.z) = project(RotationMatrix * (ScaleMatrix * mesh.give_vertex(0, i)), fb.width(), fb.height());
		a.u = mesh.give_uv(0, i).x, a.v = mesh.give_uv(0, i).y;
		std::tie(b.x, b.y, b.z) = project(RotationMatrix * (ScaleMatrix * mesh.give_vertex(1, i)), fb.width(), fb.height());
		b.u = mesh.give_uv(1, i).x, b.v = mesh.give_uv(1, i).y;
		std::tie(c.x, c.y, c.z) = project(RotationMatrix * (ScaleMatrix * mesh.give_vertex(2, i)), fb.width(), fb.height());
		c.u = mesh.give_uv(2, i).x, c.v = mesh.give_uv(2, i).y;

		//std::cout << std::endl << "hi";
		DrawTriangle(fb, a, b, c, tex, white, 1);
	}
	writePNG(fb, outDir + "/OutputFile.png");
}
