#include "colour/colour.h"
#include "geometry/plane.h"
#include "geometry/sphere.h"
#include "geometry/triangle.h"
#include "io/jpeg_saver.h"
#include "material/lambert_shader.h"
#include "math/vector.h"
#include "render/camera.h"
#include "scene/scene.h"

#include <filesystem>
#include <iostream>
#include <memory>
#include <string>

int main()
{
    const unsigned int imageWidth = 512;
    const unsigned int imageHeight = 512;
    const std::filesystem::path outputFolder = "output";

    Camera camera(Vector(0, 0, -1), Vector(0, 0, 0), 2.0);
    // The sun shines from above, from the left and from behind the camera.
    Scene scene(Vector(-1, 1, -1));
    scene.add(std::make_unique<Sphere>(
        Vector(0, 0, 9), 3.0, std::make_shared<LambertShader>(Colour(0.0, 0.0, 0.5))));
    scene.add(std::make_unique<Plane>(
        Vector(0, -5, 0), Vector(0, 1, 0), std::make_shared<LambertShader>(Colour(0.8, 0.8, 0.8))));

    scene.add(std::make_unique<Triangle>(
        Vector(3, -2, 6), Vector(4.5, 2, 6), Vector(6, -2, 6),
        std::make_shared<LambertShader>(Colour(0.1, 0.7, 0.2))));

    Image image = camera.render(scene, imageWidth, imageHeight);

    JpegSaver saver(90);
    const std::string outputPath = (outputFolder / ("image" + saver.extension())).string();

    std::filesystem::create_directories(outputFolder);
    saver.save(image, outputPath);

    std::cout << "Saved " << outputPath << "\n";
    return 0;
}
