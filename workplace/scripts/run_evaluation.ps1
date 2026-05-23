param(
    [double]$Iou = 0.35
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
    New-Item -ItemType Directory -Force workplace\reports | Out-Null
    & (Join-Path $buildDir "evaluate_defects.exe") --images samples --annotations evaluation\sample_annotations.csv --iou $Iou |
        Tee-Object -FilePath workplace\reports\sample_evaluation.txt
}
finally {
    Pop-Location
}
