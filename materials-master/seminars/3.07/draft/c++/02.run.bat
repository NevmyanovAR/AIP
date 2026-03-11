@echo off
REM 02.run.bat - Интерактивное меню запуска программ (Windows)
REM Выводит меню для запуска одной из собранных программ (task_3.07.01 - task_3.07.04)
REM или всех по очереди.
REM Требование: сначала выполнить 01.build.bat для компиляции проекта.
REM Исполняемые файлы ожидаются в: build\bin\*.exe
REM Использование: двойной щелчок или запуск из cmd: 02.run.bat

cd /d "%~dp0"
REM Переход в каталог расположения скрипта

echo Select a program to run:
echo 1^) task_3.07.01
echo 2^) task_3.07.02
echo 3^) task_3.07.03
echo 4^) task_3.07.04
echo 5^) Run all
set /p choice="Enter number: "
REM ^) экранирует скобку, чтобы она выводилась как символ

if "%choice%"=="1" (
  build\bin\task_3.07.01.exe
) else if "%choice%"=="2" (
  build\bin\task_3.07.02.exe
) else if "%choice%"=="3" (
  build\bin\task_3.07.03.exe
) else if "%choice%"=="4" (
  build\bin\task_3.07.04.exe
) else if "%choice%"=="5" (
  build\bin\task_3.07.01.exe
  build\bin\task_3.07.02.exe
  build\bin\task_3.07.03.exe
  build\bin\task_3.07.04.exe
) else (
  REM Пользователь ввел число, отличное от 1-5
  echo Invalid choice!
  exit /b 1
)
REM exit /b 1: завершение с кодом ошибки 1 (окно cmd остается открытым при запуске из проводника)
