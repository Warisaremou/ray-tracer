#pragma once

#include "geometry/shape.h"
#include "material/material.h"
#include "math/vector.h"

#include <memory>

class Triangle : public Shape
{
  private:
    Vector _corner;
    Vector _edge1;
    Vector _edge2;
    Vector _normal;
    std::shared_ptr<const Material> _material;

  public:
    Triangle(const Vector& a, const Vector& b, const Vector& c,
             std::shared_ptr<const Material> material);

    std::optional<Hit> hit(const Ray& ray) const override;
};
