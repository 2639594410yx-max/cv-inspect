# QML Component System

This directory contains reusable desktop workbench components. Page files should
compose these components instead of duplicating visual styling inline.

## Layers

- `AppTheme.qml`: shared color and spacing tokens.
- `WorkbenchHeader.qml`, `WorkspaceRail.qml`: application shell.
- `AppPanel.qml`, `PreviewFrame.qml`: major content containers.
- `PrimaryButton.qml`, `StatusPill.qml`, `SegmentSelector.qml`: controls and status atoms.
- `MetricTile.qml`, `InsightBanner.qml`, `InspectionLens.qml`, `StageStep.qml`, `HistoryList.qml`, `DefectCard.qml`: inspection-specific repeated content.
- `EmptyState.qml`, `BusyOverlay.qml`: operational states.

## Style Rules

- Keep panels at 8px radius and use borders instead of heavy shadows.
- Keep action controls in the header and operational details inside panels.
- Prefer theme colors from `AppTheme.qml`; do not hard-code new palettes in pages.
- Put repeated row/card styling in a component before adding another delegate.
