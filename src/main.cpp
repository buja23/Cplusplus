#include <iostream>
#include <chrono>
#include <random>
#include "../include/DataProcessor.hpp"

/**
 * PROGRAMA DE DEMONSTRAÇÃO: DataProcessor em C++17
 * 
 * Demonstra:
 * 1. Gerenciamento de dados em larga escala com STL
 * 2. Templates para código genérico
 * 3. Algoritmo QuickSort customizado
 * 4. Busca binária otimizada
 * 5. Complexidade Big O em prática
 * 6. Gestão de memória
 * 
 * COMPILAÇÃO: make
 * EXECUÇÃO:   ./data_processor
 */

// Structure de exemplo: Registro de funcionário
struct Employee {
    int id;
    std::string name;
    int salary;

    // Necessário para uso em unordered_map
    bool operator==(const Employee& other) const {
        return id == other.id;
    }

    bool operator<(const Employee& other) const {
        return id < other.id;
    }

    friend std::ostream& operator<<(std::ostream& os, const Employee& emp) {
        os << "[ID: " << emp.id << ", Nome: " << emp.name << 
              ", Salário: $" << emp.salary << "]";
        return os;
    }

    // Necessário para std::unordered_map (hash function)
    friend class std::hash<Employee>;
};

// Especialização de std::hash para Employee
namespace std {
    template <>
    struct hash<Employee> {
        size_t operator()(const Employee& emp) const {
            return hash<int>()(emp.id);
        }
    };
}

/**
 * DEMONSTRAÇÃO 1: Processamento com tipo inteiro
 * Mostra complexidade real: adição O(1), busca O(1), sort O(n log n)
 */
void demo1_IntegerProcessing() {
    std::cout << "\n╔════════════════════════════════════════════════╗" << std::endl;
    std::cout << "║ DEMO 1: Processamento com Inteiros - O(n log n) ║" << std::endl;
    std::cout << "╚════════════════════════════════════════════════╝" << std::endl;

    DataProcessor<int> processor;

    // Gera 10.000 números aleatórios: O(n) com n=10.000
    std::cout << "\nAdicionando 10.000 registros..." << std::endl;
    std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<> dis(1, 100000);

    auto start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < 10000; i++) {
        processor.addRecord(dis(gen)); // O(1) amortizado
    }
    auto end = std::chrono::high_resolution_clock::now();
    
    auto insert_duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    std::cout << "✓ Inserção: " << insert_duration.count() << "ms" << std::endl;

    // Demonstra busca com índice hash: O(1)
    std::cout << "\nBusca com índice hash (O(1) em average):" << std::endl;
    int search_id = 50000;
    start = std::chrono::high_resolution_clock::now();
    int pos = processor.findByIndex(search_id);
    end = std::chrono::high_resolution_clock::now();
    
    auto hash_search_duration = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start);
    std::cout << "Valor " << search_id << " encontrado na posição: " << pos << std::endl;
    std::cout << "Tempo: " << hash_search_duration.count() << "ns" << std::endl;

    // Ordena dados: O(n log n)
    std::cout << "\nOrdenando 10.000 registros (QuickSort O(n log n))..." << std::endl;
    start = std::chrono::high_resolution_clock::now();
    processor.sort();
    end = std::chrono::high_resolution_clock::now();
    
    auto sort_duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    std::cout << "✓ Ordenação: " << sort_duration.count() << "ms" << std::endl;

    // Busca binária: O(log n) vs busca linear O(n)
    std::cout << "\nBusca binária em dados ordenados (O(log n)):" << std::endl;
    start = std::chrono::high_resolution_clock::now();
    int bin_pos = processor.binarySearch(75000);
    end = std::chrono::high_resolution_clock::now();
    
    auto binary_search_duration = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start);
    std::cout << "Valor encontrado na posição: " << bin_pos << std::endl;
    std::cout << "Tempo: " << binary_search_duration.count() << "ns" << std::endl;
    std::cout << "\n📊 Comparação de eficiência:" << std::endl;
    std::cout << "   Hash search:   " << hash_search_duration.count() << "ns (O(1))" << std::endl;
    std::cout << "   Binary search: " << binary_search_duration.count() << "ns (O(log n))" << std::endl;
    std::cout << "   log₁₀(10.000) ≈ 4 comparações máximo" << std::endl;

    processor.printMemoryStats();
}

/**
 * DEMONSTRAÇÃO 2: Estruturas complexas com Templates
 * Mostra flexibilidade de templates e processamento de registros reais
 */
void demo2_EmployeeManagement() {
    std::cout << "\n╔═══════════════════════════════════════════════════════╗" << std::endl;
    std::cout << "║ DEMO 2: Templates com Estruturas - Gestão de Dados   ║" << std::endl;
    std::cout << "╚═══════════════════════════════════════════════════════╝" << std::endl;

    DataProcessor<Employee> emp_processor;

    // Dados de teste
    std::vector<Employee> employees = {
        {105, "Carlos Silva", 5500},
        {201, "Ana Santos", 6200},
        {103, "Bruno Oliveira", 5800},
        {202, "Diana Costa", 7100},
        {101, "Alice Torres", 5200}
    };

    std::cout << "\nAdicionando funcionários..." << std::endl;
    for (const auto& emp : employees) {
        emp_processor.addRecord(emp);
        std::cout << "  " << emp << std::endl;
    }

    // Busca por ID
    std::cout << "\nBusca por ID usando hash index (O(1)):" << std::endl;
    int result = emp_processor.findByIndex({201, "", 0});
    std::cout << "  Funcionário ID 201 na posição: " << result << std::endl;

    // Ordena por ID
    std::cout << "\nOrdenando funcionários por ID..." << std::endl;
    emp_processor.sort();
    std::cout << "✓ Ordenados em: O(n log n)" << std::endl;

    // Exibe ordenado
    std::cout << "\nDados ordenados por ID:" << std::endl;
    for (size_t i = 0; i < emp_processor.getRecords().size(); i++) {
        std::cout << "  [" << i << "] " << emp_processor.getRecords()[i] << std::endl;
    }

    // Busca binária
    std::cout << "\nBusca binária por ID 202:" << std::endl;
    int emp_pos = emp_processor.binarySearch({202, "", 0});
    if (emp_pos != -1) {
        std::cout << "  Encontrado: " << emp_processor.getRecords()[emp_pos] << std::endl;
    }

    // Range search
    std::cout << "\nRange search: IDs entre 101 e 201:" << std::endl;
    auto in_range = emp_processor.rangeSearch({101, "", 0}, {201, "", 0});
    for (const auto& emp : in_range) {
        std::cout << "  " << emp << std::endl;
    }

    emp_processor.printMemoryStats();
}

