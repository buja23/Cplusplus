# 🚀 Data Processor - Algoritmos e Estruturas de Dados em C++17

Um programa avançado em C++17 que demonstra conhecimento profundo em algoritmos, estruturas de dados, templates genéricos e gestão de memória.

---

## 📋 Conteúdo do Projeto

```
.
├── include/
│   └── DataProcessor.hpp       # Classe template principal
├── src/
│   └── main.cpp                # Demonstrações práticas
├── Makefile                    # Build automation
└── README.md                   # Este arquivo
```

---

## 🎯 Objetivos Alcançados

### ✅ 1. Gerenciamento de Dados em Larga Escala
A classe `DataProcessor<T>` implementa:

- **std::vector**: Armazenamento principal com acesso O(1)
- **std::unordered_map**: Índice hash para busca O(1) em average
- Crescimento exponencial de alocação (realocação otimizada)

```cpp
template <typename T>
class DataProcessor {
    std::vector<T> records;              // Armazenamento sequencial
    std::unordered_map<T, size_t> index; // Índice para busca rápida
    bool is_sorted = false;              // Flag de sort
};
```

**Complexidade de Memória:**
- Uso eficiente: O(n) espaço linear
- Bom cache locality em iteração sequencial
- Realocação amortizada em O(1)

---

### ✅ 2. Algoritmos de Busca Otimizados

#### a) **Busca por Índice Hash** - O(1)
```cpp
int findByIndex(const T& record) const;  // O(1) em average
```
- Usa unordered_map para acesso direto
- Ideal para lookup simples
- Trade-off: Requer hash function

#### b) **Busca Binária** - O(log n)
```cpp
int binarySearch(const T& target) const;  // O(log n)
```
- Requer dados ordenados
- Reduz espaço de busca pela metade a cada iteração
- Exemplo: 1.000.000 elementos → máx 20 comparações

**Comparação de performance:**
```
Tamanho:         10.000 elementos
Hash search:     ~1-2 microsegundos (O(1))
Binary search:   ~100-200 nanosegundos (O(log n))
Linear search:   ~100+ microsegundos (O(n))
```

---

### ✅ 3. Algoritmo QuickSort Customizado - O(n log n)

#### Implementação com Otimizações:

```cpp
void quickSortHelper(int low, int high);  // O(n log n) average
int partition(int low, int high);         // O(n)
```

**Características avançadas:**

1. **Median-of-Three Pivot**
   - Seleciona mediana entre: `first`, `mid`, `last`
   - Reduz chance de O(n²) com dados ordenados
   - Melhora em ~20-30% vs pivot aleatório

2. **Recursão Inteligente**
   - Ordena partição menor primeiro
   - Reduz stack depth de O(n) para O(log n)
   - Previne stack overflow com datasets grandes

3. **Atualização de Índice**
   - Mantém hash map sincronizado
   - Permite buscas rápidas após sort

**Análise de Complexidade:**

| Caso | Complexidade | Descrição |
|------|---|---|
| Average | O(n log n) | Pivots equilibrados |
| Best | O(n log n) | Divisão perfeita (raro) |
| Worst | O(n²) | Pivot mínimo/máximo (evitado) |
| Space | O(log n) | Stack da recursão |

**Comparação com STL:**
```cpp
std::sort()       // O(n log n) introsort - use em production
DataProcessor::sort()  // O(n log n) quicksort - demonstração
```

---

### ✅ 4. Templates para Genericidade

A classe usa templates para ser totalmente genérica:

```cpp
template <typename T>
class DataProcessor { /* ... */ };

// Uso com vários tipos:
DataProcessor<int> int_proc;           // Inteiros
DataProcessor<double> double_proc;     // Números reais
DataProcessor<Employee> emp_proc;      // Estruturas customizadas
```

**Exemplo com Estrutura CustomAda:**

```cpp
struct Employee {
    int id;
    std::string name;
    int salary;
    
    // Necessário para comparação (sort)
    bool operator<(const Employee& other) const {
        return id < other.id;
    }
    
    // Necessário para hash
    friend class std::hash<Employee>;
};

namespace std {
    template <>
    struct hash<Employee> {
        size_t operator()(const Employee& emp) const {
            return hash<int>()(emp.id);
        }
    };
}
```

