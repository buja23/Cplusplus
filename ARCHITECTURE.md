# 🏗️ Arquitetura do Data Processor

Visão geral técnica da estrutura, componentes e interações do projeto.

---

## 📐 Diagrama de Componentes

```
┌─────────────────────────────────────────────────────────────────┐
│                    APLICAÇÃO (main.cpp)                        │
│  ┌────────────┐  ┌────────────┐  ┌────────────┐  ┌────────────┐│
│  │  DEMO 1    │  │  DEMO 2    │  │  DEMO 3    │  │  DEMO 4    ││
│  │ Inteiros   │  │ Estruturas │  │ Análise    │  │ Memória    ││
│  │ 10k elems  │  │ Employee   │  │ Complexidade│ │ Stats      ││
│  └────────────┘  └────────────┘  └────────────┘  └────────────┘│
│          │                │                │              │     │
│          └────────────────┼────────────────┼──────────────┘     │
│                           │                │                    │
│                    [Instancia]                                   │
│                           ▼                                      │
└─────────────────────────────────────────────────────────────────┘
                            │
                            │
            ┌───────────────┴───────────────┐
            │                               │
            ▼                               ▼
    ┌─────────────────┐           ┌─────────────────┐
    │ DataProcessor<T>│           │ Helper Structs  │
    │                 │           │ (Employee,      │
    │ Template Class  │           │  std::hash)     │
    └─────────────────┘           └─────────────────┘
            │
    ┌───────┴───────┐
    │               │
    ▼               ▼
┌────────────┐ ┌──────────────────┐
│ Containers│ │ Algorithms       │
│            │ │                  │
│ vector<T> │ │ • QuickSort      │
│ unordered_ │ │ • Partition      │
│ map<T,idx> │ │ • BinarySearch   │
│            │ │ • RangeSearch    │
└────────────┘ │ • FindByIndex    │
               └──────────────────┘
```

---

## 🔄 Fluxo de Dados

```
INPUT: dados brutos
  │
  ├─→ addRecord()     ─→ [vector + index]  ─→ O(1) amortizado
  │
  ├─→ sort()          ─→ QuickSort         ─→ O(n log n)
  │    └─→ partition()
  │    └─→ quickSortHelper()
  │
  ├─→ findByIndex()   ─→ [hash lookup]     ─→ O(1) average
  │
  ├─→ binarySearch()  ─→ [binary probe]    ─→ O(log n)
  │
  └─→ rangeSearch()   ─→ [scan + binary]   ─→ O(log n + k)

OUTPUT: resultados processados
```

---

## 📦 Estrutura de Classes

### DataProcessor<T> Template Class

```
┌──────────────────────────────────────────────────────────┐
│ DataProcessor<T>                                         │
├──────────────────────────────────────────────────────────┤
│ PRIVATE:                                                 │
│                                                          │
│  std::vector<T> records               [Dynamic array]   │
│  std::unordered_map<T, size_t> index  [Hash index]     │
│  bool is_sorted                       [Sort flag]      │
│                                                          │
├──────────────────────────────────────────────────────────┤
│ PUBLIC METHODS:                                          │
│                                                          │
│ Gerenciamento:                                          │
│  • addRecord(const T&)                 O(1) amortizado │
│  • removeRecord(const T&)              O(n)            │
│  • size()                              O(1)            │
│  • clear()                             O(n)            │
│                                                          │
│ Busca:                                                  │
│  • findByIndex(const T&)               O(1) average    │
│  • binarySearch(const T&)              O(log n)        │
│  • rangeSearch(const T&, const T&)     O(log n + k)    │
│                                                          │
│ Ordenação:                                              │
│  • sort()                              O(n log n)      │
│  • partition(int, int)                 O(n)            │
│  • quickSortHelper(int, int)           O(n log n)      │
│                                                          │
│ Utilitários:                                            │
│  • getRecords() const                  O(1)            │
│  • printMemoryStats()                  O(1)            │
│                                                          │
└──────────────────────────────────────────────────────────┘
```

---

## 🧠 Análise de Complexidade

### Tabela Comparativa

```
┌────────────────┬──────────────┬──────────────┬──────────────┐
│ Operação       │ Best Case    │ Average Case │ Worst Case   │
├────────────────┼──────────────┼──────────────┼──────────────┤
│ addRecord      │ O(1)         │ O(1)         │ O(n)         │
│ removeRecord   │ O(1)         │ O(n)         │ O(n)         │
│ findByIndex    │ O(1)         │ O(1)         │ O(n)         │
│ binarySearch   │ O(1)         │ O(log n)     │ O(log n)    │
│ rangeSearch    │ O(k)         │ O(log n + k) │ O(n)        │
│ sort           │ O(n log n)   │ O(n log n)   │ O(n²)       │
│ partition      │ O(n)         │ O(n)         │ O(n)        │
└────────────────┴──────────────┴──────────────┴──────────────┘

Legend: n = número de elementos, k = número de resultados
```

