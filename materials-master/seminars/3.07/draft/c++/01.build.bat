@echo off
REM 01.build.bat - Настройка и сборка проекта через CMake (Windows)
REM 1. Настройка проекта: генерация Makefiles/решения VS в папке "build"
REM 2. Параллельная сборка всех целей с использованием всех ядер CPU
REM Требования: CMake и C++ toolchain (Visual Studio, MinGW и т.п.) в PATH
REM Использование: двойной щелчок или запуск из cmd: 01.build.bat

cd /d "%~dp0"
REM Переход в каталог расположения скрипта

echo Configuring the project using CMake...
cmake -B build -S .
REM -B build: каталог для файлов сборки
REM -S .: каталог исходников (корень проекта с CMakeLists.txt)

echo Running the build using all available cores...
cmake --build build --config Debug -j %NUMBER_OF_PROCESSORS%
REM --config Debug: тип сборки (Debug/Release)
REM -j %NUMBER_OF_PROCESSORS%: количество параллельных задач (все ядра CPU)

echo The build is completed.
