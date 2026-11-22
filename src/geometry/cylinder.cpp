#include "geometry/cylinder.h"

#include <cmath>

Cylinder::Cylinder(const Vector& axisPoint, double radius, const Material& material)
    : _axisPoint(axisPoint), _radius(radius), _material(material) {}

std::optional<Hit> Cylinder::hit(const Ray& ray) const {
    const Vector offset = ray.origin() - _axisPoint;
    const Vector direction = ray.direction();
    const Vector radialOffset(offset.x(), 0, offset.z());
    const Vector radialDirection(direction.x(), 0, direction.z());

    const double a = radialDirection.dot(radialDirection);
    if (a == 0.0) {
        return std::nullopt;
    }

    const double b = 2.0 * radialDirection.dot(radialOffset);
    const double c = radialOffset.dot(radialOffset) - _radius * _radius;
    const double discriminant = b * b - 4.0 * a * c;
    if (discriminant < 0.0) {
        return std::nullopt;
    }

    const double root = std::sqrt(discriminant);
    const double t1 = (-b - root) / (2.0 * a);
    const double t2 = (-b + root) / (2.0 * a);
    const double t = t1 > 0.0 ? t1 : t2;
    if (t <= 0.0) {
        return std::nullopt;
    }

    const Vector point = ray.at(t);
    const Vector radialHit = radialOffset + t * radialDirection;
    const Vector normal = (1.0 / _radius) * radialHit;
    return Hit{t, point, normal, _material};
}
