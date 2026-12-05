#include "geometry/triangle.h"
#include "material/lambert_shader.h"
#include "test_helpers.h"

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include <cmath>
#include <memory>
#include <optional>
#include <stdexcept>

namespace
{
// A triangle in the plane z = 5, with its corners at (0, 0, 5), (1, 0, 5) and (0, 1, 5).
// Edge vectors from the first corner: (1, 0, 0) and (0, 1, 0). Their cross product is (0, 0, 1).
Triangle flatTriangle() { return Triangle(Vector(0, 0, 5), Vector(1, 0, 5), Vector(0, 1, 5), redMaterial()); }

// A ray from (x, y, 0) going along +z. It reaches the plane z = 5 at t = 5, at (x, y, 5).
Ray rayAt(double x, double y) { return Ray(Vector(x, y, 0), Vector(0, 0, 1)); }
} // namespace

// Hits in the middle

TEST_CASE("Triangle gives the hit of a ray through its middle", "[triangle]")
{
    // (0.25, 0.25) is inside: u = 0.25, v = 0.25, u + v = 0.5.
    std::optional<Hit> hit = flatTriangle().hit(rayAt(0.25, 0.25));

    REQUIRE(hit.has_value());
    REQUIRE(hit->t == Catch::Approx(5).margin(tolerance));
    REQUIRE_THAT(hit->point, ApproxEquals(Vector(0.25, 0.25, 5)));
    REQUIRE_THAT(hit->normal, ApproxEquals(Vector(0, 0, 1)));
}

TEST_CASE("Triangle gives the hit and normal of a slanted triangle", "[triangle]")
{
    // Corners (0, 0, 4), (4, 0, 4) and (0, 4, 8). The edge vectors are (4, 0, 0) and (0, 4, 4).
    // Their cross product is (0*4 - 0*4, 0*0 - 4*4, 4*4 - 0*0) = (0, -16, 16), of length 16 * sqrt(2),
    // so the unit normal is (0, -1, 1) / sqrt(2).
    // The plane is z - y = 4. The ray from (1, 1, 0) along +z meets it at z = 5, so t = 5, and
    // the point (1, 1, 5) has u = 1/4 and v = 1/4: inside.
    Triangle slanted(Vector(0, 0, 4), Vector(4, 0, 4), Vector(0, 4, 8), redMaterial());

    std::optional<Hit> hit = slanted.hit(rayAt(1, 1));

    REQUIRE(hit.has_value());
    REQUIRE(hit->t == Catch::Approx(5).margin(tolerance));
    REQUIRE_THAT(hit->point, ApproxEquals(Vector(1, 1, 5)));
    REQUIRE_THAT(hit->normal, ApproxEquals(Vector(0, -0.5 * std::sqrt(2), 0.5 * std::sqrt(2))));
}

// Hits on the boundary: the edges and the corners count as hits.

TEST_CASE("Triangle is hit by a ray on the edge from the first to the second corner", "[triangle]")
{
    // (0.5, 0): v = 0.
    std::optional<Hit> hit = flatTriangle().hit(rayAt(0.5, 0));

    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->point, ApproxEquals(Vector(0.5, 0, 5)));
}

TEST_CASE("Triangle is hit by a ray on the edge from the first to the third corner", "[triangle]")
{
    // (0, 0.5): u = 0.
    std::optional<Hit> hit = flatTriangle().hit(rayAt(0, 0.5));

    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->point, ApproxEquals(Vector(0, 0.5, 5)));
}

TEST_CASE("Triangle is hit by a ray on the edge from the second to the third corner", "[triangle]")
{
    // (0.5, 0.5): u + v = 1.
    std::optional<Hit> hit = flatTriangle().hit(rayAt(0.5, 0.5));

    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->point, ApproxEquals(Vector(0.5, 0.5, 5)));
}

TEST_CASE("Triangle is hit by a ray through its first corner", "[triangle]")
{
    REQUIRE(flatTriangle().hit(rayAt(0, 0)).has_value());
}

TEST_CASE("Triangle is hit by a ray through its second corner", "[triangle]")
{
    REQUIRE(flatTriangle().hit(rayAt(1, 0)).has_value());
}

TEST_CASE("Triangle is hit by a ray through its third corner", "[triangle]")
{
    REQUIRE(flatTriangle().hit(rayAt(0, 1)).has_value());
}

// Misses just outside, one for each edge

TEST_CASE("Triangle is missed by a ray just outside the edge from the first to the second corner",
          "[triangle]")
{
    // (0.5, -0.01): v < 0.
    REQUIRE_FALSE(flatTriangle().hit(rayAt(0.5, -0.01)).has_value());
}

