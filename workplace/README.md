# cv-inspect Workplace

This folder keeps local demo jobs, runtime profiles, scripts, generated reports,
and temporary artifacts separate from source code.

```text
workplace/
  config/       runtime profiles and local settings
  jobs/         reproducible demo/evaluation tasks
  scripts/      PowerShell entry points for common workflows
  datasets/     notes for local datasets
  reports/      generated evaluation outputs
  artifacts/    generated screenshots, annotated images, packages
```

Generated files under `reports/` and `artifacts/` are ignored by git except for
the `.gitkeep` placeholders.

## Job Runner

The `run_inspection_job` executable reads JSON job files from `workplace/jobs`.

```powershell
.\build\vs2022-windows-debug\run_inspection_job.exe --job workplace\jobs\sample_inspection.json
```

This keeps demos reproducible and avoids hard-coded command lines.

Common logging fields:

```json
{
  "log_file": "workplace/reports/run_inspection_job.log",
  "log_level": "info",
  "log_max_bytes": 1048576,
  "log_console": true
}
```

`log_level` accepts `debug`, `info`, `warning`, and `error`. When the log file
reaches `log_max_bytes`, the runner rotates it to `<name>.log.1` and starts a
fresh file.

Job runs also write a machine-readable manifest. Set `manifest_file` to control
the path:

```json
{
  "manifest_file": "workplace/artifacts/sample_inspection/manifest.json"
}
```

The manifest records project version, git SHA, input/output paths, profile,
image count, defect count, and elapsed milliseconds.
