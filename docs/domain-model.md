# Raytracer domain model

| Concept | Responsibility |
| --- | --- |
| `Vector` | Represents a 3D position or direction and provides vector operations. |
| `Colour` | Holds the red, green, and blue components of a pixel or a material. |
| `Material` | Holds a base colour and shades it using the surface normal and the direction towards the light. |
| `Ray` | Holds an origin and a direction. `at(t)` returns the point at parameter `t`. |
| `Hit` | Holds the ray parameter `t`, the point of contact, the unit normal there, and the shape's material. |
| `Shape` | Defines `hit(ray)`, which returns the nearest impact with `t > 0` and a unit normal, or no impact. |
| `Sphere` | Implements `Shape` for a sphere with a centre, a radius, and a material. |
| `Plane` | Implements `Shape` for a plane with a point, a unit normal, and a material. The demo uses it as a floor. |
| `Cylinder` | Implements `Shape` for an infinite vertical cylinder with an axis point, a radius, and a material. |
| `Scene` | Owns the shapes and stores a unit vector towards the sun. `nearestHit(ray)` finds the nearest impact among its shapes. |
| `Camera` | Sends a ray through the centre of a pixel with `rayThroughPixel`. Its `render` method traces one ray per pixel through a `Scene` and returns an `Image`. |
| `Image` | Holds the image dimensions and colours. `pixel(column, row)` reads a pixel and `setPixel(column, row, colour)` writes one. |
| `ImageSaver` | Defines `save(image, path)`. A saver writes the whole image to the supplied path or throws `std::runtime_error`. |
| `PngSaver` | Implements `ImageSaver` for PNG. It converts the colour components to RGB bytes and passes them to LodePNG. |

`trace(ray, scene)` asks the scene for the nearest hit. If there is a hit, its material shades the surface using the hit normal and the sun's direction. A ray that misses returns black. `main` sets up a scene with a red sphere and a grey floor, asks the camera to render it, and passes the resulting image to `PngSaver`.

Pixel coordinates follow the convention in [ADR 0007](adr/0007-coordinate-conventions.md).