TEST_CASE("Triangle is missed by a ray just outside the edge from the first to the third corner",
          "[triangle]")
{
    // (-0.01, 0.5): u < 0.
    REQUIRE_FALSE(flatTriangle().hit(rayAt(-0.01, 0.5)).has_value());
}

TEST_CASE("Triangle is missed by a ray just outside the edge from the second to the third corner",
          "[triangle]")
{
    // (0.51, 0.51): u + v = 1.02 > 1.
    REQUIRE_FALSE(flatTriangle().hit(rayAt(0.51, 0.51)).has_value());
}

TEST_CASE("Triangle is missed by a ray far from it, in the plane it lies in", "[triangle]")
{
    REQUIRE_FALSE(flatTriangle().hit(rayAt(1, 1)).has_value());
}

// Rays that cannot hit, or hit from behind

TEST_CASE("Triangle is missed by a ray parallel to it", "[triangle]")
{
    // The direction (1, 0, 0) is perpendicular to the normal (0, 0, 1): n·D = 0.
    Ray ray(Vector(-1, 0.25, 0), Vector(1, 0, 0));

    REQUIRE_FALSE(flatTriangle().hit(ray).has_value());
}

TEST_CASE("Triangle is missed by a ray travelling in the plane it lies in", "[triangle]")
{
    // The ray is inside the plane z = 5 and crosses the triangle, but is still parallel to it.
    Ray ray(Vector(-1, 0.25, 5), Vector(1, 0, 0));

    REQUIRE_FALSE(flatTriangle().hit(ray).has_value());
}

TEST_CASE("Triangle is missed when it is behind the ray", "[triangle]")
{
    // From z = 10 going along +z, the plane z = 5 is at t = -5.
    Ray ray(Vector(0.25, 0.25, 10), Vector(0, 0, 1));

    REQUIRE_FALSE(flatTriangle().hit(ray).has_value());
}

TEST_CASE("Triangle is hit from behind, with the same normal", "[triangle]")
{
    // From z = 10 going along -z, the plane is at t = 5. The normal does not flip.
    Ray ray(Vector(0.25, 0.25, 10), Vector(0, 0, -1));

    std::optional<Hit> hit = flatTriangle().hit(ray);

    REQUIRE(hit.has_value());
    REQUIRE(hit->t == Catch::Approx(5).margin(tolerance));
    REQUIRE_THAT(hit->normal, ApproxEquals(Vector(0, 0, 1)));
}

TEST_CASE("Triangle is missed by a ray starting on it", "[triangle]")
{
    // The origin is on the triangle, so t = 0, which is not in front of the origin.
    Ray ray(Vector(0.25, 0.25, 5), Vector(0, 0, 1));

    REQUIRE_FALSE(flatTriangle().hit(ray).has_value());
}

// The order of the corners, the material, and invalid triangles

TEST_CASE("Triangle normal flips when the order of the corners is reversed", "[triangle]")
{
    // The corners (0, 0, 5), (0, 1, 5), (1, 0, 5): the edge vectors are (0, 1, 0) and (1, 0, 0).
    // Their cross product is (0, 0, -1).
    Triangle reversed(Vector(0, 0, 5), Vector(0, 1, 5), Vector(1, 0, 5), redMaterial());

    std::optional<Hit> hit = reversed.hit(rayAt(0.25, 0.25));

    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->normal, ApproxEquals(Vector(0, 0, -1)));
}

TEST_CASE("Triangle gives its own material in the hit information", "[triangle]")
{
    std::shared_ptr<const Material> material = redMaterial();
    Triangle triangle(Vector(0, 0, 5), Vector(1, 0, 5), Vector(0, 1, 5), material);

    std::optional<Hit> hit = triangle.hit(rayAt(0.25, 0.25));

    REQUIRE(hit.has_value());
    REQUIRE(hit->material == material);
}

TEST_CASE("Triangle refuses corners on one line", "[triangle]")
{
    REQUIRE_THROWS_AS(Triangle(Vector(0, 0, 5), Vector(1, 1, 5), Vector(2, 2, 5), redMaterial()),
                      std::domain_error);
}

TEST_CASE("Triangle refuses two equal corners", "[triangle]")
{
    REQUIRE_THROWS_AS(Triangle(Vector(0, 0, 5), Vector(0, 0, 5), Vector(0, 1, 5), redMaterial()),
                      std::domain_error);
}

TEST_CASE("Triangle refuses a missing material", "[triangle]")
{
    REQUIRE_THROWS_AS(Triangle(Vector(0, 0, 5), Vector(1, 0, 5), Vector(0, 1, 5), nullptr),
                      std::invalid_argument);
}
