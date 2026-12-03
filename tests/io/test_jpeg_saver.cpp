#include "io/jpeg_saver.h"

#include <catch2/catch_test_macros.hpp>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <stdexcept>
#include <vector>

namespace
{
std::vector<unsigned char> readFile(const std::filesystem::path& path)
{
    std::ifstream file(path, std::ios::binary);
    return std::vector<unsigned char>(std::istreambuf_iterator<char>(file),
                                      std::istreambuf_iterator<char>());
}

Image smallImage()
{
    Image image(8, 4);
    image.setPixel(0, 0, Colour(1, 0, 0));
    image.setPixel(7, 3, Colour(0, 0, 1));
    return image;
}
} // namespace

TEST_CASE("Jpeg saver writes a JPEG file", "[io]")
{
    std::filesystem::path path = std::filesystem::temp_directory_path() / "raytracer_test.jpg";
    Image image = smallImage();

    JpegSaver saver(90);
    saver.save(image, path.string());

    // Every JPEG file starts with the marker FF D8 and ends with FF D9.
    std::vector<unsigned char> bytes = readFile(path);
    std::filesystem::remove(path);

    REQUIRE(bytes.size() > 4);
    REQUIRE(bytes[0] == 0xFF);
    REQUIRE(bytes[1] == 0xD8);
    REQUIRE(bytes[bytes.size() - 2] == 0xFF);
    REQUIRE(bytes[bytes.size() - 1] == 0xD9);
}

TEST_CASE("Jpeg saver throws when the file cannot be written", "[io]")
{
    Image image = smallImage();
    JpegSaver saver(90);

    REQUIRE_THROWS_AS(saver.save(image, "/this/folder/does/not/exist/image.jpg"),
                      std::runtime_error);
}

TEST_CASE("Jpeg saver refuses a quality below 1", "[io]")
{
    REQUIRE_THROWS_AS(JpegSaver(0), std::domain_error);
}

TEST_CASE("Jpeg saver refuses a quality above 100", "[io]")
{
    REQUIRE_THROWS_AS(JpegSaver(101), std::domain_error);
}

TEST_CASE("Jpeg saver accepts the qualities 1 and 100", "[io]")
{
    REQUIRE_NOTHROW(JpegSaver(1));
    REQUIRE_NOTHROW(JpegSaver(100));
}

TEST_CASE("Jpeg saver gives the extension of JPEG files", "[io]")
{
    JpegSaver saver(90);

    REQUIRE(saver.extension() == ".jpg");
}
