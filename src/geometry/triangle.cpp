#include "geometry/triangle.h"

#include "geometry/plane.h"

Triangle::Triangle(const Vector& a, const Vector& b, const Vector& c, const Material& material)
    : _a(a), _b(b), _c(c), _material(material) {}

std::optional<Hit> Triangle::hit(const Ray& ray) const {
    const Vector normal = (_b - _a).cross(_c - _a);
    if (normal.length() == 0.0) {
        return std::nullopt;
    }

    const Plane plane(_a, normal, _material);
    const auto hit = plane.hit(ray);
    if (!hit) {
        return std::nullopt;
    }

    const Vector point = hit->point;
    if ((_b - _a).cross(point - _a).dot(normal) < 0.0 ||
        (_c - _b).cross(point - _b).dot(normal) < 0.0 ||
        (_a - _c).cross(point - _c).dot(normal) < 0.0) {
        return std::nullopt;
    }

    return hit;
}
