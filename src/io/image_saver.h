#pragma once

#include "render/image.h"

#include <string>

class ImageSaver
{
  public:
    virtual ~ImageSaver() = default;

    // The extension of the files this saver writes, with its dot, for example ".png".
    virtual std::string extension() const = 0;

    virtual void save(Image& image, const std::string& path) = 0;
};
