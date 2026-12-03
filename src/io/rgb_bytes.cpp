#include "io/rgb_bytes.h"

#include <algorithm>
#include <cmath>

namespace
{
unsigned char toByte(double channel)
{
    double clamped = std::clamp(channel, 0.0, 1.0);
    return static_cast<unsigned char>(std::lround(clamped * 255));
}
}

std::vector<unsigned char> toRgbBytes(const Image& image)
{
    std::vector<unsigned char> bytes;
    bytes.reserve(image.width() * image.height() * 3);

    for (unsigned int y = 0; y < image.height(); y++)
    {
        for (unsigned int x = 0; x < image.width(); x++)
        {
            Colour pixel = image.pixel(x, y);
            bytes.push_back(toByte(pixel.r()));
            bytes.push_back(toByte(pixel.g()));
            bytes.push_back(toByte(pixel.b()));
        }
    }

    return bytes;
}
