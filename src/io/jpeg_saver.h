#pragma once

#include "io/image_saver.h"

class JpegSaver : public ImageSaver
{
  private:
    int _quality;

  public:
    explicit JpegSaver(int quality);

    std::string extension() const override;

    void save(Image& image, const std::string& path) override;
};
