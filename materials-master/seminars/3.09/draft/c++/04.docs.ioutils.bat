@echo off
REM Генерация HTML-документации только для библиотеки ioutils (Windows)
REM Результат: docs\ioutils\index.html

cd /d "%~dp0"

where doxygen >nul 2>&1
if errorlevel 1 (
  echo Error: Doxygen is not installed.
  echo Install from: https://www.doxygen.nl/download.html
  echo Or: winget install doxygen.doxygen
  exit /b 1
)

doxygen Doxyfile.ioutils
if errorlevel 1 (
  echo Error generating documentation.
  exit /b 1
)

echo ioutils documentation generated: docs\ioutils\index.html
echo Open in browser: %cd%\docs\ioutils\index.html
