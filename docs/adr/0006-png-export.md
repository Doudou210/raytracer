# 6. Use LodePNG for image export

## Context

The client needs images that open in ordinary viewers. PNG preserves pixel values, compresses the image, and uses checksums. We will use a library to handle encoding. We want a permissive licence, a simple C++ API, and a reproducible CMake build without extra packages in the dev container.

- libpng is the reference library and has a permissive licence. It requires zlib and is not installed in our dev container. Its C API would add integration work.
- stb_image_write is a single header offered under MIT or public-domain terms. Its C API takes a pointer to the pixel buffer. The guide reports larger PNG files.
- LodePNG uses the zlib licence, has one `.cpp` and one `.h`, and requires no additional packages. Its C++ API accepts `std::vector<unsigned char>`. The guide reports slower PNG encoding.
- Writing PPM ourselves would require no library. The files are larger and support in ordinary viewers is limited.

## Decision

Use [LodePNG](https://github.com/lvandeve/lodepng). Download it through CMake `FetchContent`, as we do for doctest, and pin it to commit `7b2893e35891c0c85bee5595caafaf3c2044b409` because the project has no releases. Keep production use of the library in `src/output/`, inside `PngSaver`, which implements `ImageSaver`. A library change stays local to the saver, and a new format can have its own saver.

## Status

Accepted

## Consequences

- The first build needs network access to fetch LodePNG. Upgrades require changing the pinned commit.
- `ImageSaver` adds a layer with one implementation today. It lets us add another output format without changing how images are rendered.
- The guide identifies slower encoding as a trade-off. We have no project benchmark, and for the first 400 × 300 render, integration and API simplicity take priority.
