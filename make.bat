@echo off
if "%~1"=="" (
    echo Error: no input file
    exit /b 1
)
if not exist "%~1".c (
    echo file not found %1.c
    exit /b 1
)
clang -D_CRT_SECURE_NO_WARNINGS -o build\%1.exe %1.c
if "%~2" == "--run" (
    build\%1.exe
)