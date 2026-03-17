@echo off
REM ============================================================================
REM BUILD SCRIPT para Data Processor em C++17 (Windows)
REM ============================================================================
REM
REM PRÉ-REQUISITOS:
REM   - Microsoft Visual Studio com C++ build tools
REM   - OU: MinGW com g++ instalado e no PATH
REM   - OU: Clang instalado
REM
REM USO:
REM   build.bat                 (compila)
REM   build.bat run             (compila e executa)
REM   build.bat clean           (remove arquivos compilados)
REM   build.bat rebuild         (limpa e recompila)
REM
REM ============================================================================

setlocal enabledelayedexpansion

REM Configurações
set "PROJECT_NAME=DataProcessor"
set "SOURCE_DIR=src"
set "INCLUDE_DIR=include"
set "BUILD_DIR=build"
set "BIN_DIR=bin"
set "COMPILER=cl.exe"
set "LINKER=link.exe"

REM Detectar compilador disponível
where /q cl.exe
if errorlevel 1 (
    echo [INFO] MSVC não encontrado, tentando MinGW...
    set "COMPILER=g++"
    set "LINKER=g++"
) else (
    echo [INFO] Usando MSVC (cl.exe)
)

REM Obter comando
set "COMMAND=%1"
if "%COMMAND%"=="" set "COMMAND=build"

if "%COMMAND%"=="clean" goto clean
if "%COMMAND%"=="rebuild" goto rebuild
if "%COMMAND%"=="run" goto run
if "%COMMAND%"=="build" goto build
if "%COMMAND%"=="help" goto help

goto help

REM ============================================================================
REM COMPILAÇÃO
REM ============================================================================
:build
echo.
echo ╔════════════════════════════════════════════════════╗
echo ║ Compilando: %PROJECT_NAME% (C++17)                ║
echo ╚════════════════════════════════════════════════════╝
echo.

if not exist %BUILD_DIR% mkdir %BUILD_DIR%
if not exist %BIN_DIR% mkdir %BIN_DIR%

if "%COMPILER%"=="cl.exe" (
    REM Compilação com MSVC
    echo [MSVC] Compilando...
    cl.exe /std:c++17 /W4 /O2 /Fo%BUILD_DIR%\ /Fe%BIN_DIR%\%PROJECT_NAME%.exe ^
        /I%INCLUDE_DIR% %SOURCE_DIR%\main.cpp
    if errorlevel 1 (
        echo [ERRO] Compilação falhou!
        exit /b 1
    )
) else (
    REM Compilação com MinGW/g++
    echo [MinGW] Compilando...
    g++ -std=c++17 -Wall -O3 -I%INCLUDE_DIR% ^
        %SOURCE_DIR%\main.cpp -o %BIN_DIR%\%PROJECT_NAME%.exe
    if errorlevel 1 (
        echo [ERRO] Compilação falhou!
        exit /b 1
    )
)

echo.
echo ✅ Build completo!
echo Executável: %BIN_DIR%\%PROJECT_NAME%.exe
goto end

REM ============================================================================
REM LIMPEZA
REM ============================================================================
:clean
echo.
echo 🧹 Limpando arquivos compilados...
if exist %BUILD_DIR% rmdir /s /q %BUILD_DIR%
if exist %BIN_DIR% rmdir /s /q %BIN_DIR%
echo ✅ Limpeza concluída
goto end

REM ============================================================================
REM REBUILD
REM ============================================================================
:rebuild
call :clean
call :build
goto end

REM ============================================================================
REM EXECUÇÃO
REM ============================================================================
:run
echo.
echo Verificando se está compilado...
if not exist %BIN_DIR%\%PROJECT_NAME%.exe (
    echo Executável não encontrado, compilando...
    call :build
)
echo.
echo 🚀 Executando: %BIN_DIR%\%PROJECT_NAME%.exe
echo.
%BIN_DIR%\%PROJECT_NAME%.exe
goto end

REM ============================================================================
REM AJUDA
REM ============================================================================
:help
echo.
echo ╔════════════════════════════════════════════════════╗
echo ║      Data Processor - Build Script (Windows)       ║
echo ╚════════════════════════════════════════════════════╝
echo.
echo Comandos disponíveis:
echo   build.bat            - Compila o projeto (padrão)
echo   build.bat run        - Compila e executa
echo   build.bat clean      - Remove arquivos compilados
echo   build.bat rebuild    - Limpa e recompila
echo   build.bat help       - Mostra esta mensagem
echo.
echo Exemplos:
echo   D:\GitHub\C-> build.bat
echo   D:\GitHub\C-> build.bat run
echo   D:\GitHub\C-> build.bat clean
echo.
echo PRÉ-REQUISITOS:
echo   - Visual Studio com C++ ou MinGW/g++ instalado
echo   - Compilador deve estar no PATH do sistema
echo.
goto end

:end
endlocal
