param(
    [string]$Profile = "balanced"
)

$ErrorActionPreference = "Stop"
$root = Resolve-Path "$PSScriptRoot\..\.."
$opencvBin = "D:\code\sln\3rdparty\opencv\4.12.0\Windows\bin\release"
$env:Path = "$opencvBin;$env:Path"

Push-Location $root
try {
    cmake --build --preset windows-qt-opencv
    .\build_vscode\generate_sample.exe samples
    if ($Profile -eq "balanced") {
        .\build_vscode\run_inspection_job.exe --job workplace\jobs\sample_inspection.json
    } else {
        .\build_vscode\defect_inspector.exe --input samples --output workplace\artifacts\sample_inspection --debug --recursive --profile $Profile
    }
}
finally {
    Pop-Location
}
