#include "io/png_saver.h"

#include <catch2/catch_test_macros.hpp>

TEST_CASE("Png saver gives the extension of PNG files", "[io]")
{
    PngSaver saver;

    REQUIRE(saver.extension() == ".png");
}
