@echo off
setlocal
set VSPATH=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools
call "%VSPATH%\VC\Auxiliary\Build\vcvars64.bat" >nul
if not exist bin mkdir bin
cl /EHsc /nologo /std:c++17 /W4 /Fo"bin\\" /Fe"bin\password_manager.exe" src\*.cpp
if %ERRORLEVEL% NEQ 0 (
    echo.
    echo Build failed.
    exit /b 1
)
echo.
echo Build succeeded: bin\password_manager.exe
if "%1"=="run" (
    echo.
    bin\password_manager.exe
)
