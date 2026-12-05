#include "io/jpeg_saver.h"

#include "io/rgb_bytes.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <stb_image_write.h>

#include <stdexcept>

namespace
{
const int rgbChannels = 3;
}

JpegSaver::JpegSaver(int quality) : _quality(quality)
{
    if (quality < 1 || quality > 100)
    {
        throw std::domain_error("A JPEG quality goes from 1 to 100");
    }
}

std::string JpegSaver::extension() const { return ".jpg"; }

void JpegSaver::save(Image& image, const std::string& path)
{
    int written = stbi_write_jpg(path.c_str(), static_cast<int>(image.width()),
                                 static_cast<int>(image.height()), rgbChannels,
                                 toRgbBytes(image).data(), _quality);
    if (written == 0)
    {
        throw std::runtime_error("Could not save JPEG: " + path);
    }
}
