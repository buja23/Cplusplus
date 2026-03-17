# 🔨 Guia de Compilação - Data Processor C++17

Documentação completa para compilar o projeto em diferentes plataformas e com diferentes ferramentas.

---

## 📋 Índice

1. [Pré-requisitos](#pré-requisitos)
2. [Windows](#windows)
3. [Linux/Unix](#linuxunix)
4. [macOS](#macos)
5. [Troubleshooting](#troubleshooting)
6. [Referência de Compiladores](#referência-de-compiladores)

---

## Pre-requisitos

### Necessário:
- ✅ Compilador C++ com suporte C++17:
  - MSVC (Visual Studio 2017+)
  - GCC 7+ / G++ 7+
  - Clang 5+
  - AppleClang (Xcode 9.1+)

### Opcional:
- Make ou CMake (para builds automáticos)
- Git (para versionamento)

---

## Windows

### Opção 1: Build Script Python (Recomendado)

```batch
REM Executar script PowerShell
PowerShell -ExecutionPolicy RemoteSigned -File build.ps1 -Action run
```

Se receber erro de permissão:
```powershell
Set-ExecutionPolicy -ExecutionPolicy RemoteSigned -Scope CurrentUser
.\build.ps1 -Action run
```

**Comandos:**
```powershell
.\build.ps1 -Action build    # Compila
.\build.ps1 -Action run      # Compila e executa
.\build.ps1 -Action clean    # Remove binários
.\build.ps1 -Action rebuild  # Limpa e recompila

# Com compilador específico
.\build.ps1 -Action build -Compiler msvc    # MSVC
.\build.ps1 -Action build -Compiler mingw   # MinGW
.\build.ps1 -Action build -Compiler clang   # Clang
```

---

### Opção 2: Build Script Batch

```batch
REM Executar script batch
build.bat run
```

**Comandos:**
```batch
build.bat            # Compila
build.bat run        # Compila e executa
build.bat clean      # Remove binários
build.bat rebuild    # Limpa e recompila
build.bat help       # Mostra ajuda
```

---

### Opção 3: MSVC (Visual Studio) - Compilação Manual

#### 1️⃣ Abrir Developer Command Prompt

```
Iniciar > "x64 Native Tools Command Prompt for VS"
```

#### 2️⃣ Compilar

```batch
cd D:\GitHub\C-

REM Compilação com MSVC
cl.exe /std:c++17 /W4 /O2 /Fe bin\data_processor.exe ^
    /I include src\main.cpp

REM Executar
.\bin\data_processor.exe
```

**Flags MSVC:**
```
/std:c++17          C++17 Standard
/W4                 Warning level 4
/O2                 Otimização nivel 2
/Fe <name>          Output executable
/I <path>           Include directory
/D                  Define preprocessor
```

---

### Opção 4: CMake (Modern Build)

```batch
REM Criar diretório de build
mkdir build
cd build

REM Gerar arquivos de build com MSVC
cmake .. -G "Visual Studio 17 2022" -A x64

REM Compilar
cmake --build . --config Release

REM Executar
cmake --build . --target run
```

**Outras IDEs Visual Studio:**
```
-G "Visual Studio 16 2019"
-G "Visual Studio 15 2017"
```

---

### Opção 5: MinGW (g++) - Compilação Manual

```batch
REM Assumindo MinGW instalado e no PATH
g++ -std=c++17 -Wall -O3 -I include src\main.cpp -o bin\data_processor.exe
.\bin\data_processor.exe
```

**Flags g++:**
```
-std=c++17          C++17 Standard
-Wall -Wextra       All warnings
-O3                 Optimization level 3
-I <path>           Include directory
-o <name>           Output file
-march=native       CPU-specific optimization
```

---

### Opção 6: Clang++ (se instalado)

```batch
clang++ -std=c++17 -Wall -O3 -I include src\main.cpp -o bin\data_processor.exe
.\bin\data_processor.exe
```

---

## Linux/Unix

### Opção 1: CMake (Recomendado)

```bash
# Navegar para projeto
cd /path/to/C-

# Criar build directory
mkdir build && cd build

# Gerar makefile
cmake ..

# Compilar
make -j4          # 4 jobs paralelos

# Executar
make run
# OU
./bin/DataProcessor

# Limpar
make clean
cd .. && rm -rf build
```

---

### Opção 2: GCC/G++ - Compilação Manual

```bash
# Compilação simples
g++ -std=c++17 -Wall -O3 -I include src/main.cpp -o bin/data_processor

# With strip para reduzir tamanho
g++ -std=c++17 -Wall -O3 -I include src/main.cpp -o bin/data_processor && strip bin/data_processor

# Executar
./bin/data_processor

# Com profiling
g++ -std=c++17 -Wall -g -pg -I include src/main.cpp -o bin/data_processor.prof
./bin/data_processor.prof
gprof ./bin/data_processor.prof gmon.out
```

---

### Opção 3: Clang - Compilação Manual

```bash
clang++ -std=c++17 -Wall -O3 -I include src/main.cpp -o bin/data_processor
./bin/data_processor
```

---

### Opção 4: With Address Sanitizer (Debug)

```bash
# Detecta memory leaks e buffer overflows
g++ -std=c++17 -Wall -g -fsanitize=address -I include src/main.cpp -o bin/data_processor
./bin/data_processor
```

---

### Opção 5: Shell Script Build (Custom)

Criar arquivo `build.sh`:

```bash
#!/bin/bash

COMPILER=${1:-g++}
ACTION=${2:-build}
SRC_DIR="src"
INCLUDE_DIR="include"
BIN_DIR="bin"
BUILD_DIR="build"

case $ACTION in
    build)
        mkdir -p $BUILD_DIR $BIN_DIR
        $COMPILER -std=c++17 -Wall -O3 -I $INCLUDE_DIR \
            $SRC_DIR/*.cpp -o $BIN_DIR/data_processor
        echo "✅ Build completo!"
        ;;
    run)
        bash $0 $COMPILER build
        $BIN_DIR/data_processor
        ;;
    clean)
        rm -rf $BUILD_DIR $BIN_DIR
        echo "✅ Limpeza realizada"
        ;;
esac
```

Usar:
```bash
chmod +x build.sh
./build.sh g++ build     # Compila com g++
./build.sh clang++ run   # Compila e executa com clang++
```

---

## macOS

### Opção 1: Xcode Command Line Tools

```bash
# Instalar (se necessário)
xcode-select --install

# Compilar
clang++ -std=c++17 -Wall -O3 -I include src/main.cpp -o bin/data_processor

# Executar
./bin/data_processor
```

---

### Opção 2: Homebrew + GCC/Clang

```bash
# Instalar GCC via Homebrew
brew install gcc

# Compilar com g++
g++-13 -std=c++17 -Wall -O3 -I include src/main.cpp -o bin/data_processor

# Executar
./bin/data_processor
```

---

### Opção 3: CMake (Recomendado para macOS)

```bash
mkdir build && cd build
cmake .. -G "Xcode"
cmake --build . --config Release
./bin/DataProcessor
```

---

## Troubleshooting

### ❌ Erro: "cl.exe não reconhecido"

**Solução:**
```batch
REM Abra o Developer Command Prompt for Visual Studio
REM Não use PowerShell ou cmd.exe normal
```

---

### ❌ Erro: "g++ não reconhecido"

**Windows:**
```batch
REM Instale MinGW ou adicione ao PATH
set PATH=C:\MinGW\bin;%PATH%
```

**Linux:**
```bash
sudo apt-get install g++ build-essential
```

**macOS:**
```bash
brew install gcc
```

---

### ❌ Erro: "C++17 não suportado"

**Verifique versão do compilador:**
```bash
g++ --version        # Requer GCC 7+
clang++ --version    # Requer Clang 5+
cl.exe /?            # MSVC 2017+ suporta C++17
```

**Solução:**
- Atualize compilador
- Use `-std=c++1z` para versões antigas

---

### ❌ Erro: "No such file or directory: include/DataProcessor.hpp"

**Verifique estrutura:**
```
C-/
├── include/
│   └── DataProcessor.hpp
├── src/
│   └── main.cpp
└── bin/  (será criado)
```

**Verifique PATH:**
```bash
pwd                  # Confirme diretório atual
ls -la include/      # Confirme arquivo existe
```

---

### ❌ Erro: undefined reference to

**Causa:** Múltiplos arquivos .cpp compilados separadamente

**Solução:** Compile todos os .cpp juntos
```bash
# ❌ Errado
cl.exe src/main.cpp
cl.exe src/other.cpp

# ✅ Correto
cl.exe src/main.cpp src/other.cpp
```

---

### ⚠️ Warning: deprecated conversion

Adicione `-Wno-deprecated-conversions` às flags:
```bash
g++ -std=c++17 -Wall -Wno-deprecated-conversions -O3 -I include src/main.cpp
```

---

## Referência de Compiladores

### MSVC (Visual Studio)

```
Versão    Suporte C++17    Flag
2022      ✅ Full         /std:c++latest
2019      ✅ Full         /std:c++17
2017      ✅ Full         /std:c++17
2015      ⚠️  Partial      /std:c++latest
```

**Instalação:**
- Download: https://visualstudio.microsoft.com/
- Selecione: "Desktop development with C++"

---

### GCC (Linux/Windows/macOS)

```
Versão    Suporte C++17    Flag
GCC 11+   ✅ Full         -std=c++17
GCC 8-10  ✅ Full         -std=c++17
GCC 7     ✅ Full         -std=c++17
GCC 6     ⚠️  Partial      -std=c++1z
```

**Instalação:**

**Windows (MinGW):**
```
https://sourceforge.net/projects/mingw-w64/
```

**Linux:**
```bash
sudo apt-get install g++ build-essential
```

**macOS:**
```bash
brew install gcc
```

---

### Clang (Linux/macOS/Windows)

```
Versão    Suporte C++17    Flag
14+       ✅ Full         -std=c++17
13        ✅ Full         -std=c++17
12        ✅ Full         -std=c++17
11        ✅ Full         -std=c++17
10        ✅ Full         -std=c++17
5         ✅ Full         -std=c++17
```

**Instalação:**

**Linux:**
```bash
sudo apt-get install clang
```

**macOS:**
```bash
# Já incluído no Xcode
xcode-select --install
```

**Windows:**
```
https://releases.llvm.org/
```

---

## 🎯 Recomendações

| Plataforma | Ferramen recomendada | Alternativa |
|-----------|--------|--------|
| **Windows** | PowerShell + MSVC | CMake + Visual Studio |
| **Linux** | g++ | clang++ ou CMake |
| **macOS** | clang++ (Xcode) | CMake ou g++ (Homebrew) |
| **CI/CD** | CMake | GitHub Actions |

---

## 📚 Recursos

- [C++17 Reference](https://en.cppreference.com/)
- [GCC Manual](https://gcc.gnu.org/onlinedocs/)
- [MSVC Documentation](https://docs.microsoft.com/en-us/cpp/)
- [CMake Documentation](https://cmake.org/documentation/)

---

**Última atualização:** 2024
