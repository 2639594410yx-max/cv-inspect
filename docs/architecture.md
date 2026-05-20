# Architecture

`cv-inspect` is split into four small layers:

```text
cvdi_core
  DefectInspector          image pipeline orchestration
  Profile                  built-in inspection profiles shared by CLI and QML
  Algorithm/DefectFeatures contour feature extraction and scoring
  ReportWriter             CSV/JSON reporting
  Logger                   console/file logging for job runners
  evaluate_defects         offline metric evaluation

defect_inspector
  CLI batch runner for samples, reports, and automation

run_inspection_job
  configuration-driven workplace job runner

defect_inspector_qml
  Qt/QML desktop workbench
  InspectionController     C++ ViewModel exposed to QML

apps/desktop/qml/Components
  AppTheme          shared color and workbench tokens
  WorkbenchHeader   reusable top command/status bar
  EmptyState        polished no-data and waiting states
  AppPanel, MetricTile, RailItem, PrimaryButton, DefectCard
```

The core library has no Qt dependency. The Qt app depends on the core library
and exposes inspection state through `InspectionController`.

## Runtime Flow

```text
QML button
  -> InspectionController::inspect()
  -> QtConcurrent background job
  -> Profile::profileByName()
  -> DefectInspector::inspectFile()
  -> buildDefectMask()
  -> extractDefects()
  -> Algorithm/DefectFeatures
  -> ReportWriter
  -> QML result cards and annotated preview
```

The QML workbench keeps image analysis off the UI thread. `InspectionController`
starts a `QtConcurrent` job, tracks it with `QFutureWatcher`, and applies the
finished result back on the GUI thread so large images do not freeze controls.

## Evaluation Flow

```text
annotations.csv
  -> evaluate_defects
  -> DefectInspector
  -> IoU/type matching
  -> precision / recall / F1
```

## Workplace Flow

```text
workplace/jobs/*.json
  -> run_inspection_job
  -> cvdi_core
  -> workplace/artifacts
  -> workplace/reports/run_inspection_job.log
```

## Logging

`Logger` is a small shared runtime component used by CLI and workplace runners.
It supports level filtering, millisecond timestamps, component tags, console
and file sinks, thread-safe writes, per-line flushing, and size-based single-file
rotation (`app.log` -> `app.log.1`). This keeps long batch inspections
diagnosable without adding a third-party dependency to the sample project.

## QML Design System

```text
AppTheme
  -> Main.qml
  -> WorkbenchHeader / EmptyState / cards / pipeline steps
```

The desktop UI uses a small component system instead of page-local styling.
`Main.qml` owns layout composition, while component files own visual behavior
for panels, buttons, status pills, empty states, and repeated result rows.

## Why This Shape

- The algorithm layer is testable without launching a GUI.
- The CLI and QML app share the same inspection core.
- Built-in profiles live in one core module, so desktop and batch runs use identical thresholds.
- Long-running inspections execute in the background while QML stays responsive.
- QML stays focused on layout composition instead of duplicated styling.
- Reports contain explainable features that can be discussed in interviews.
