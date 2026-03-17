# ⚡ Quick Start - Data Processor C++17

Comece em 30 segundos! Escolha seu método abaixo.

---

## 🪟 Windows

### 💨 Método Rápido (PowerShell)

```powershell
# Abra PowerShell e execute:
cd d:\GitHub\C-
.\build.ps1 -Action run
```

### Se não funcionar, execute primeiro:
```powershell
Set-ExecutionPolicy -ExecutionPolicy RemoteSigned -Scope CurrentUser
```

### Alternativa (Batch)
```batch
cd d:\GitHub\C-
build.bat run
```

---

## 🐧 Linux / Unix

### Método 1: Make
```bash
cd /path/to/C-
make run
```

### Método 2: CMake
```bash
mkdir build && cd build
cmake .. && make && make run
```

### Método 3: Direto com g++
```bash
g++ -std=c++17 -O3 -I include src/main.cpp && ./a.out
```

---

## 🍎 macOS

### Método 1: Clang (Xcode)
```bash
cd /path/to/C-
clang++ -std=c++17 -O3 -I include src/main.cpp -o demo && ./demo
```

### Método 2: CMake
```bash
mkdir build && cd build
cmake .. && make && make run
```

### Método 3: Homebrew + GCC
```bash
brew install gcc
g++-13 -std=c++17 -O3 -I include src/main.cpp -o demo && ./demo
```

---

## ❌ Se nada funcionar...

### Windows - Sem ferramentas instaladas

Instale **Visual Studio Community**:
1. Baixe: https://visualstudio.microsoft.com/
2. Selecione: "Desktop development with C++"
3. Instale
4. Execute: `.\build.ps1 -Action run`

### Linux - Sem compilador

```bash
sudo apt-get update
sudo apt-get install build-essential g++
make run
```

### macOS - Sem Xcode

```bash
xcode-select --install
clang++ -std=c++17 -O3 -I include src/main.cpp -o demo && ./demo
```

---

## 📖 Próximos Passos

Após compilar com sucesso:

1. **Leia o README:**
   ```
   README.md - Documentação completa
   ```

2. **Entenda o código:**
   ```
   include/DataProcessor.hpp - Implementação com comentários
   src/main.cpp              - Exemplos e demonstrações
   ```

3. **Explore os conceitos:**
   ```
   - Big O Complexity Analysis
   - QuickSort customizado
   - Binary search O(log n)
   - Gestão de memória com STL
   ```

4. **Veja mais detalhes:**
   ```
   COMPILATION_GUIDE.md - Guia completo de compilação
   PROJECT_SUMMARY.md   - Resumo técnico do projeto
   ```

---

## ✅ Verificação

Se vir isto, está funcionando:

```
╔════════════════════════════════════════════════╗
║ 🚀 PROCESADOR DE DADOS AVANÇADO EM C++17     ║
║    Demonstração de Algoritmos e ED            ║
╚════════════════════════════════════════════════╝

╔════════════════════════════════════════════════╗
║ DEMO 1: Processamento com Inteiros ...        ║
╚════════════════════════════════════════════════╝

Adicionando 10.000 registros...
✓ Inserção: ...ms

...

✅ TODAS AS DEMONSTRAÇÕES CONCLUÍDAS COM SUCESSO!
```

---

## 🔧 Troubleshooting Rápido

| Problema | Solução |
|----------|---------|
| "Comando não encontrado" | Instale compilador (veja acima) |
| "C++17 não suportado" | Atualize compilador |
| "File not found" | Verifique estrutura de pastas |
| PowerShell error | `Set-ExecutionPolicy RemoteSigned` |
| MSVC error | Abra "Developer Command Prompt" |

---

## 📞 Mais Informações

- **Compilação detalhada:** `COMPILATION_GUIDE.md`
- **Documentação técnica:** `README.md`
- **Resumo do projeto:** `PROJECT_SUMMARY.md`
- **Estrutura de código:** Veja comments em `.hpp` e `.cpp`

---

**Pronto! Você tem um programa C++17 profissional com algoritmos avançados.** 🚀
