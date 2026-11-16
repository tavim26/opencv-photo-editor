# PhotonFlow

![CI](https://github.com/tavim26/opencv-photo-editor/actions/workflows/ci.yml/badge.svg)

A small non-destructive photo editor written in C++17 with OpenCV and Qt6.
Filters are stacked in a pipeline that can be edited at any time: reorder, disable, remove, or change parameters while the preview updates live.


## Features

- Filter pipeline: add, remove, reorder, enable/disable filters
- Sliders generated automatically from each filter's parameters
- Live preview on a reduced image, processed on a background thread
- Full-resolution export
- "Show original" button for a quick before/after comparison
- Command-line tool for processing a single image

## Filters

| Filter | Implementation |
|---|---|
| Grayscale | Hand-written (weighted channel average) |
| Brightness / Contrast | Hand-written (`pixel * contrast + offset`) |
| Invert | Hand-written |
| Box Blur | Hand-written (average over a square neighbourhood) |
| Gaussian Blur | OpenCV |
| Canny Edges | OpenCV |

## Project structure

```
core/    Image processing library (filters, pipeline, factory). No Qt dependency.
app/     Command-line tool (pf_cli).
gui/     Qt6 desktop application (pf_gui).
tests/   Unit tests (GoogleTest).
assets/  Sample images.
```

## Design notes

- **`core/` is independent from the GUI.** The same library is used by the CLI, the GUI and the tests.
- **Filters describe their own parameters** (name, range, default). The GUI builds sliders from this description and knows nothing about specific filters.
- **Every filter in a pipeline has a stable id**, so selection and reordering keep working when the list changes.
- **Filters never modify their input.** Each one returns a new image, so the original is never changed.
- **The preview runs on a copy of the pipeline** in a worker thread, so the interface stays responsive while sliders move.
- **`FilterFactory` creates filters from a text id**, which is used by the "Add" menu.

## Requirements

- C++17 compiler (GCC or Clang)
- CMake 3.16 or newer
- OpenCV 4
- Qt 6 (Widgets and Concurrent modules)
- GoogleTest is downloaded automatically by CMake (internet needed on first configure)

On Ubuntu / Debian:

```bash
sudo apt install build-essential cmake libopencv-dev qt6-base-dev
```

## Build

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
```

Useful options:

| Option | Default | Meaning |
|---|---|---|
| `PF_BUILD_GUI` | `ON` | Build the Qt application |
| `PF_BUILD_TESTS` | `ON` | Build the unit tests |
| `PF_SANITIZE` | `OFF` | Enable AddressSanitizer and UBSan |

## Run

GUI:

```bash
./build/gui/pf_gui
```

Command line (applies a fixed example pipeline defined in `app/main.cpp`):

```bash
./build/app/pf_cli assets/photo.jpg result.png
```

## Tests

```bash
ctest --test-dir build --output-on-failure
```

The tests cover the pipeline (add, remove, reorder, clone), parameter clamping, the filter factory, and filter correctness (for example, `BrightnessFilter` is compared against OpenCV's `convertTo`).
They run automatically on every push through GitHub Actions (Debug and Release builds).

## Adding a new filter

1. Create a class that inherits from `IFilter` in `core/` and implement `apply`, `name`, `typeId` and `clone`.
2. Register its id in `FilterFactory` (`create` and `availableTypeIds`).
3. Add the `.cpp` file to `core/CMakeLists.txt`.

The GUI menu and sliders pick it up automatically.


## License

See [LICENSE](LICENSE).