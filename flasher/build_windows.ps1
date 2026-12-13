param([string]$Version = '0.1.0-beta.1')
$ErrorActionPreference = 'Stop'
$projectRoot = Split-Path -Parent $PSScriptRoot
$output = Join-Path $projectRoot 'build\release'
$pyinstallerWork = Join-Path $projectRoot 'build\pyinstaller'
$image = Join-Path $projectRoot 'artifacts\next-trial-unverified.bin'
$app = Join-Path $PSScriptRoot 'app.py'

& python $app --self-test
if ($LASTEXITCODE -ne 0) { throw "Firmware self-test failed: $LASTEXITCODE" }

& python -m PyInstaller --noconfirm --clean --onefile --windowed `
    --name 'FixMY-Port-Flasher' `
    --paths $projectRoot `
    --add-data "${image};." `
    --distpath $output `
    --workpath $pyinstallerWork `
    --specpath $pyinstallerWork `
    $app
if ($LASTEXITCODE -ne 0) { throw "Windows flasher build failed: $LASTEXITCODE" }

$exe = Join-Path $output 'FixMY-Port-Flasher.exe'
$process = Start-Process -FilePath $exe -ArgumentList '--self-test' `
    -Wait -PassThru -WindowStyle Hidden
if ($process.ExitCode -ne 0) { throw "Packaged flasher self-test failed: $($process.ExitCode)" }

Write-Output "Windows flasher ${Version}: $exe"
Get-FileHash -Algorithm SHA256 -LiteralPath $exe | Select-Object Path, Hash
