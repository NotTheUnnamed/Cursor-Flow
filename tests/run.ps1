param([string]$Windhawk = "$env:ProgramFiles\Windhawk")

$ErrorActionPreference = 'Stop'
$compiler = Join-Path $Windhawk 'Compiler'
$flags = Get-Content -LiteralPath "$compiler\compile_flags.txt"
$source = Join-Path $PSScriptRoot '..\cursor-flow.wh.cpp'
$options = (Select-String -LiteralPath $source -Pattern '^// @compilerOptions (.+)$').Matches
$libraries = $options.Groups[1].Value -split '\s+'

Push-Location -LiteralPath $PSScriptRoot
try {
    foreach ($suite in 'motion', 'windows') {
        $output = Join-Path $PSScriptRoot "$suite.exe"
        & "$compiler\bin\clang++.exe" @flags -O2 -static "$suite.cpp" @libraries -o $output
        if ($LASTEXITCODE) { throw "Failed to build $suite tests" }
        & $output
        if ($LASTEXITCODE) { throw "$suite tests failed" }
    }
} finally {
    Pop-Location
}
