#include "io/png_saver.h"

#include "io/rgb_bytes.h"

#include <lodepng.h>
#include <stdexcept>

std::string PngSaver::extension() const { return ".png"; }

void PngSaver::save(Image& image, const std::string& path)
{
    unsigned int error =
        lodepng::encode(path, toRgbBytes(image), image.width(), image.height(), LCT_RGB);
    if (error != 0)
    {
        throw std::runtime_error(std::string("Could not save PNG: ") + lodepng_error_text(error));
    }
}
