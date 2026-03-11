@echo off
cd /d "%~dp0"

echo Select a program to run:
echo 1^) task_3.09.01 (recursion: sum, fact^)
echo 2^) task_3.09.02 (recursion: power, fib^)
echo 3^) task_3.09.03 (recursion: digitSum, palindrome^)
echo 4^) Run all programs
set /p choice="Enter number: "

if "%choice%"=="1" ( build\bin\task_3.09.01.exe & goto :eof )
if "%choice%"=="2" ( build\bin\task_3.09.02.exe & goto :eof )
if "%choice%"=="3" ( build\bin\task_3.09.03.exe & goto :eof )
if "%choice%"=="4" (
  build\bin\task_3.09.01.exe
  build\bin\task_3.09.02.exe
  build\bin\task_3.09.03.exe
  goto :eof
)

echo Invalid choice!
exit /b 1
