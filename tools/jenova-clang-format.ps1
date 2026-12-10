param(
	[Parameter(Mandatory = $true, Position = 0)]
	[string]$Path,
	[switch]$Write
)

$ErrorActionPreference = 'Stop'
$workspace = (Resolve-Path (Join-Path $PSScriptRoot '..')).Path
$source = Resolve-Path -LiteralPath (Join-Path $workspace $Path)
if ($source.Count -ne 1 -or -not $source.Path.StartsWith($workspace + '\', [StringComparison]::OrdinalIgnoreCase)) {
	throw 'Path must name one file inside this project.'
}

$extensionRoot = Join-Path $HOME '.vscode\extensions'
$extension = Get-ChildItem -LiteralPath $extensionRoot -Directory -Filter 'ms-vscode.cpptools-*' -ErrorAction SilentlyContinue |
	Where-Object { Test-Path (Join-Path $_.FullName 'LLVM\bin\clang-format.exe') } |
	Sort-Object Name -Descending |
	Select-Object -First 1
if (-not $extension) {
	throw 'Could not find clang-format bundled with the Microsoft C/C++ VS Code extension.'
}

$clangFormat = Join-Path $extension.FullName 'LLVM\bin\clang-format.exe'
if ($Write) {
	& $clangFormat '--style=file' '-i' $source.Path
} else {
	& $clangFormat '--style=file' '--dry-run' '--Werror' $source.Path
}
exit $LASTEXITCODE
