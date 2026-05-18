# Release Guide

## Local Build

```powershell
cmake --preset windows-qt-opencv
cmake --build --preset windows-qt-opencv
ctest --preset windows-qt-opencv
```

## Qt Runtime Deployment

```powershell
cmake --build build_vscode --target deploy_defect_inspector_qml
```

The deploy target runs `windeployqt` with the project QML directory.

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
