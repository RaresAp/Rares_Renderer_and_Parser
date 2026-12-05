#pragma once
#include "core/framebuffer.hpp"
#include "math/geometry_structures.hpp"
#include "math/geometry_functions.hpp"
#include "io/png_writer.hpp"
#include "io/object.hpp"

mat<3, 3> RotY(double yaw);
mat<3, 3> RotX(double pitch);
vec3 persp(vec3 v);
struct Vertex { int x, y; float z, u, v; };

std::tuple<int, int, float> project(vec3 v, int width, int height);
std::tuple<float, float> project_uv(vec2 v);
void DrawLine(Framebuffer& fb, Vertex a, Vertex b, Color color);
void DrawTriangle(Framebuffer& fb, Vertex a, Vertex b, Vertex c, Texture& tex, Color pixelcolor, int ColorMethod);
void DrawPixels(Framebuffer& fb, Model& mesh, Texture& tex, double pitch, double yaw, double dist, int view_method);
void DrawPixelsToPNG(Framebuffer& fb, Model& mesh, Texture& tex, double pitch, double yaw, double dist);