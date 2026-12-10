@echo off
setlocal
set "JENOVA_COMPILER_BIN=%~dp0Jenova\Packages\JenovaMinGWCompiler-14.2.0-LLVM\bin"
set "COMPILER_PATH=%JENOVA_COMPILER_BIN%"
set "PATH=%JENOVA_COMPILER_BIN%;%PATH%"
"%~dp0..\..\godot.exe" --editor --path "%~dp0"
endlocal
