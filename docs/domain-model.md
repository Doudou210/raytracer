# Raytracer domain model

| Concept | Responsibility |
| --- | --- |
| `Vector` | Represents a 3D position or direction and provides vector operations. |
| `Colour` | Holds the red, green, and blue components of a pixel or a sphere. |
| `Ray` | Holds an origin and a direction. |
| `Sphere` | Holds a centre, a radius, and a colour. It can tell whether a ray hits it. |
| `Camera` | Sends a ray through the centre of a pixel with `rayThroughPixel`. Its `render` method traces one ray per pixel and returns an `Image`. |
| `Image` | Holds the image dimensions and colours. `pixel(column, row)` reads a pixel and `setPixel(column, row, colour)` writes one. |
| `ImageSaver` | Defines `save(image, path)`. A saver writes the whole image to the supplied path or throws `std::runtime_error`. |
| `PngSaver` | Implements `ImageSaver` for PNG. It converts the colour components to RGB bytes and passes them to LodePNG. |

`trace(ray, sphere)` returns the sphere's colour when the ray hits it, and black otherwise. `main` creates the camera and sphere, asks the camera to render, and passes the resulting image to `PngSaver`.

Pixel coordinates follow the convention in [ADR 0007](adr/0007-coordinate-conventions.md).
