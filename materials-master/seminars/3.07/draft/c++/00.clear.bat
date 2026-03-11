@echo off
REM 00.clear.bat - Удаление артефактов сборки (Windows)
REM Удаляет папку "build", созданную CMake.
REM Запустите перед полной пересборкой, чтобы не осталось устаревших объектных файлов.
REM Использование: двойной щелчок или запуск из cmd: 00.clear.bat

cd /d "%~dp0"
REM Переход в каталог расположения скрипта (позволяет запускать из любой рабочей папки)

echo Deleting the build folder (if it exists)...
if exist build rmdir /s /q build
REM rmdir /s /q: удаление дерева каталогов без запроса подтверждения
echo Done.
