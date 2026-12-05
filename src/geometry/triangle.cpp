#include "geometry/triangle.h"

#include <stdexcept>
#include <utility>

Triangle::Triangle(const Vector& a, const Vector& b, const Vector& c,
                   std::shared_ptr<const Material> material)
    : _corner(a), _edge1(b - a), _edge2(c - a), _normal(_edge1.cross(_edge2).normalised()),
      _material(std::move(material))
{
    if (_material == nullptr)
    {
        throw std::invalid_argument("A triangle needs a material");
    }
}

std::optional<Hit> Triangle::hit(const Ray& ray) const
{
    Vector direction = ray.direction();

    Vector directionCrossEdge2 = direction.cross(_edge2);
    double determinant = _edge1.dot(directionCrossEdge2);
    if (determinant == 0.0)
    {
        return std::nullopt;
    }

    Vector fromCorner = ray.origin() - _corner;
    double u = fromCorner.dot(directionCrossEdge2) / determinant;
    if (u < 0.0 || u > 1.0)
    {
        return std::nullopt;
    }

    Vector fromCornerCrossEdge1 = fromCorner.cross(_edge1);
    double v = direction.dot(fromCornerCrossEdge1) / determinant;
    if (v < 0.0 || u + v > 1.0)
    {
        return std::nullopt;
    }

    double t = _edge2.dot(fromCornerCrossEdge1) / determinant;
    if (t <= 0.0)
    {
        return std::nullopt;
    }

    return Hit{t, ray.at(t), _normal, _material};
}