---

## 💾 Hierarquia de Memória

```
┌───────────────────────────────────────────────────────────────┐
│ std::vector<T> records                                        │
├───────────────────────────────────────────────────────────────┤
│                                                               │
│ [Heap Memory - Contíguo e Cache-Friendly]                  │
│                                                               │
│ ┌─────┬─────┬─────┬─────┬─────┬─────┬─────┬─────┐           │
│ │obj0 │obj1 │obj2 │obj3 │obj4 │obj5 │obj6 │obj7 │           │
│ └─────┴─────┴─────┴─────┴─────┴─────┴─────┴─────┘           │
│  ↑                                           ↑                 │
│  begin()                                 end() / size()        │
│                     capacity() = 8 (alocado)                  │
│                     size() = 7 (usados)                       │
│                     Eficiência: 87.5%                        │
│                                                               │
└───────────────────────────────────────────────────────────────┘

┌───────────────────────────────────────────────────────────────┐
│ std::unordered_map<T, size_t> index                          │
├───────────────────────────────────────────────────────────────┤
│                                                               │
│ [Heap Memory - Hash Table com Buckets]                       │
│                                                               │
│ ┌────┐   ┌─────────────┐                                     │
│ │ H  │──→│ obj0 → idx0 │                                     │
│ │ a  │   └─────────────┘                                     │
│ │ s  │                                                        │
│ │ h  │   ┌─────────────┐                                     │
│ │ T  │──→│ obj1 → idx1 │                                     │
│ │ a  │   └─────────────┘                                     │
│ │ b  │                                                        │
│ │ l  │   ┌─────────────┐                                     │
│ │ e  │──→│ obj2 → idx2 │ (colisão)                          │
│ │    │   ├─────────────┤                                     │
│ └────┘   │ obj3 → idx3 │                                     │
│          └─────────────┘                                     │
│                                                               │
│ Load Factor = size / bucket_count                            │
│ Average O(1) lookup com bom hash                             │
│                                                               │
└───────────────────────────────────────────────────────────────┘
```

---

## 🔄 Ciclo de Ordenação (QuickSort)

```
Array Original: [3, 7, 2, 9, 1, 5]

          sort()
            │
            ▼
    quickSortHelper(0, 5)
            │
            ├─→ partition()
            │   ├─ Median-of-three: [3, 2, 1]
            │   ├─ Pivot = 5
            │   └─ Resultado: [3, 2, 1, 5, 7, 9]
            │              └─ pivot_idx = 3
            │
            ├─→ quickSortHelper(0, 2)   [3, 2, 1]
            │   ├─ partition()
            │   │   └─ Pivot = 2
            │   │      Resultado: [1, 2, 3]
            │   └─ (dividir recursivamente)
            │
            └─→ quickSortHelper(4, 5)   [7, 9]
                ├─ partition()
                │   └─ Já ordenado
                └─ (base case: size ≤ 1)

Final Ordenado: [1, 2, 3, 5, 7, 9]
Tipos de operações:
├─ Comparações: n log n
├─ Swaps: n log n
├─ Index updates: n log n
└─ Recursão depth: O(log n)
```

---

## 🔍 Fluxo de Binary Search

```
Array Ordenado: [1, 2, 3, 5, 7, 9]
Alvo: 5

Iteração 1:
├─ left = 0, right = 5
├─ mid = 0 + (5-0)/2 = 2
├─ records[2] = 3 < 5 (target)
└─ left = 3

Iteração 2:
├─ left = 3, right = 5
├─ mid = 3 + (5-3)/2 = 4
├─ records[4] = 7 > 5 (target)
└─ right = 3

Iteração 3:
├─ left = 3, right = 3
├─ mid = 3
├─ records[3] = 5 == 5 ✓
└─ ENCONTRADO em idx = 3

Comparações: 3 (log₂(6) ≈ 2.6)
Custo: O(log n)
```

---

## 📊 Gráfico de Performance

```
Tempo de Execução vs Tamanho de Dataset
│
│                    ╱    ╱     ╱
│                   ╱    ╱     ╱     O(n²) worst case
│                  ╱    ╱     ╱
│                 ╱    ╱     ╱ 
│                ╱    ╱     O(n log n) average
│               ╱    ╱ 
│              ╱  ╱ ╱
│             ╱╱ ╱
│        ════════════ O(1) or O(log n)
│
└─────────────────────────────
  1k  5k 10k 50k 100k 500k 1M
  
  Dados:
  ├─ Inserção: O(1) amortizado
  ├─ QuickSort: O(n log n) esperado
  ├─ Binary Search: O(log n)
  └─ Hash Lookup: O(1) esperado
```

---

## 🎯 Padrões de Design Utilizados

