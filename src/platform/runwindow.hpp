#pragma once

#include <iostream>
#include <vector>

#include "core/framebuffer.hpp"
#include "io/object.hpp"
#include "render/rasterization.hpp"
#include "render/text.hpp"

int RunWindow(std::vector<Model>& MeshVector, std::vector<Texture>& TextureVector, Framebuffer& fb);