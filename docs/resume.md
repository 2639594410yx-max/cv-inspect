# Resume Notes

## Project Title

C++/OpenCV Industrial Defect Detection Toolkit

## Resume Bullets

- Built a C++17/OpenCV defect inspection tool for detecting scratches, stains,
  edge chips, and abnormal regions using preprocessing, local contrast analysis,
  morphology, contour extraction, and connected-component style filtering.
- Designed a modular CMake-based CLI pipeline with batch image processing,
  debug visualization, annotated output images, and JSON/CSV defect reports.
- Implemented an explainable defect feature layer with aspect ratio, fill ratio,
  circularity, solidity, edge distance, local contrast, and multi-signal scoring.
- Added CTest smoke coverage with synthetic defect images and reported
  throughput plus defect-type summaries for reproducible demos.
- Built an offline evaluation tool that matches predictions against CSV
  annotations by IoU and reports precision, recall, and F1 score.

## Interview Talking Points

- Why local background subtraction is useful for uneven illumination.
- How morphological close/open operations reduce fragmented noise.
- How contour area, aspect ratio, and edge location can separate scratches,
  spots, and edge chips.
- Why circularity, solidity, and fill ratio make defect scoring more explainable.
- How `--min-area` and `--min-contrast` control false positives.
- How the pipeline could be extended with an ONNX classifier or a calibrated
  inspection threshold per product type.

## Possible Extensions

- Add unit tests for geometry classification and report generation.
- Add Precision/Recall evaluation on a labeled sample dataset.
- Add ONNX Runtime inference for learned defect classification.
- Add a small Qt or web UI for production-style inspection review.
- Add GitHub Actions CI after the repository is pushed.
