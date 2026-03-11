@echo off

cd /d "%~dp0"

echo Deleting the build folder (if it exists)...
if exist build rmdir /s /q build
REM rmdir /s /q: удаление дерева каталогов без запроса подтверждения
echo Done.
