# Git Workflow

This project is managed as a small production-style C++ workspace: source,
configuration, scripts, docs, and sample assets are versioned; local build
outputs and generated reports are ignored.

## Repository Scope

Tracked:

- `src/core/` for library implementation, `include/cvdi/` for public headers
- `apps/cli/` for command-line entry points and job runners
- `apps/desktop/qml/` for the Qt Quick desktop UI
- `cmake/`, `CMakeLists.txt`, `CMakePresets.json`
- `.vscode/` task, launch, and settings templates
- `workplace/` job/config templates and `.gitkeep` placeholders
- `docs/`, `README.md`, `LICENSE`

Ignored:

- `build*/`, `out/`, `output*/`, `deploy/`, `dist/`
- generated binaries and debug files
- `workplace/artifacts/*` and `workplace/reports/*`

## Branch Model

- `main`: stable resume/demo branch.
- `feature/<name>`: UI, algorithm, or tooling changes.
- `fix/<name>`: bug fixes.
- `docs/<name>`: documentation-only changes.

## Commit Style

Use concise, outcome-oriented messages:

- `feat: add defect scoring profile`
- `ui: refine inspection dashboard`
- `tool: add batch evaluation job runner`
- `docs: add release checklist`

## Release Checklist

Before tagging or publishing:

1. Configure with `cmake --preset windows-debug`.
2. Build with `cmake --build --preset windows-debug`.
3. Run the sample generation and evaluation scripts from `workplace/scripts`.
4. Run the QML app and verify the dashboard loads.
5. Update `docs/release_notes.md` and `docs/resume_pitch.md`.
