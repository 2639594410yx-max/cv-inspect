param(
    [string]$Profile = "balanced"
)

$ErrorActionPreference = "Stop"
$root = (Resolve-Path "$PSScriptRoot\..\..").Path
$buildDir = Join-Path $root "build\vs2022-windows-debug"
$opencvBin = "D:\code\sln\3rdparty\opencv\4.12.0\build\x64\vc16\bin"
$env:Path = "$opencvBin;$env:Path"

Push-Location $root
try {
    cmake --preset windows-debug
    cmake --build --preset windows-debug --target cvdi_cli
    & (Join-Path $buildDir "generate_sample.exe") samples
    if ($Profile -eq "balanced") {
        & (Join-Path $buildDir "run_inspection_job.exe") --job workplace\jobs\sample_inspection.json
    } else {
        & (Join-Path $buildDir "defect_inspector.exe") --input samples --output workplace\artifacts\sample_inspection --debug --recursive --profile $Profile
    }
}
finally {
    Pop-Location
}
