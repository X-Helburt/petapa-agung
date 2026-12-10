param(
	[Parameter(Mandatory = $true, Position = 0)]
	[string]$Path
)

$ErrorActionPreference = 'Stop'
$workspace = (Resolve-Path (Join-Path $PSScriptRoot '..')).Path
$source = Resolve-Path -LiteralPath (Join-Path $workspace $Path)
if ($source.Count -ne 1 -or -not $source.Path.StartsWith($workspace + '\', [StringComparison]::OrdinalIgnoreCase)) {
	throw 'Path must name one file inside this project.'
}

$extensionRoot = Join-Path $HOME '.vscode\extensions'
$extension = Get-ChildItem -LiteralPath $extensionRoot -Directory -Filter 'ms-vscode.cpptools-*' -ErrorAction SilentlyContinue |
	Where-Object { Test-Path (Join-Path $_.FullName 'LLVM\bin\clang-tidy.exe') } |
	Sort-Object Name -Descending |
	Select-Object -First 1
if (-not $extension) {
	throw 'Could not find clang-tidy bundled with the Microsoft C/C++ VS Code extension.'
}

$rootForward = $workspace.Replace('\', '/')
$sdkInclude = Join-Path $workspace 'Jenova\Packages\GodotSDK-4.7.0'
$jenovaInclude = Join-Path $workspace 'Jenova\JenovaSDK'
$sdkHeader = Join-Path $jenovaInclude 'JenovaSDK.h'
$clangTidy = Join-Path $extension.FullName 'LLVM\bin\clang-tidy.exe'
$compilerArgs = @(
	'-std=c++20',
	'-x', 'c++',
	"-I$rootForward",
	"-isystem$($jenovaInclude.Replace('\', '/'))",
	"-isystem$($sdkInclude.Replace('\', '/'))",
	'-include', $sdkHeader,
	'-DTYPED_METHOD_BIND',
	'-DHOT_RELOAD_ENABLED',
	'-D_WINDLL'
)

& $clangTidy '--quiet' $source.Path '--' @compilerArgs
exit $LASTEXITCODE
