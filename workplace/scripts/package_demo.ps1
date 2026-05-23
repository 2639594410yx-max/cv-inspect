param(
    [ValidateSet("windows-debug", "windows-release")]
    [string]$Preset = "windows-release",
    [string]$QtBin = "C:\Qt\6.9.1\msvc2022_64\bin",
    [string]$OpenCvBin = "D:\code\sln\3rdparty\opencv\4.12.0\build\x64\vc16\bin"
)

$ErrorActionPreference = "Stop"
$root = (Resolve-Path "$PSScriptRoot\..\..").Path
$buildDir = Join-Path $root "build\vs2022-$Preset"
$distDir = Join-Path $root "dist"
$stageName = "cv-inspect-$Preset-demo"
$stageDir = Join-Path $distDir $stageName
$zipPath = Join-Path $distDir "$stageName.zip"
$windeployqt = Join-Path $QtBin "windeployqt.exe"

function Import-VsBuildEnvironment {
    if (Get-Command cl.exe -ErrorAction SilentlyContinue) {
        return
    }

    $vswhere = Join-Path ${env:ProgramFiles(x86)} "Microsoft Visual Studio\Installer\vswhere.exe"
    if (-not (Test-Path $vswhere)) {
        throw "cl.exe not found. Install Visual Studio Build Tools or run this script from a VS Developer PowerShell."
    }

    $vcvars = & $vswhere -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -find "VC\Auxiliary\Build\vcvars64.bat" | Select-Object -First 1
    if (-not $vcvars) {
        throw "vcvars64.bat not found. Install the MSVC x64 build tools."
    }

    $envFile = [System.IO.Path]::GetTempFileName()
    try {
        cmd.exe /s /c "`"$vcvars`" >nul && set > `"$envFile`""
        if ($LASTEXITCODE -ne 0) {
            throw "Failed to load the MSVC x64 build environment."
        }
        Get-Content -LiteralPath $envFile | ForEach-Object {
            if ($_ -match "^([^=]+)=(.*)$") {
                [Environment]::SetEnvironmentVariable($Matches[1], $Matches[2], "Process")
            }
        }
    }
    finally {
        Remove-Item -LiteralPath $envFile -Force -ErrorAction SilentlyContinue
    }
}

function Invoke-Checked {
    param(
        [Parameter(Mandatory = $true)]
        [string]$FilePath,
        [Parameter(Mandatory = $true)]
        [string[]]$Arguments
    )

    & $FilePath @Arguments
    if ($LASTEXITCODE -ne 0) {
        throw "$FilePath $($Arguments -join ' ') failed with exit code $LASTEXITCODE"
    }
}

if (-not (Test-Path $windeployqt)) {
    throw "windeployqt not found: $windeployqt"
}

Import-VsBuildEnvironment
$env:Path = "$QtBin;$OpenCvBin;$env:Path"

Push-Location $root
try {
    Invoke-Checked "cmake" @("--preset", $Preset)
    Invoke-Checked "cmake" @("--build", "--preset", $Preset, "--target", "cvdi_cli", "cvdi_desktop", "cvdi_tests")
    Invoke-Checked "ctest" @("--preset", $Preset, "--output-on-failure")

    New-Item -ItemType Directory -Force $distDir | Out-Null
    if (Test-Path $stageDir) {
        Remove-Item -LiteralPath $stageDir -Recurse -Force
    }
    if (Test-Path $zipPath) {
        Remove-Item -LiteralPath $zipPath -Force
    }
    New-Item -ItemType Directory -Force $stageDir | Out-Null

    foreach ($exe in @(
        "defect_inspector.exe",
        "defect_inspector_qml.exe",
        "evaluate_defects.exe",
        "generate_sample.exe",
        "run_inspection_job.exe"
    )) {
        Copy-Item -LiteralPath (Join-Path $buildDir $exe) -Destination $stageDir -Force
    }

    foreach ($dir in @("docs", "evaluation", "samples")) {
        Copy-Item -LiteralPath (Join-Path $root $dir) -Destination $stageDir -Recurse -Force
    }
    Copy-Item -LiteralPath (Join-Path $root "README.md") -Destination $stageDir -Force
    Copy-Item -LiteralPath (Join-Path $root "LICENSE") -Destination $stageDir -Force

    Invoke-Checked $windeployqt @("--qmldir", (Join-Path $root "apps\desktop\qml"), (Join-Path $stageDir "defect_inspector_qml.exe"))

    if (Test-Path $OpenCvBin) {
        $opencvDlls = [System.Collections.Generic.HashSet[string]]::new([System.StringComparer]::OrdinalIgnoreCase)
        $dumpbin = Get-Command dumpbin.exe -ErrorAction SilentlyContinue
        if ($dumpbin) {
            foreach ($exe in @("defect_inspector.exe", "defect_inspector_qml.exe", "evaluate_defects.exe", "run_inspection_job.exe")) {
                & $dumpbin.Source /dependents (Join-Path $stageDir $exe) 2>$null |
                    Select-String -Pattern "opencv\S+\.dll" |
                    ForEach-Object { [void]$opencvDlls.Add($_.Matches[0].Value) }
            }
        }

        if ($opencvDlls.Count -gt 0) {
            foreach ($dllName in $opencvDlls) {
                Copy-Item -LiteralPath (Join-Path $OpenCvBin $dllName) -Destination $stageDir -Force
            }
            Get-ChildItem -LiteralPath $OpenCvBin -Filter "opencv_videoio_ffmpeg*.dll" |
                Copy-Item -Destination $stageDir -Force
        }
        else {
            Get-ChildItem -LiteralPath $OpenCvBin -Filter "opencv*.dll" |
                Copy-Item -Destination $stageDir -Force
        }
    }

    @(
        "# cv-inspect demo package",
        "",
        "Run the desktop demo:",
        "",
        '```powershell',
        ".\run_desktop_demo.ps1",
        '```',
        "",
        "Run the CLI doctor:",
        "",
        '```powershell',
        ".\defect_inspector.exe --doctor",
        '```',
        "",
        "Run sample inspection:",
        "",
        '```powershell',
        ".\generate_sample.exe samples",
        ".\defect_inspector.exe --input samples --output output_demo --debug --recursive --profile balanced",
        '```'
    ) | Set-Content -LiteralPath (Join-Path $stageDir "README_DEMO.md") -Encoding UTF8

    @("@echo off", 'start "" "%~dp0defect_inspector_qml.exe" --demo') |
        Set-Content -LiteralPath (Join-Path $stageDir "run_desktop_demo.bat") -Encoding ASCII

    "Start-Process -FilePath (Join-Path `$PSScriptRoot 'defect_inspector_qml.exe') -ArgumentList '--demo'" |
        Set-Content -LiteralPath (Join-Path $stageDir "run_desktop_demo.ps1") -Encoding ASCII

    Compress-Archive -LiteralPath $stageDir -DestinationPath $zipPath -Force
    Write-Host "Demo package written: $zipPath"
}
finally {
    Pop-Location
}
