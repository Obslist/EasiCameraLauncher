@echo off
setlocal
set SRC=%~dp0
set TCC=%SRC%tcc\tcc.exe
set OUT=%SRC%Launcher.exe
if not exist "%TCC%" set TCC=tcc.exe
"%TCC%" -mwindows -o "%OUT%" "%SRC%EasiCameraLauncher.c" "%SRC%user32x.def" "%SRC%kernel32x.def"
if errorlevel 1 (
    echo BUILD FAILED
    exit /b 1
)
echo BUILD OK: %OUT%
endlocal
