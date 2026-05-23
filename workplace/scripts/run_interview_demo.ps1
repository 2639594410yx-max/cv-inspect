$ErrorActionPreference = "Stop"
$root = (Resolve-Path "$PSScriptRoot\..\..").Path

Push-Location $root
try {
    Write-Host "== cv-inspect interview demo =="
    Write-Host "Building CLI and desktop targets..."
    cmake --preset windows-debug
    cmake --build --preset windows-debug --target cvdi_cli cvdi_desktop

    Write-Host "`nRunning sample inspection..."
    & "$PSScriptRoot\run_sample.ps1"

    Write-Host "`nRunning evaluation..."
    & "$PSScriptRoot\run_evaluation.ps1"

    Write-Host "`nDemo artifacts:"
    Write-Host "  workplace\artifacts\sample_inspection"
    Write-Host "  workplace\reports\sample_evaluation.txt"
    Write-Host "`nDesktop UI:"
    Write-Host "  build\vs2022-windows-debug\defect_inspector_qml.exe --demo"
}
finally {
    Pop-Location
}
