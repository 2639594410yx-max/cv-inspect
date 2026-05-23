# Interview Demo Walkthrough

This is the shortest path for a live interview demo. It shows that the project
has a real build, a CLI pipeline, evaluation metrics, and a desktop UI.

## 30-Second Pitch

`cv-inspect` is a C++17/OpenCV industrial inspection toolkit. It detects
scratches, spots, and edge chips with an explainable classical vision pipeline,
then exports annotated images plus CSV/JSON reports. The same core library is
used by CLI tools, evaluation jobs, and the Qt/QML desktop workbench.

## Run The Demo

From a VS2022 x64 developer shell:

```powershell
.\workplace\scripts\run_interview_demo.ps1
```

Manual steps:

```powershell
cmake --preset windows-debug
cmake --build --preset windows-debug --target cvdi_cli cvdi_desktop
.\workplace\scripts\run_sample.ps1
.\workplace\scripts\run_evaluation.ps1
.\build\vs2022-windows-debug\defect_inspector_qml.exe --demo
```

## What To Show

1. Open [README.md](../README.md) and point out the pipeline and project structure.
2. Open [src/core/DefectInspector.cpp](../src/core/DefectInspector.cpp) and explain the facade around the vision backend.
3. Open [src/core/OpenCvVisionBackend.cpp](../src/core/OpenCvVisionBackend.cpp) and explain segmentation, morphology, and contour features.
4. Show `workplace/artifacts/sample_inspection` for annotated images and debug stages.
5. Show `workplace/reports/sample_evaluation.txt` for precision, recall, and F1.
6. Launch the QML app with `--demo` and show profile/backend selection, annotated preview, metrics, and run history.

## Talking Points

- The core library is UI-independent, so CLI, tests, workplace jobs, and QML reuse identical logic.
- Detection is explainable: each contour has geometry, contrast, edge distance, and score signals.
- Profiles tune false-positive behavior without changing code.
- Evaluation uses type + IoU matching, which is closer to real inspection validation than only counting detections.
- HALCON is isolated behind a backend interface, so licensed industrial deployment can be added without rewriting the UI or reports.

## Good Interview Answers

**Why classical vision instead of deep learning?**

This version targets limited-data industrial cases where predictable runtime,
auditable thresholds, and explainable features matter. A learned ONNX classifier
could be added after contour proposal generation.

**How would you improve it for production?**

Collect a real labeled dataset, calibrate profiles per product type, add camera
input and deployment packaging, and track false positives/false negatives by
defect class over time.
