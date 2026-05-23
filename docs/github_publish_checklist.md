# GitHub Publish Checklist

## Before First Commit

- Confirm `build*`, `output*`, `deploy`, and `dist` are not tracked.
- Run `cmake --preset windows-debug`.
- Run `cmake --build --preset windows-debug`.
- Run `ctest --preset windows-debug`.
- Run sample inspection and evaluation.
- Add screenshots into `docs/images/`.

## Suggested First Commit

```powershell
git init
git add .
git status
git commit -m "Initial cv-inspect project"
```

## Suggested GitHub Description

```text
C++17/OpenCV industrial defect inspection toolkit with Qt 6/QML UI, explainable contour features, CSV/JSON reports, tests, CI, and evaluation metrics.
```

## Suggested Topics

```text
cpp opencv qt qml computer-vision industrial-vision defect-detection cmake ninja
```
