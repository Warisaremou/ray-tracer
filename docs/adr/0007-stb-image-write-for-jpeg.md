# 0007 — Use stb_image_write to save JPEG files

## Status

Accepted

## Context

The screening room's preview tool only opens JPEG files, and the ray tracer
only saves PNG (through LodePNG). LodePNG does not write JPEG, so a new
encoder is needed.

The design already allows a new format without touching the code that works:
`ImageSaver` is an interface and `PngSaver` is one implementation. A
`JpegSaver` is a second implementation, and the encoder library is the only
new tool.

What we need from the library:

- It encodes 8-bit RGB with a quality setting.
- It builds on Linux, macOS and Windows with CMake, like the rest of the
  project (ADR 0002), without a system package.
- It can be pinned to a version, as Catch2 and LodePNG are.
- It is small enough to read.

Alternatives considered:

- **libjpeg-turbo.** The reference implementation, fast and complete. But it
  is a C library with its own CMake build, a compiler dependency (NASM for the
  fast paths), and either a system package (which changes the dev container,
  ADR 0001) or a long `FetchContent` build. Too heavy for writing one file.
- **TinyJPEG (`jo_jpeg`).** Even smaller than stb, but it has fewer features,
  and it is less used and less maintained.
- **Converting the PNG with an external tool (ImageMagick).** It adds a
  program that must be installed at run time, and a second step to every
  render.

## Decision

Use `stb_image_write.h` from the `stb` collection, which provides
`stbi_write_jpg`. Fetch the `stb` repository with CMake `FetchContent`, pinned
to a commit, because the project has no release tags:
`6b5799bae8a1fe3792691ef4b72ae26434c3e799`.

`stb` has no `CMakeLists.txt`, so `FetchContent` only downloads it. We add the
folder to the include path of `raytracer_core` as a `SYSTEM` directory, and
define `STB_IMAGE_WRITE_IMPLEMENTATION` in exactly one file,
`src/io/jpeg_saver.cpp`. Only that file includes the header.

`JpegSaver` implements `ImageSaver`, like `PngSaver`. Its constructor takes
the quality, from 1 to 100. Its `save` throws `std::runtime_error` if the file
cannot be written, as `PngSaver` does.

## Consequences

**Positive:**
- One header and one function call: the encoder fits in a few lines.
- Same `FetchContent` pattern as Catch2 and LodePNG, so the repository stays
  self-contained and the build needs no system package.
- Public domain (or MIT, at our choice): no licence obligations.

**Negative:**
- `stb` is one large repository for one header. `FetchContent` downloads all of
  it on the first configure.
- `stb` has no releases, so we pin a commit. Updating means changing the hash
  in `CMakeLists.txt` by hand.
- `stbi_write_jpg` has few options: no progressive files and no control over
  chroma subsampling. That is enough for a preview.
- It is a C header with `static` functions, so we must include it with
  `SYSTEM` to keep its warnings out of our build.