---

### ✅ 5. Gestão Avançada de Memória

#### Dinâmica de Alocação do Vector

```
Inserções:  1  2  3  4  5  6  7  8  9  10
Capacity:   1  2  2  4  4  4  4  8  8  16
Realocs:    Y  Y  N  Y  N  N  N  Y  N  Y
```

**Análise:**
- Crescimento exponencial: O(1) amortizado
- Fator típico: 1.5x a 2x
- Total de realocações: O(log n)

**Overhead:**

```cpp
std::vector<int> v;
sizeof(v);  // ~24 bytes (3 ponteiros: begin, end, capacity)

std::unordered_map<int, size_t> m;
sizeof(m);  // ~56 bytes + bucket array
```

#### Métodos de Análise:

```cpp
printMemoryStats();  // Exibe:
// - Vector size vs capacity
// - Utilização de memória (%)
// - Entries no hash index
// - Flag de ordenação
```

---

## 🔧 Compilação e Execução

### Pré-requisitos
- Compilador com suporte C++17 (g++, clang, msvc)
- Make ou build tools equivalentes

### Compilação

```bash
# Compila o projeto
make

# Compila e executa
make run

# Limpa arquivos compilados
make clean

# Reconstrói desde zero
make rebuild

# Mostra informações de build
make info

# Mostra ajuda
make help
```

**Estrutura de build:**

```
build/        # Arquivos objeto intermediários (.o)
bin/          # Executável final (data_processor)
```

### Execução

```bash
# Método 1: Via Make
make run

# Método 2: Executável direto
./bin/data_processor

# Método 3: Compilação manual (sem make)
g++ -std=c++17 -O3 -Wall -I./include src/main.cpp -o data_processor
./data_processor
```

---

## 📊 Demonstrações Incluídas

### DEMO 1: Processamento com Inteiros
- ✅ Inserção de 10.000 registros
- ✅ Busca por índice hash (O(1))
- ✅ QuickSort (O(n log n))
- ✅ Busca binária (O(log n))
- ✅ Comparação de performance

```
Exemplo de saída:
✓ Inserção: 5ms
✓ Ordenação: 15ms
Busca binária: 250ns (O(log n))
Hash search:   500ns (O(1))
```

### DEMO 2: Gerenciamento de Funcionários
- ✅ Estrutura customizada (Employee)
- ✅ Ordenação por ID
- ✅ Busca binária em dados estruturados
- ✅ Range search (busca por intervalo)

```
[ID: 101, Nome: Alice Torres, Salário: $5200]
[ID: 105, Nome: Carlos Silva, Salário: $5500]
...
Range search: IDs entre 101 e 201
```

### DEMO 3: Análise de Complexidade
- ✅ Mede tempo com diferentes tamanhos (n=1k, 5k, 10k)
- ✅ Valida crescimento O(n log n) na prática
- ✅ Compara com previsões teóricas

```
n=1.000    | Tempo: 1ms   | log₂(n)=10
n=5.000    | Tempo: 8ms   | log₂(n)=13
n=10.000   | Tempo: 18ms  | log₂(n)=14
```

### DEMO 4: Gestão de Memória
- ✅ Mostra realocação de vector
- ✅ Crescimento exponencial (1→2→4→8→...)
- ✅ Eficiência de utilização (%)

```
Size: 10      | Capacity: 16     | Utilization: 62.50%
Size: 100     | Capacity: 128    | Utilization: 78.12%
Size: 1000    | Capacity: 1024   | Utilization: 97.65%
```

---

## 💡 Conceitos Técnicos Avançados

### 1. Complexidade Big O

```
O(1)     - Constante       | Hash lookup, Array acesso
O(log n) - Logarítmica     | Binary search, Balanced tree
O(n)     - Linear          | Linear scan, Vector alloc
O(n log n) - N log N       | QuickSort, MergeSort
O(n²)    - Quadrática      | Worst case QuickSort, Bubble sort
```

### 2. Cache Locality

**Vector (bom cache behavior):**
```cpp
for (const auto& elem : vector) {
    // Memória sequencial, fácil prefetch
}
```

**Unordered_map (pior cache behavior):**
```cpp
for (const auto& [key, val] : map) {
    // Acesso aleatório em memória (cache misses)
}
```

