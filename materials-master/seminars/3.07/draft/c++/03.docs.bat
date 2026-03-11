@echo off
REM 03.docs.bat - Генерация HTML-документации библиотеки ioutils (Windows)
REM Запускает Doxygen по Doxyfile для создания HTML-документации из комментариев в коде.
REM Результат: docs\html\index.html
REM Требование: Doxygen должен быть установлен и находиться в PATH.
REM Использование: двойной щелчок или запуск из cmd: 03.docs.bat

cd /d "%~dp0"
REM Переход в каталог расположения скрипта

where doxygen >nul 2>&1
REM Проверка наличия doxygen в системе; вывод подавлен
if errorlevel 1 (
  echo Error: Doxygen is not installed.
  echo Install from: https://www.doxygen.nl/download.html
  echo Or with winget: winget install doxygen.doxygen
  exit /b 1
)

doxygen Doxyfile
REM Doxyfile читает из "lib" и записывает в docs/html
if errorlevel 1 (
  echo Error generating documentation.
  exit /b 1
)

echo Documentation generated: docs\html\index.html
echo Open in browser: %cd%\docs\html\index.html
