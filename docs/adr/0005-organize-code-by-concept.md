# 5. Organize files by concept

## Context

A single source folder will become harder to navigate as we add rays, shapes, cameras, and images. Contributors should be able to find a class and its tests by looking for the concept it represents.

## Decision

Use one folder per concept under `src/` and mirror that structure under `tests/`. Start with `src/math/` for Vector and `tests/math/` for its tests. Include these headers by their path from `src/`, such as `#include "math/vector.h"`. Create a folder when its first class is added.

## Status

Proposed

## Consequences

Related classes and their tests are easier to find. Moving a class between folders requires updating its include paths and CMake entries. Contributors also need to agree on where a new concept belongs.

- Add namespaces when names collide or partner studios integrate the code into their own projects.
- Consider separate libraries for folders when we need to enforce dependency boundaries or build times grow.
- Keep concept headers next to their source files for now. The existing greeting header stays in `include/`. If we ship the raytracer as a library, use a separate public include tree for its API and keep internal headers under `src/`.
