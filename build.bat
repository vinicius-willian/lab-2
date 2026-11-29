@echo off
setlocal

rem Pasta onde esta o SDL3. Pode ser trocada pela variavel de ambiente SDL3,
rem sem mexer no script.
if not defined SDL3 set "SDL3=%~dp0SDL3"

rem O pacote do SDL3 para MinGW vem com include, lib e bin dentro de
rem x86_64-w64-mingw32. As duas formas de organizar sao aceitas.
set "SDL3INC=%SDL3%\include"
set "SDL3LIB=%SDL3%\lib"
set "SDL3BIN=%SDL3%\bin"
if exist "%SDL3%\x86_64-w64-mingw32\include\SDL3\SDL.h" (
    set "SDL3INC=%SDL3%\x86_64-w64-mingw32\include"
    set "SDL3LIB=%SDL3%\x86_64-w64-mingw32\lib"
    set "SDL3BIN=%SDL3%\x86_64-w64-mingw32\bin"
)

if not exist "%SDL3INC%\SDL3\SDL.h" (
    echo [erro] Nao encontrei o SDL3 em "%SDL3%".
    echo Extraia o pacote do SDL3 na pasta SDL3 do projeto
    echo ou defina a variavel SDL3 com o caminho correto.
    exit /b 1
)

if not exist build mkdir build

gcc -std=c11 -Wall -Wextra -Werror -pedantic ^
    -I"%SDL3INC%" ^
    -L"%SDL3LIB%" ^
    src\main.c src\tela.c src\deque.c ^
    -lSDL3 -mwindows -o build\deque.exe

if errorlevel 1 (
    echo.
    echo [erro] A compilacao falhou.
    exit /b 1
)

copy /y "%SDL3BIN%\SDL3.dll" build\ >nul

echo.
echo Pronto: build\deque.exe
endlocal
