@echo off
title Compilador Gem Collector 3D
echo ==============================================
echo   Compilando Gem Collector 3D (Consola)
echo ==============================================
echo.

set "COMPILER_DIR=C:\Program Files (x86)\Zinjai\mingw32-gcc6\bin"
set "PATH=%COMPILER_DIR%;%PATH%"

echo Buscando archivos fuentes .cpp en la carpeta src...
set "FILES="
for /R src %%f in (*.cpp) do (
    call set "FILES=%%FILES%% "%%f""
)

echo.
echo Compilando con GCC/MinGW...
"%COMPILER_DIR%\g++.exe" -std=c++14 -I"C:\Program Files (x86)\Zinjai\mingw32-gcc6\OpenGL\include" -L"C:\Program Files (x86)\Zinjai\mingw32-gcc6\OpenGL\lib" %FILES% -o GemCollector3D.exe -lfreeglut -lopengl32 -lglu32

echo.
if %ERRORLEVEL% equ 0 (
    echo [OK] ¡Compilación exitosa! Se ha creado GemCollector3D.exe.
    echo.
    echo Presione una tecla para iniciar el juego...
    pause > nul
    echo Iniciando GemCollector3D.exe...
    GemCollector3D.exe
) else (
    echo [ERROR] Hubo un error en la compilación.
    echo.
    pause
)