### 1. **RAII (Resource Acquisition Is Initialization)**
```cpp
std::vector<T> records;          // Adquire memória no constructor
// Libera automaticamente no destrutor
```

### 2. **Template Method Pattern**
```cpp
class DataProcessor<T> {
    // Define interface genérica
    // Implementação funciona com qualquer T
};
```

### 3. **Specialization Pattern**
```cpp
namespace std {
    template <>
    struct hash<Employee> { /* ... */ };
}
```

### 4. **Strategy Pattern (Implícito)**
```cpp
findByIndex()      // Estratégia: Hash lookup O(1)
binarySearch()     // Estratégia: Binary probe O(log n)
quickSortHelper()  // Estratégia: Divide and conquer
```

---

## 🔧 Decisões de Design

### Por que Vector + Unordered_map?

```
┌─────────────────────────────────────────────────────────┐
│              Escolha de Containers STL                 │
├─────────────────────────────────────────────────────────┤
│                                                         │
│ Vector:                                                 │
│  ✅ Acesso aleatório O(1)                              │
│  ✅ Iteração cache-efficient (memória contígua)        │
│  ✅ Ordenação in-place (poupo memória)                │
│  ✅ Ótimo para QuickSort e BinarySearch               │
│  ❌ Inserção/remoção no meio é O(n)                    │
│                                                         │
│ Unordered_map:                                         │
│  ✅ Busca O(1) em average                              │
│  ✅ Índice para acesso rápido                          │
│  ✅ Mantém sincronização durante sort                  │
│  ❌ Overhead de hash table (~56 bytes)                 │
│  ❌ Cache misses em iteração                           │
│                                                         │
│ Combinação = Melhor dos dois mundos                    │
│                                                         │
└─────────────────────────────────────────────────────────┘
```

### Por que Median-of-Three?

```
Sem median-of-three:
  Pivot aleatório pode ser min/max da array
  Resultado: O(n²) worst case com dados ordenados
  
Com median-of-three:
  Pivot é mediana entre 3 elementos
  Reduz chance de partições desbalanceadas
  Resultado: O(n log n) quase sempre
  Overhead: 2 comparações extras por partição
  Trade-off: Vale a pena!
```

---

## 🚀 Pipeline de Execução

```
main()
  │
  ├─→ DEMO 1: Integer Processing
  │   ├─ for i in 1..10000: addRecord(rand())  [O(1) x 10k]
  │   ├─ findByIndex(target)                   [O(1)]
  │   ├─ sort()                                [O(n log n)]
  │   ├─ binarySearch(target)                  [O(log n)]
  │   └─ printMemoryStats()
  │
  ├─→ DEMO 2: Employee Structures
  │   ├─ for emp in employees: addRecord(emp) [O(1) x 5]
  │   ├─ kind()                                [O(n log n)]
  │   ├─ binarySearch(emp)                     [O(log n)]
  │   └─ rangeSearch(min, max)                 [O(log n + k)]
  │
  ├─→ DEMO 3: Complexity Analysis
  │   ├─ for size in [1k, 5k, 10k]:
  │   │   ├─ addRecord() x size
  │   │   ├─ Time sort()
  │   │   └─ Plot growth
  │
  └─→ DEMO 4: Memory Management
      ├─ for checkpoint in [10, 100, 1k, 5k, 10k]:
      │   └─ Monitor capacity growth
      └─ printMemoryStats()

Return 0
```

---

## 📈 Escalabilidade

```
Dataset    Inserção  Sort      BinarySearch  RangeSearch
────────────────────────────────────────────────────────
1.000      <1ms      1-2ms     <1µs          1-10ms
10.000     <5ms      15-20ms   ~1µs          10-50ms
100.000    <50ms     200-300ms ~2µs          100-500ms
1.000.000  <500ms    2-3s      ~2µs          1-5s
10.000.000 ~5s       30-50s    ~3µs          10-50s

Observações:
├─ Inserção: Linear O(n)
├─ Sort: n*log(n) = exponencial em log
├─ BinarySearch: Praticamente constante (log n ≈ 3-33)
└─ RangeSearch: Depende do size do range (k)
```

---

## 🎓 Conceitos Demonstrados

```
Algoritmos
├─ QuickSort (Divide & Conquer)
├─ BinarySearch (Divide & Conquer)
├─ LinearSearch (Brute force)
├─ Partitioning (in-place)
└─ Hashing (distribution)

Estruturas de Dados
├─ Dynamic Array (vector)
├─ Hash Table (unordered_map)
├─ Indices (optimization)
└─ In-place modification

Análise
├─ Big O Notation
├─ Amortized Analysis
├─ Cache Locality
├─ Memory Efficiency
└─ Trade-offs

C++
├─ Templates
├─ STL Containers
├─ Move Semantics
├─ RAII Pattern
└─ const correctness
```

---

**Última atualização:** 2024
**Standard:** C++17
**Arquitetura:** Template-based, Data-driven
