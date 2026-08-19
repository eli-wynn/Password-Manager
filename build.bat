@echo off
setlocal
set VSPATH=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools
set VCPKG_ROOT=C:\vcpkg\installed\x64-windows
call "%VSPATH%\VC\Auxiliary\Build\vcvars64.bat" >nul
if not exist bin mkdir bin
cl /EHsc /nologo /std:c++17 /W4 /MD /I"%VCPKG_ROOT%\include" /Fo"bin\\" /Fe"bin\password_manager.exe" src\*.cpp /link /LIBPATH:"%VCPKG_ROOT%\lib" libsodium.lib
if %ERRORLEVEL% NEQ 0 (
    echo.
    echo Build failed.
    exit /b 1
)
copy /Y "%VCPKG_ROOT%\bin\libsodium.dll" bin\ >nul
echo.
echo Build succeeded: bin\password_manager.exe
if "%1"=="run" (
    echo.
    bin\password_manager.exe
)
