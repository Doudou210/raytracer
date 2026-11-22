#include "geometry/sphere.h"

#include <cmath>

Sphere::Sphere(const Vector& centre, double radius, const Material& material)
    : _centre(centre), _radius(radius), _material(material) {}

Colour Sphere::colour() const { return _material.colour(); }

bool Sphere::isHitBy(const Ray& ray) const {
    const Vector O = ray.origin();
    const Vector D = ray.direction();
    const Vector C = _centre;
    const Vector L = O - C;

    const double a = D.dot(D);
    const double b = 2.0 * D.dot(L);
    const double c = L.dot(L) - _radius * _radius;
    const double discriminant = b * b - 4.0 * a * c;

    if (discriminant < 0.0) {
        return false;
    }

    const double root = std::sqrt(discriminant);
    const double t1 = (-b - root) / (2.0 * a);
    const double t2 = (-b + root) / (2.0 * a);
    return t1 > 0.0 || t2 > 0.0;
}
