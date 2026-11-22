#pragma once

#include "geometry/shape.h"
#include "material/material.h"
#include "math/vector.h"

class Cylinder : public Shape {
public:
    // An infinite cylinder with a positive radius and a vertical axis through axisPoint.
    Cylinder(const Vector& axisPoint, double radius, const Material& material);

    std::optional<Hit> hit(const Ray& ray) const override;

private:
    Vector _axisPoint;
    double _radius;
    Material _material;
};
