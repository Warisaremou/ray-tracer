#pragma once

#include "render/image.h"

#include <vector>

// Shared code for saving images in various formats. The image is converted to RGB bytes before saving.
std::vector<unsigned char> toRgbBytes(const Image& image);
