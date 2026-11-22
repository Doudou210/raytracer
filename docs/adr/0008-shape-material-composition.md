# 8. A shape has a material

## Context

The raytracer needs to determine where a ray hits and how that surface responds to light. The intersection depends on the shape's geometry. The response to light depends on its material. The same material can be used on a sphere, a plane, or a cylinder.

## Decision

Use composition. Each concrete shape stores a `Material` and includes it in the `Hit` it returns. The geometry computes the point and normal. At rendering time, `trace` asks the hit's material to shade the surface.

An alternative was to represent materials with subclasses of each shape, such as `MatteSphere` and `MattePlane`. That would require a separate subclass for each new combination of shape and material.

## Status

Accepted

## Consequences

- A shape can be constructed with a different material without changing its intersection code.
- Each concrete shape stores its material and copies it into each reported hit.
- `Material` currently implements diffuse shading. Supporting a different shading model will require a change to the material design.
