# 9. Use stb for JPEG export

## Context

The screening room's preview tool requires JPEG images. The raytracer already separates image storage from file encoding through `ImageSaver`. We need a library that can write JPEG files and allows the tests to read them back.

Alternatives considered:

- [stb](https://github.com/nothings/stb) provides `stb_image_write.h` for encoding and `stb_image.h` for decoding. It offers MIT or public-domain licensing and requires no additional system packages. Its interface uses raw pixel buffers.
- [libjpeg-turbo](https://github.com/libjpeg-turbo/libjpeg-turbo) provides optimised JPEG encoding and decoding, with permissive licences. Its CMake build and C API introduce more integration work for this project.
- [LodePNG](https://github.com/lvandeve/lodepng) is already integrated, but only supports PNG.

## Decision

Use stb for JPEG encoding and test decoding. Download it through CMake `FetchContent` at a fixed Git commit. Implement JPEG export in a new `JpegSaver` class that implements `ImageSaver`. Keep the stb implementation and headers private to the JPEG output code and its tests. Retain `PngSaver` for PNG export.

## Status

Accepted

## Consequences

- The existing rendering and image classes can also produce JPEG files.
- JPEG compression is lossy, so decoded pixels may differ from their original values. Tests must allow for this difference.
- The first build requires network access to download stb. The pinned revision must be updated deliberately.
- Performance and compression quality have not been benchmarked for this project.
