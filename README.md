# cv-inspect

A C++17/OpenCV industrial vision toolkit for detecting surface defects such as
scratches, stains, edge chips, and abnormal high-contrast regions.

![QML Workbench](docs/images/qml-workbench.png)

The project is designed as a resume-ready computer vision project: it includes a
modular CMake structure, a command-line pipeline, debug visualization, synthetic
sample generation, annotated output images, and CSV/JSON reports.

## Interview Demo

For a short live walkthrough, use [docs/demo_walkthrough.md](docs/demo_walkthrough.md).
It covers the 30-second pitch, build commands, files to open, artifacts to show,
and likely interview questions.

```powershell
.\workplace\scripts\run_interview_demo.ps1
```

To build a portable Windows demo ZIP with the Qt runtime and sample assets:

```powershell
.\workplace\scripts\package_demo.ps1 -Preset windows-release
```

The script auto-loads the MSVC x64 build environment and accepts `-QtBin` /
`-OpenCvBin` overrides when dependencies are installed in different locations.

## Features

- Single-image and batch directory inspection
- Defect detection with classic OpenCV image processing
- Pluggable vision backend design with OpenCV default and HALCON-ready extension point
- Scratch, spot, edge-chip, and unknown anomaly labels
- Annotated output images with bounding boxes and scores
- CSV and JSON report generation
- Debug mode for intermediate pipeline images
- Recursive directory scanning
- Processing throughput and defect-type summary
- Lightweight CTest-based smoke tests
- Synthetic sample generator for quick demos
- Qt 6/QML desktop frontend for visual inspection demos
- Desktop controls for inspection profile and OpenCV/HALCON backend selection
- CMake presets, QML components, and GitHub Actions CI
- Evaluation tool for precision, recall, and F1 measurement
- Workplace job runner for reproducible inspection tasks

## Pipeline

1. Convert input image to grayscale
2. Apply Gaussian denoising
3. Estimate local background with a large blur kernel
4. Compute local contrast using absolute difference
5. Combine contrast mask with Canny edges
6. Clean the mask with morphological close/open operations
7. Extract contours and filter by area and contrast
8. Compute algorithm features: aspect ratio, fill ratio, circularity, solidity, and edge distance
9. Classify defects by geometry and edge location
10. Score defects with contrast, shape, and size signals
11. Save annotated images and structured reports

## Algorithm Features

Each detected contour is converted into explainable features:

```text
aspect_ratio   elongated regions, useful for scratches
fill_ratio     contour area divided by bounding-box area
circularity    4*pi*area/perimeter^2, useful for spot-like defects
solidity       contour area divided by convex-hull area
edge_distance  normalized distance from the closest image edge
contrast       local intensity difference from the surrounding background
```

These features are written into both CSV and JSON reports, so detection results
can be inspected, tuned, and discussed quantitatively.

## Build

Requirements:

- C++17 compiler
- CMake 3.16+
- OpenCV 4.x
- Optional: Qt 6.9+ for the QML desktop frontend
- Optional: HALCON SDK for a future industrial backend adapter

```bash
cmake -S . -B build -G Ninja -DOpenCV_DIR=D:/code/sln/3rdparty/opencv/4.12.0/build -DQt6_DIR=C:/Qt/6.9.1/msvc2022_64/lib/cmake/Qt6 -DCMAKE_BUILD_TYPE=Release
cmake --build build -j 8
```

If OpenCV is installed in a custom location, pass `OpenCV_DIR`:

```bash
cmake -S . -B build -DOpenCV_DIR=/path/to/opencv
```

You can also set dependency paths through environment variables before using a
preset:

```powershell
$env:OpenCV_DIR='D:\path\to\opencv'
$env:Qt6_DIR='C:\Qt\6.9.1\msvc2022_64\lib\cmake\Qt6'
cmake --workflow --preset windows-debug
```

`OpenCV_DIR` must point to the directory containing `OpenCVConfig.cmake`. Qt is
optional: if `Qt6_DIR` is missing, the command-line tools still build and the
QML desktop target is skipped.

HALCON is intentionally optional. The public project defaults to OpenCV so the
sample can build on normal developer machines and CI. To experiment with the
HALCON extension boundary after installing the SDK, configure with:

```bash
cmake --preset windows-debug -DCVDI_ENABLE_HALCON=ON
```

The current `HalconVisionBackend` is an adapter placeholder. Real deployment
code should implement that backend against the licensed HALCON SDK while
leaving the CLI, QML workbench, reports, logs, and workplace jobs unchanged.

## VS Code

This repository includes `.vscode` settings for CMake + Ninja. Open the project
folder in VS Code, install the CMake Tools and C/C++ extensions, then use:

```text
CMake preset: windows-debug
Build target: all
Run CTest
Run CPack
Run Workflow
```

The default VS Code preset is `windows-debug`, using the VS2022 x64 MSVC toolchain
with Ninja. It uses `RelWithDebInfo` so it can debug project code while linking
the available OpenCV release binaries. Use `windows-release` when preparing a
package or demo build.

The debug profile `Debug defect_inspector` runs the sample inspection pipeline.
The debug profile `Debug defect_inspector_qml` launches the Qt/QML desktop UI.

## Qt/QML App

Build target:

