# Interview Guide

## One-Minute Explanation

This is a C++17/OpenCV industrial defect inspection toolkit. It detects scratches,
spots, and edge chips using an explainable image-processing pipeline, then
reports defect type, location, score, and geometric features through CLI reports
and a Qt 6/QML desktop workbench.

## Key Technical Points

- Local background subtraction handles uneven illumination.
- Morphological close/open operations connect broken defect regions and remove noise.
- Contour features make the result explainable:
  - aspect ratio for scratches
  - circularity for spots
  - edge distance for chips
  - solidity and fill ratio for shape quality
  - local contrast for defect strength
- CLI and QML app share the same `cvdi_core` library.
- Offline evaluator matches predictions to annotations by type and IoU.

## Likely Questions

### Why not use deep learning?

This project focuses on explainable classical vision. For many industrial tasks,
rule-based inspection is still useful when data is limited, thresholds must be
auditable, or runtime must be predictable. A learned ONNX classifier could be
added after contour proposal generation.

### How do you reduce false positives?

By filtering on area, local contrast, geometric features, and detection profiles.
The strict profile raises thresholds, while the sensitive profile catches smaller
defects.

### How do you evaluate quality?

The evaluation tool reads CSV annotations and matches predicted boxes by defect
type and IoU, then reports precision, recall, and F1.
