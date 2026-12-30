# Windows CI runs this on an isolated runner after creating the installer.
$ErrorActionPreference = 'Stop'
$ProgressPreference = 'SilentlyContinue'
Set-Location "$PSScriptRoot\.."
$installer = (Get-Item 'dist\MaydayDesktopPet-2.0.0-Windows-x64-Setup.exe').FullName
$dest = Join-Path $env:RUNNER_TEMP 'Mayday 测试安装'
$test = (Get-Item 'build\WindowsCheck.exe').FullName

function Invoke-SetupProgram([string]$Path, [string[]]$Options) {
    $process = Start-Process -FilePath $Path -ArgumentList $Options -PassThru
    if (-not $process.WaitForExit(120000)) { throw 'Setup timeout' }
    if ($process.ExitCode -ne 0) { throw "Setup returned $($process.ExitCode)" }
}

if (Test-Path $dest) { throw 'The clean install folder is not empty' }
$flags = @('/VERYSILENT', '/SUPPRESSMSGBOXES', '/NORESTART')
Invoke-SetupProgram $installer ($flags + @(('/DIR="' + $dest + '"')))
$program = Join-Path $dest 'Mayday.exe'
if ((Get-Item $program).VersionInfo.FileVersion -ne '2.0.0.0') { throw 'Wrong installed version' }
foreach ($item in Get-ChildItem build\media -File -Recurse) {
    $path = Join-Path $dest ([IO.Path]::GetRelativePath((Resolve-Path 'build').Path, $item.FullName))
    if ((Get-FileHash $path).Hash -ne (Get-FileHash $item.FullName).Hash) { throw "Media mismatch $path" }
}
if ((Get-FileHash $program).Hash -ne (Get-FileHash 'build\Mayday.exe').Hash) { throw 'Executable mismatch' }
if ((Get-ChildItem (Join-Path $dest media) -Recurse -File).Count -ne 116) { throw 'Extra installed resources' }

# Verify rendering, real windows, a click and a second pet against the installed media.
Push-Location $dest
try {
    & $test
    if ($LASTEXITCODE -ne 0) { throw "Window checks failed with $LASTEXITCODE" }
} finally { Pop-Location }

Add-Type @'
using System;
using System.Runtime.InteropServices;
public static class DesktopPetCheck {
  [DllImport("user32.dll", CharSet=CharSet.Unicode)]
  public static extern IntPtr FindWindow(string cls, string name);
  [DllImport("user32.dll")]
  public static extern bool PostMessage(IntPtr hwnd, uint msg, IntPtr w, IntPtr l);
  [DllImport("user32.dll")]
  public static extern uint GetWindowThreadProcessId(IntPtr hwnd, out uint pid);
}
'@
$app = Start-Process -FilePath $program -PassThru
$hostWindow = [IntPtr]::Zero
for ($attempt=0; $attempt -lt 60; $attempt++) {
    Start-Sleep -Milliseconds 250
    if ($app.HasExited) { throw "Application exited with $($app.ExitCode)" }
    $hostWindow = [DesktopPetCheck]::FindWindow('Mayday.Desktop.Main', 'Mayday.Desktop.Host')
    if ($hostWindow -ne [IntPtr]::Zero) { break }
}
if ($hostWindow -eq [IntPtr]::Zero) { throw 'No menu host' }
[uint32]$owner = 0
[void][DesktopPetCheck]::GetWindowThreadProcessId($hostWindow, [ref]$owner)
if ($owner -ne $app.Id) { throw 'Wrong application window' }
Start-Sleep -Seconds 2
if ($app.HasExited) { throw 'App startup failure' }
[void][DesktopPetCheck]::PostMessage($hostWindow, 0x10, [IntPtr]::Zero, [IntPtr]::Zero)
if (-not $app.WaitForExit(15000) -or $app.ExitCode -ne 0) { throw 'Application shutdown failure' }
Invoke-SetupProgram (Join-Path $dest 'unins000.exe') $flags
if ((Test-Path $program) -or (Test-Path (Join-Path $dest 'media'))) { throw 'Incomplete uninstall' }
Write-Output 'Installed, rendered, launched and removed the Windows x64 build.'
