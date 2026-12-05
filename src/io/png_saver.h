#pragma once

#include "io/image_saver.h"

class PngSaver : public ImageSaver
{
  public:
    std::string extension() const override;

    void save(Image& image, const std::string& path) override;
};
