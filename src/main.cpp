#include "render/camera.h"
#include "colour/colour.h"
#include "math/vector.h"
#include "geometry/ray.h"
#include "geometry/sphere.h"

#include <iostream>

int main() {
    const Camera camera(Vector(0, 0, -1), Vector(0, 0, 0));
    const Sphere sphere(Vector(3, 0, 9), 5, Colour(1, 0, 0));
    const Ray ray = camera.rayThroughCentre();

    Colour pixel(0, 0, 0);
    if (sphere.isHitBy(ray)) {
        pixel = sphere.colour();
    }

    std::cout << '(' << pixel.r() << ", " << pixel.g() << ", " << pixel.b() << ")\n";
    return 0;
}
