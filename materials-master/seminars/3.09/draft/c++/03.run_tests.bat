@echo off
REM 03.run_tests.bat - Запуск всех юнит-тестов (Google Test) через ctest
REM Требование: предварительно выполнить 01.build.bat
REM Исполняемые файлы тестов: build\bin\task_3.09.03_tests.exe и т.д.

cd /d "%~dp0"

if not exist "build\bin" (
  echo Error: build\bin not found. Run 01.build.bat first.
  exit /b 1
)

cd build
ctest --output-on-failure -C Debug
set EXITCODE=%errorlevel%
cd ..
exit /b %EXITCODE%
