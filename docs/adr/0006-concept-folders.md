# 0006 — Concept folders and where each class lives

## Status

Accepted

## Context

[ADR 0005](0005-source-layout-by-concept.md) decided that `src/` has one
folder per concept and that `tests/` mirrors it, but it did not say which
concepts exist. The first classes (`Vector`, `Ray`, `Sphere`, `Colour`,
`Camera`) now need a home, and we want a clear rule for where the next one
goes.

## Decision

These are the concept folders, with what belongs in each. The header and the
source file of a class sit side by side in its concept folder, and `tests/`
has a folder of the same name.

| Folder | What belongs there | Classes today |
|---|---|---|
| `src/math/` | General maths that knows nothing about rendering | `Vector` |
| `src/geometry/` | Things that exist in the 3D scene and are intersected | `Ray`, `Hit`, `Shape`, `Sphere`, `Plane` |
| `src/colour/` | Colour values | `Colour` |
| `src/render/` | What turns a scene into pixels | `Camera`, `Image` |
| `src/material/` | How a surface is shaded | `Material`, `FlatShader`, `LambertShader` |
| `src/scene/` | The world a ray travels through: its shapes and the sun | `Scene` |
| `src/io/` | Reading and writing files | `ImageSaver`, `PngSaver`, `JpegSaver` |

Includes start from `src/`, as in ADR 0005: `#include "geometry/ray.h"`.
Tests follow the concept folder: `tests/geometry/test_sphere.cpp`.

Current layout:

```
src/
├── main.cpp
├── math/      (vector.*)
├── geometry/  (ray.*, hit.h, shape.h, sphere.*, plane.*, triangle.*)
├── colour/    (colour.*)
├── material/  (material.h, flat_shader.*, lambert_shader.*)
├── scene/     (scene.*)
├── render/    (camera.*, trace.*, image.*)
└── io/        (image_saver.h, png_saver.*, jpeg_saver.*, rgb_bytes.*)
tests/
├── test_main.cpp
├── test_helpers.h, test_helpers.cpp   (shared by every test)
├── math/      (test_vector.cpp)
├── geometry/  (test_ray.cpp, test_sphere.cpp, test_plane.cpp, test_triangle.cpp)
├── colour/    (test_colour.cpp)
├── material/  (test_flat_shader.cpp, test_lambert_shader.cpp)
├── scene/     (test_scene.cpp)
├── render/    (test_camera.cpp, test_trace.cpp, test_image.cpp)
└── io/        (test_rgb_bytes.cpp, test_jpeg_saver.cpp)
```

Helpers shared by tests, such as the vector comparison, live in
`tests/test_helpers.h` and `tests/test_helpers.cpp`. The `tests/` folder is on
the include path of the test target, so any test writes
`#include "test_helpers.h"`.

A new class goes in the folder whose description fits it. If none fits, add a
new concept folder and a row to the table above.

Alternatives considered:

- **A folder per class inside each concept** (`src/math/vector/vector.h`).
  Tried and dropped: it made paths and includes longer, created many folders
  with two files each, and left `src/` and `tests/` with different depths.
- **One `graphics/` folder for `Colour` and `Camera`.** Too broad: a colour
  value and the object that casts rays have little in common.

## Consequences

**Positive:**
- A rule for where new classes go, and a table to update when it changes.
- Short include lines that still say where a class comes from.

**Negative:**
- Concepts overlap at the edges. `Sphere` (geometry) holds a `Colour`, and
  `Camera` (render) builds a `Ray` (geometry). Nothing enforces which folder
  may depend on which, so the table is a convention.
- The right folder for a class can be debatable, and moving it later means
  updating every include of it.
- `src/render/` and `src/colour/` hold one class each for now.

## Not decided here

Everything left out in ADR 0005 stays out: namespaces, one library per folder
and a separate `include/` folder.