```bash
cmake --build build --target defect_inspector_qml -j 8
```

Run with Qt and OpenCV DLL paths available:

```powershell
$env:Path='C:\Qt\6.9.1\msvc2022_64\bin;D:\code\sln\3rdparty\opencv\4.12.0\build\x64\vc16\bin;' + $env:Path
.\build\defect_inspector_qml.exe
```

The QML frontend lets you open an image, choose an inspection profile, choose
the OpenCV or HALCON-ready backend, run inspection, view the annotated result,
and see defect count, throughput, defect-type summary, and run history.

## Quick Start

Generate synthetic inspection samples:

```bash
./build/generate_sample samples
```

Run inspection:

```bash
./build/defect_inspector --input samples --output output --debug --recursive --profile balanced
```

Outputs:

```text
output/
  sample_1_annotated.png
  sample_2_annotated.png
  sample_3_annotated.png
  defects.csv
  defects.json
  debug/
    sample_1_01_gray.png
    sample_1_02_denoised.png
    sample_1_03_local_contrast.png
    sample_1_04_raw_mask.png
    sample_1_05_clean_mask.png
```

## CLI

```text
defect_inspector --input <image-or-dir> --output <dir> [options]

Options:
  --input <path>         Input image or directory.
  --output <dir>         Output directory. Default: output
  --profile <name>       sensitive, balanced, or strict. Default: balanced
  --backend <name>       opencv or halcon. Default: opencv
  --min-area <pixels>    Override profile minimum region area.
  --min-contrast <val>   Override profile minimum local contrast.
  --recursive            Recursively scan input directories.
  --debug                Save intermediate images.
  --doctor               Validate workspace files and sample assets.
  --help                 Show help.
```

Environment check:

```bash
./build/defect_inspector --doctor
```

## Test

```bash
ctest --test-dir build --output-on-failure
```

The current smoke test creates a synthetic image with a scratch, spot, and edge
chip, verifies the expected defect classes, and checks CSV/JSON report writing.

## Evaluation

Create annotations in CSV format:

```text
image,type,x,y,w,h
sample_1.png,scratch,79,124,774,64
sample_1.png,spot,443,241,75,59
```

Run:

```bash
./build/evaluate_defects --images samples --annotations evaluation/sample_annotations.csv --iou 0.35
```

Metrics include true positives, false positives, false negatives, precision,
recall, and F1 score.

## CMake Presets

```bash
cmake --preset windows-debug
cmake --build --preset windows-debug
ctest --preset windows-debug
cpack --preset windows-debug
```

Useful framework targets and options:

```bash
cmake --build --preset windows-debug --target cvdi_cli
cmake --build --preset windows-debug --target cvdi_desktop
cmake --preset windows-debug -DCVDI_BUILD_DESKTOP=OFF -DCVDI_BUILD_TESTS=ON
```

The Windows presets target the local Qt/OpenCV paths used by the VS Code
workspace and expect the Visual Studio 2022 x64 kit. `windows-debug` is optimized
for day-to-day CMake Tools use, while `windows-release` is intended for
publishable builds. The GitHub Actions workflow builds with Ubuntu system
packages.

## Example Summary

```text
Summary
  images: 3
  defects: 9
  elapsed_ms: 175
  throughput: 17.14 images/s
  edge_chip: 3
  scratch: 3
  spot: 3
```

## Example Report

CSV columns:

```text
image,width,height,defect_id,type,x,y,w,h,centroid_x,centroid_y,area,contrast,aspect_ratio,fill_ratio,circularity,solidity,edge_distance,score
```

JSON structure:

```json
{
  "images": [
    {
      "image": "samples/sample_1.png",
      "width": 960,
      "height": 540,
      "defect_count": 3,
      "defects": [
        {
          "id": 1,
          "type": "scratch",
          "bbox": {"x": 80, "y": 128, "w": 770, "h": 56},
          "score": 0.82
        }
      ]
    }
  ]
}
```

## Project Structure

```text
cv-inspect/
  CMakeLists.txt
  CMakePresets.json
  include/cvdi/
    Algorithm/DefectFeatures.hpp
    DefectInspector.hpp
    HalconBackend.hpp
    ReportWriter.hpp
    VisionBackend.hpp
  src/
    core/
      Algorithm/DefectFeatures.cpp
      DefectInspector.cpp
      HalconVisionBackend.cpp
      OpenCvVisionBackend.cpp
      Profile.cpp
      ReportWriter.cpp
  apps/
    cli/
      defect_inspector_main.cpp
      generate_sample.cpp
      evaluate_defects.cpp
      run_inspection_job.cpp
    desktop/
      InspectionController.cpp
      InspectionController.hpp
      main.cpp
      qml/
        Main.qml
        Components/
  evaluation/
    sample_annotations.csv
  workplace/
    config/
    jobs/
    scripts/
    reports/
    artifacts/
  tests/
    test_defect_inspector.cpp
  docs/
    architecture.md
    error_handling.md
    release.md
    images/
    resume.md
```

## Notes

This project intentionally uses explainable classic computer vision techniques
instead of a deep learning model. That makes the detection behavior easier to
debug, tune, and discuss in interviews. A future extension could add an ONNX
classifier for defect type refinement after contour proposals are generated.
