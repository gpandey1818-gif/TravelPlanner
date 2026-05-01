@echo off
echo Compiling...

gcc travel.c -o myprogram.exe 2> errors.txt

if %errorlevel% neq 0 (
    echo.
    echo Compilation failed! See errors.txt for details.
    type errors.txt
) else (
    echo.
    echo Compilation successful!
)

pause
