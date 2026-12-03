#include "io/rgb_bytes.h"

#include <catch2/catch_test_macros.hpp>
#include <vector>

TEST_CASE("Rgb bytes turn each channel into a byte from 0 to 255", "[io]")
{
    Image image(1, 1);
    image.setPixel(0, 0, Colour(1, 0.5, 0));

    // 1 * 255 = 255, 0.5 * 255 = 127.5 rounds to 128, 0 * 255 = 0.
    REQUIRE(toRgbBytes(image) == std::vector<unsigned char>{255, 128, 0});
}

TEST_CASE("Rgb bytes clamp channels outside the range 0 to 1", "[io]")
{
    Image image(1, 1);
    image.setPixel(0, 0, Colour(-0.5, 2, 0.2));

    // -0.5 becomes 0, 2 becomes 255, 0.2 * 255 = 51.
    REQUIRE(toRgbBytes(image) == std::vector<unsigned char>{0, 255, 51});
}

TEST_CASE("Rgb bytes go row by row from the top left", "[io]")
{
    Image image(2, 2);
    image.setPixel(0, 0, Colour(1, 0, 0));
    image.setPixel(1, 0, Colour(0, 1, 0));
    image.setPixel(0, 1, Colour(0, 0, 1));
    image.setPixel(1, 1, Colour(1, 1, 1));

    // Top row: red, green. Bottom row: blue, white.
    REQUIRE(toRgbBytes(image) == std::vector<unsigned char>{255, 0,   0,   0,   255, 0,
                                                            0,   0,   255, 255, 255, 255});
}
