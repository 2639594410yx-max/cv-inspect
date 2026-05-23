# Release Guide

## Local Build

```powershell
cmake --preset windows-debug
cmake --build --preset windows-debug
ctest --preset windows-debug
```

## Qt Runtime Deployment

```powershell
cmake --build --preset windows-debug --target deploy_defect_inspector_qml
```

The deploy target runs `windeployqt` with the project QML directory.

## Portable Demo Package

For interview demos, build a self-contained Windows ZIP that includes the QML
app, CLI tools, Qt runtime files, OpenCV runtime files, samples, evaluation
data, screenshots, and a one-click desktop launcher:

```powershell
.\workplace\scripts\package_demo.ps1 -Preset windows-release
```

The script can run from a normal PowerShell session: it loads the MSVC x64
environment through `vswhere`, builds the application and tests, runs CTest,
deploys Qt with `windeployqt`, and fails immediately on any tool error.
Use `-QtBin` or `-OpenCvBin` if local dependencies live outside the default
paths.

Output:

```text
dist/cv-inspect-windows-release-demo.zip
```

## Demo Checklist

1. Generate sample images.
2. Run `defect_inspector` with `--profile balanced`.
3. Run `evaluate_defects` against `evaluation/sample_annotations.csv`.
4. Launch `defect_inspector_qml`.
5. Capture screenshots into `docs/images/`.

## GitHub Release Assets

Recommended assets:

- Source zip from GitHub release
- Windows Qt deployment folder
- Annotated result screenshot
- Evaluation metric output
