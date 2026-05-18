# Error Handling

The tools use simple process exit codes:

```text
0  success
1  invalid input, runtime failure, missing file, or processing error
```

Workplace job runners write logs to:

```text
workplace/reports/run_inspection_job.log
```

Common failure cases:

- job JSON file is missing
- input image directory does not exist
- OpenCV cannot read an image
- report output path cannot be created

The current JSON job parser is intentionally small and supports flat string,
number, and boolean fields. It is suitable for the checked-in workplace jobs.
