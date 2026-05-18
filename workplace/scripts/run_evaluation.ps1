param(
    [double]$Iou = 0.35
)

$ErrorActionPreference = "Stop"
$root = Resolve-Path "$PSScriptRoot\..\.."
$opencvBin = "D:\code\sln\3rdparty\opencv\4.12.0\Windows\bin\release"
$env:Path = "$opencvBin;$env:Path"

Push-Location $root
try {
    cmake --build --preset windows-qt-opencv
    New-Item -ItemType Directory -Force workplace\reports | Out-Null
    .\build_vscode\evaluate_defects.exe --images samples --annotations evaluation\sample_annotations.csv --iou $Iou |
        Tee-Object -FilePath workplace\reports\sample_evaluation.txt
}
finally {
    Pop-Location
}