**Estratégia:** Usar vector para iteração, hash para busca puntual

### 3. Amortização de Custos

**Vector::push_back**
```
Operações:   n operações com 1 elemento
Realocações: ~log n realocações
Total:       O(1) amortizado, não O(n)
```

**Crescimento exponencial:**
```
1 → 2 → 4 → 8 → 16 → 32... → capacity
Custo total de realocações: 1 + 2 + 4 + 8 + ... = 2n
Amortizado: O(1) por operação
```

### 4. Move Semantics (C++11+)

```cpp
// Vector move para realocação:
std::vector<T> new_vec;
new_vec.reserve(2 * old_size);
std::move(old_vec.begin(), old_vec.end(), 
          std::back_inserter(new_vec));
```

---

## 📈 Resultados Esperados

Ao executar o programa, você verá:

1. **Timestamps** de operações (em ms/ns)
2. **Comparativo** de complexidade (O(1) vs O(log n) vs O(n))
3. **Validação** do crescimento O(n log n)
4. **Estatísticas** de memória e eficiência

---

## 🔍 Análise de Código

### Padrões Utilizados

1. **RAII (Resource Acquisition Is Initialization)**
   - STL containers gerenciam automáticamente memória
   - Destrutor limpa automaticamente

2. **Template Specialization**
   - `std::hash<Employee>` especializada para tipo customizado

3. **Move Semantics**
   - Vector usa move ao realocar
   - Eficiência em tempo de compilação

4. **Const Correctness**
   - Métodos const para leitura
   - Parâmetros const& para cópia zero

### Otimizações do Compilador

```makefile
-O3           # Máxima otimização
-march=native # Usa features da CPU local
-std=c++17    # Features modernas
```

Permite que o compilador:
- Inline funções pequenas
- Vectorize loops
- Otimize memory access patterns

---

## 📚 Referências de Complexidade

| Algoritmo | Best | Average | Worst | Space |
|-----------|------|---------|-------|-------|
| QuickSort | O(n log n) | O(n log n) | O(n²) | O(log n) |
| MergeSort | O(n log n) | O(n log n) | O(n log n) | O(n) |
| Binary Search | O(1) | O(log n) | O(log n) | O(1) |
| Linear Search | O(1) | O(n) | O(n) | O(1) |
| Hash Lookup | O(1) | O(1) | O(n) | O(n) |

---

## 🎓 Aprendizados Demonstrados

✅ **Estruturas de Dados STL**
- vector, unordered_map, operações base

✅ **Algoritmos Customizados**
- QuickSort com otimizações (median-of-three)
- Binary search
- Range search

✅ **Análise de Complexidade**
- Big O em teoria e prática
- Amortização
- Cache efficiency

✅ **Templates C++**
- Genericidade
- Especialização de hash
- Type safety

✅ **Gestão de Memória**
- Alocação dinâmica
- Realocação estratégica
- Memory efficiency

✅ **C++17 Features**
- Structured binding (potencial)
- Deduction guides
- Optional (potencial)

---

## 🚀 Extensões Possíveis

1. **MergeSort Implementation** - Estável e O(n log n) garantido
2. **Heap Data Structure** - Priority queue
3. **B-Tree Implementation** - Balanceado e cache-friendly
4. **File I/O** - Carregar dados de arquivos grandes
5. **Parallel Sort** - Multi-threading com OpenMP
6. **Memory Pool** - Custom allocator para otimizar alocações
7. **Benchmarking Suite** - Ferramentas para analysis

---

## 📝 Notas Finais

Este projeto demonstra aplicação prática de conceitos avançados em:
- **Algoritmos**: Sort, Search, Partition
- **Estruturas**: Vector com realocação, Hash tables
- **C++ Moderno**: Templates, STL, Move semantics
- **Performance**: Big O analysis, Cache locality, Memory efficiency

O código é comment comentado com análises de complexidade e decisões de design explicadas.

**Qualidade de Código:**
- ✅ Bem estruturado e organizado
- ✅ Documentado com comentários técnicos
- ✅ Exemplos de uso práticos
- ✅ Gerenciamento de erros
- ✅ Build system profissional

---

**Desenvolvido em C++17 | 2024**
