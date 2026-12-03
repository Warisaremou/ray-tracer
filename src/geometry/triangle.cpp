#include "geometry/triangle.h"

#include <stdexcept>
#include <utility>

namespace
{
Vector faceNormal(const Vector& edge1, const Vector& edge2)
{
    Vector perpendicular = edge1.cross(edge2);
    if (perpendicular.dot(perpendicular) == 0.0)
    {
        throw std::domain_error("A triangle needs three corners that are not on one line");
    }
    return perpendicular.normalised();
}
}

Triangle::Triangle(const Vector& a, const Vector& b, const Vector& c,
                   std::shared_ptr<const Material> material)
    : _corner(a), _edge1(b - a), _edge2(c - a), _normal(faceNormal(_edge1, _edge2)),
      _material(std::move(material))
{
    if (_material == nullptr)
    {
        throw std::invalid_argument("A triangle needs a material");
    }
}

// Möller-Trumbore
std::optional<Hit> Triangle::hit(const Ray& ray) const
{
    Vector direction = ray.direction();

    Vector p = direction.cross(_edge2);
    double determinant = _edge1.dot(p);
    if (determinant == 0.0)
    {
        return std::nullopt;
    }

    Vector fromCorner = ray.origin() - _corner;
    double u = fromCorner.dot(p) / determinant;
    if (u < 0.0 || u > 1.0)
    {
        return std::nullopt;
    }

    Vector q = fromCorner.cross(_edge1);
    double v = direction.dot(q) / determinant;
    if (v < 0.0 || u + v > 1.0)
    {
        return std::nullopt;
    }

    double t = _edge2.dot(q) / determinant;
    if (t <= 0.0)
    {
        return std::nullopt;
    }

    return Hit{t, ray.at(t), _normal, _material};
}
