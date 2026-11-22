# 7. Define world and pixel coordinates

## Context

The camera needs to turn a pixel address into a ray through the pixel's centre. Image rows are counted from the top, while the scene uses an upward vertical axis. The same conventions must hold in the camera, image storage, and PNG output.

## Decision

Use world coordinates with x pointing right, y pointing up, and z pointing forward from the camera. The positive z direction keeps the convention from the single-pixel prototype. Number pixels from zero at the top left, with columns increasing to the right and rows increasing downward. This matches the order in which we write PNG rows.

An alternative is to look along negative z, as in *Ray Tracing in One Weekend*. We kept positive z so the camera and sphere coordinates from the prototype carry over directly.

## Status

Accepted

## Consequences

- The camera reverses the row offset when calculating world y and aims at the centre of each pixel.
- The image and PNG saver can traverse pixels in the same order, one row at a time from the top.
- Examples that use negative z for forward need their coordinate conventions translated before reuse.