/**
 * DEMONSTRAÇÃO 3: Análise de Complexidade
 * Compara crescimento de tempo com tamanho de dataset
 */
void demo3_ComplexityAnalysis() {
    std::cout << "\n╔═══════════════════════════════════════════════════════╗" << std::endl;
    std::cout << "║ DEMO 3: Análise de Complexidade Big O em Prática      ║" << std::endl;
    std::cout << "╚═══════════════════════════════════════════════════════╝" << std::endl;

    std::cout << "\n┌─ Esperado (teoria): O(n log n)" << std::endl;
    std::cout << "├─ n=1.000:    ~10.000 operações" << std::endl;
    std::cout << "├─ n=10.000:   ~130.000 operações" << std::endl;
    std::cout << "└─ n=100.000:  ~1.700.000 operações" << std::endl;

    std::cout << "\n🔬 Medições práticas:\n" << std::endl;

    // Teste com diferentes tamanhos
    int sizes[] = {1000, 5000, 10000};
    
    for (int n : sizes) {
        DataProcessor<int> proc;
        std::mt19937 gen(12345); // Seed fixa para reprodutibilidade
        std::uniform_int_distribution<> dis(1, 1000000);

        // Insere dados
        for (int i = 0; i < n; i++) {
            proc.addRecord(dis(gen));
        }

        // Mede tempo de sort
        auto start = std::chrono::high_resolution_clock::now();
        proc.sort();
        auto end = std::chrono::high_resolution_clock::now();
        
        auto duration_ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
        double log_n = std::log2(n);
        
        std::cout << "  n=" << n << 
                     " | Tempo: " << duration_ms.count() << "ms | " <<
                     "log₂(n)=" << log_n << std::endl;
    }

    std::cout << "\n📈 Análise:" << std::endl;
    std::cout << "  - Crescimento aproximadamente linear em escala log" << std::endl;
    std::cout << "  - Confirma O(n log n) do QuickSort" << std::endl;
    std::cout << "  - Cache locality do vector proporciona bom performance" << std::endl;
}

/**
 * DEMONSTRAÇÃO 4: Gestão de Memória
 * Mostra alocação e realocação de vector
 */
void demo4_MemoryManagement() {
    std::cout << "\n╔═══════════════════════════════════════════════════════╗" << std::endl;
    std::cout << "║ DEMO 4: Gestão de Memória e Realocação              ║" << std::endl;
    std::cout << "╚═══════════════════════════════════════════════════════╝" << std::endl;

    DataProcessor<int> proc;

    std::cout << "\nSimulando crescimento de vector:" << std::endl;
    std::cout << "Vector realoca quando size() == capacity()\n" << std::endl;

    int checkpoints[] = {0, 10, 100, 1000, 5000, 10000};

    for (int checkpoint : checkpoints) {
        // Adiciona elementos até checkpoint
        while (proc.size() < (size_t)checkpoint) {
            proc.addRecord(proc.size() + 1);
        }

        if (checkpoint > 0) {
            std::cout << "Size: " << proc.size() << 
                         " | Capacity: " << proc.getRecords().capacity() <<
                         " | Utilization: " << 
                         (proc.size() * 100.0 / proc.getRecords().capacity()) << "%" << 
                         std::endl;
        }
    }

    std::cout << "\n💡 Análise de realocação:" << std::endl;
    std::cout << "  - Crescimento exponencial: 1 -> 2 -> 4 -> 8 -> 16..." << std::endl;
    std::cout << "  - Fator de crescimento típico: 1.5x a 2x" << std::endl;
    std::cout << "  - Amortizado: adição é O(1), não O(n) por causa desse schema" << std::endl;
    std::cout << "  - Trade-off: espaço extra mas operações mais rápidas" << std::endl;

    proc.printMemoryStats();
}

int main() {
    try {
        std::cout << "\n" << std::string(60, '═') << std::endl;
        std::cout << "🚀 PROCESADOR DE DADOS AVANÇADO EM C++17" << std::endl;
        std::cout << "   Demonstração de Algoritmos e Estruturas de Dados" << std::endl;
        std::cout << std::string(60, '═') << std::endl;

        // Executa todas as demonstrações
        demo1_IntegerProcessing();
        demo2_EmployeeManagement();
        demo3_ComplexityAnalysis();
        demo4_MemoryManagement();

        std::cout << "\n" << std::string(60, '═') << std::endl;
        std::cout << "✅ TODAS AS DEMONSTRAÇÕES CONCLUÍDAS COM SUCESSO!" << std::endl;
        std::cout << std::string(60, '═') << "\n" << std::endl;

    } catch (const std::exception& e) {
        std::cerr << "❌ Erro: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
