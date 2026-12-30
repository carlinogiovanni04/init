@echo off
setlocal

set "CC=clang"
set "SRC=examples\example.c"
set "CFLAGS=-std=c99 -Iinclude -g -O0 -Wall -Wextra -Werror"
set "OUT=bin\example.exe"

if not exist "bin" mkdir "bin"

%CC% %CFLAGS% "%SRC%" -o "%OUT%"
if errorlevel 1 exit /b 1
