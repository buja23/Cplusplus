#ifndef DATA_PROCESSOR_HPP
#define DATA_PROCESSOR_HPP

#include <vector>
#include <unordered_map>
#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <memory>

/**
 * @class DataProcessor
 * @brief Classe template genérica para processamento de dados em larga escala
 * @tparam T Tipo de dado a ser armazenado (deve suportar operador <, ==, e hash)
 * 
 * GESTÃO DE MEMÓRIA:
 * - Utiliza std::vector para armazenamento sequencial (cache-friendly)
 * - Mantém ponteiros para otimização de acesso
 * - O std::vector realoca com crescimento exponencial (1.5x ou 2x)
 * - Usa std::unordered_map para lookup O(1) em média
 * 
 * COMPLEXIDADE:
 * - Inserção: O(1) amortizado em vector, O(1) em average para unordered_map
 * - Busca binária: O(log n) após ordenação
 * - QuickSort: O(n log n) average, O(n²) worst case (pivot ruim)
 * - Busca linear com índice: O(1) com hash
 */
template <typename T>
class DataProcessor {
private:
    // CONTAINER 1: Armazenamento principal de registros
    // std::vector: acesso O(1), iteração cache-efficient, realocação O(n)
    std::vector<T> records;
    
    // CONTAINER 2: Índice hash para busca rápida
    // unordered_map<valor, índice>: busca O(1) em average, inserção O(1)
    std::unordered_map<T, size_t> index;
    
    // Flag indicando se os dados estão ordenados
    bool is_sorted = false;

public:
    /**
     * Construtor padrão
     * Complexidade: O(1) - apenas inicializa containers vazios
     */
    DataProcessor() = default;

    /**
     * Destrutor
     * Complexidade: O(n) - STL containers limpam automaticamente
     */
    ~DataProcessor() = default;

    /**
     * Adiciona um registro ao processador
     * 
     * @param record Referência const ao registro a adicionar
     * 
     * COMPLEXIDADE: O(1) amortizado
     * - vector::push_back: O(1) amortizado (realocação esporádica)
     * - unordered_map::insert: O(1) em average
     * 
     * MEMÓRIA: Vector realoca quando size() == capacity()
     * A capacidade cresce: 1 -> 2 -> 4 -> 8 -> 16... (exponencial)
     * Total alocado: ~2n em casos de grande crescimento
     */
    void addRecord(const T& record) {
        records.push_back(record);
        // Index armazena [valor] -> [posição no vector]
        index[record] = records.size() - 1;
        is_sorted = false; // Marca como desordenado
    }

    /**
     * Remove um registro pelo valor
     * 
     * @param record Valor do registro a remover
     * @return true se removido, false se não encontrado
     * 
     * COMPLEXIDADE: O(n)
     * - Busca no index: O(1)
     * - Remoção do vector: O(n) pois precisa deslocar elementos
     * Note: erase no meio do vector é ineficiente. Em produção,
     * usar swap com último elemento para O(1) amortizado
     */
    bool removeRecord(const T& record) {
        auto it = index.find(record);
        if (it == index.end()) {
            return false;
        }

        size_t pos = it->second;
        
        // Swap com último elemento (otimização comum)
        if (pos != records.size() - 1) {
            std::swap(records[pos], records.back());
            index[records[pos]] = pos; // Atualiza índice do elemento movido
        }
        
        records.pop_back();
        index.erase(record);
        is_sorted = false;
        return true;
    }

    /**
     * Retorna o número total de registros
     * Complexidade: O(1) - vector mantém size internamente
     */
    size_t size() const {
        return records.size();
    }

    /**
     * Busca linear com acesso pelo índice hash
     * 
     * @param record Valor a procurar
     * @return Posição no vector, ou -1 se não encontrado
     * 
     * COMPLEXIDADE: O(1) em average
     * unordered_map usa hashing, então busca é O(1) em average,
     * mas pode degradar para O(n) em worst case (colisões)
     */
    int findByIndex(const T& record) const {
        auto it = index.find(record);
        return (it != index.end()) ? static_cast<int>(it->second) : -1;
    }

    /**
     * Busca binária em dados ordenados
     * 
     * @param target Valor a procurar
     * @return Posição no vector, ou -1 se não encontrado
     * 
     * COMPLEXIDADE: O(log n)
     * Reduz espaço de busca pela metade a cada iteração
     * Profundidade máxima: log₂(n)
     * Exemplo: n=1.000.000 -> máx 20 comparações
     * 
     * Pdatacache: Acesso sequencial em array é cache-efficient
     * Compare com unordered_map que pode ter cache misses
     * 
     * @pre Records devem estar ordenados (chamar sort() antes)
     */
    int binarySearch(const T& target) const {
        if (!is_sorted) {
            throw std::runtime_error("Dados não estão ordenados. Chame sort() primeiro.");
        }

        int left = 0, right = static_cast<int>(records.size()) - 1;

        while (left <= right) {
            int mid = left + (right - left) / 2; // Evita overflow
            
            if (records[mid] == target) {
                return mid;
            } else if (records[mid] < target) {
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }

        return -1; // Não encontrado
    }

    /**
     * Partição para QuickSort
     * 
     * COMPLEXIDADE: O(n)
     * - Uma única passagem pelos elementos
     * - Dois ponteiros convergem
     * 
     * ESTRATÉGIA DE PIVOT:
     * Usa "median-of-three" para evitar worst case O(n²)
     * Seleciona mediana entre: primeiro, meio e último elemento
     * Reduz chance de pivot ser elemento mínimo/máximo
     */
    int partition(int low, int high) {
        // Median-of-three para melhor pivot
        int mid = low + (high - low) / 2;
        
        if (records[mid] < records[low]) std::swap(records[low], records[mid]);
        if (records[high] < records[low]) std::swap(records[low], records[high]);
        if (records[mid] < records[high]) std::swap(records[mid], records[high]);
        
        std::swap(records[high], records[mid]); // Move pivot para fim

        T pivot = records[high];
        int i = low - 1;

        // Particiona: elementos < pivot à esquerda, >= pivot à direita
        for (int j = low; j < high; j++) {
            if (records[j] < pivot) {
                i++;
                std::swap(records[i], records[j]);
                
                // Atualiza índice hash com nova posição
                index[records[i]] = i;
                index[records[j]] = j;
            }
        }

        std::swap(records[i + 1], records[high]);
        index[records[i + 1]] = i + 1;
        index[pivot] = high;
        return i + 1;
    }

    /**
     * QuickSort recursivo com otimizações
     * 
     * COMPLEXIDADE:
     * - Average case: O(n log n)
     *   Cada nível de recursão processa n elementos
     *   Profundidade média: log n
     *   Total: n * log n
     * 
     * - Worst case: O(n²) 
     *   Pivot sempre é mínimo/máximo (partições desbalanceadas)
     *   Profundidade: n
     *   Evitamos com median-of-three
     * 
     * - Space complexity: O(log n) em recursão (call stack)
     * 
     * OTIMIZAÇÕES:
     * 1. Median-of-three pivot -> reduz chance de O(n²)
     * 2. Índice hash mantém posições atualizadas
     * 3. In-place sorting -> O(1) espaço extra
     * 
     * @param low Índice inicial
     * @param high Índice final (inclusive)
     */
    void quickSortHelper(int low, int high) {
        if (low < high) {
            int pi = partition(low, high);

            // Recursão na partição menor primeiro (reduz stack depth)
            if (pi - low < high - pi) {
                quickSortHelper(low, pi - 1);
                quickSortHelper(pi + 1, high);
            } else {
                quickSortHelper(pi + 1, high);
                quickSortHelper(low, pi - 1);
            }
        }
    }

    /**
     * Ordena todos os registros usando QuickSort customizado
     * 
     * COMPLEXIDADE: O(n log n) em average
     * 
     * QUANDO USAR:
     * - Grande volume de dados (quicksort é mais eficiente na prática)
     * - Quando binary search subsequente justifica O(n log n)
     * - Para datasets que caem no average case
     * 
     * COMPARAÇÃO:
     * - std::sort (intro sort):  use isso em código production
     * - QuickSort customizado:   demonstração educacional
     * - MergeSort:               estável, previsível O(n log n), O(n) space
     * 
     * @return Referência para permitir encadeamento
     */
    DataProcessor& sort() {
        if (records.empty()) {
            is_sorted = true;
            return *this;
        }

        quickSortHelper(0, static_cast<int>(records.size()) - 1);
        is_sorted = true;
        return *this;
    }

    /**
     * Busca todos os registros em range [min, max]
     * 
     * @param min Valor mínimo (inclusive)
     * @param max Valor máximo (inclusive)
     * @return Vector com registros no range
     * 
     * COMPLEXIDADE: 
     * - Se sorted: O(log n + k) onde k = número de resultados
     *   Busca binária: O(log n)
     *   Coleta resultados: O(k)
     * - Se não sorted: O(n) - scans linear
     * 
     * IMPLEMENTAÇÃO EDUCACIONAL:
     * Usando busca linear para simplicidade.
     * Em production: usar std::lower_bound + std::upper_bound
     */
    std::vector<T> rangeSearch(const T& min, const T& max) const {
        std::vector<T> results;

        if (is_sorted) {
            // Busca binária para encontrar início do range
            int start_pos = binarySearch(min);
            if (start_pos == -1) {
                // Encontra primeira posição >= min
                for (size_t i = 0; i < records.size(); i++) {
                    if (!(records[i] < min)) {
                        start_pos = i;
                        break;
                    }
                }
            }

            // Coleta elementos no range
            if (start_pos != -1) {
                for (size_t i = start_pos; i < records.size(); i++) {
                    if (!(max < records[i])) { // records[i] <= max
                        results.push_back(records[i]);
                    } else {
                        break; // Array sorted, pode parar
                    }
                }
            }
        } else {
            // Busca linear em dados não ordenados: O(n)
            for (const auto& record : records) {
                if (!(record < min) && !(max < record)) {
                    results.push_back(record);
                }
            }
        }

        return results;
    }

    /**
     * Retorna referência constante ao vector de registros
     * Complexidade: O(1)
     */
    const std::vector<T>& getRecords() const {
        return records;
    }

    /**
     * Imprime estatísticas de memória
     * 
     * ANÁLISE DE MEMÓRIA:
     * - Tamanho dos elementos: sizeof(T) * size()
     * - Capacidade alocada: sizeof(T) * capacity()
     * - Overhead do vector: tipicamente 24 bytes (3 ponteiros)
     * - Overhead do unordered_map: ~56 bytes + buckets
     * 
     * FÓRMULA DE BUCKET COUNT:
     * unordered_map aloca prima próxima de size
     * Load factor: size / bucket_count
     * Rehashing ocorre quando load_factor > max_load_factor (default ~1.0)
     */
    void printMemoryStats() const {
        std::cout << "\n=== ESTATÍSTICAS DE MEMÓRIA ===" << std::endl;
        std::cout << "Vector size: " << records.size() << std::endl;
        std::cout << "Vector capacity: " << records.capacity() << std::endl;
        std::cout << "Tamanho por elemento (bytes): " << sizeof(T) << std::endl;
        std::cout << "Memória usada (approx): " << 
                     (records.size() * sizeof(T)) / 1024.0 << " KB" << std::endl;
        std::cout << "Memória alocada (approx): " << 
                     (records.capacity() * sizeof(T)) / 1024.0 << " KB" << std::endl;
        std::cout << "Eficiência: " << 
                     (records.size() * 100.0 / records.capacity()) << "%" << std::endl;
        std::cout << "Index entries: " << index.size() << std::endl;
        std::cout << "Dados ordenados: " << (is_sorted ? "Sim" : "Não") << std::endl;
    }

    /**
     * Limpa todos os dados
     * Complexidade: O(n) - STL containers limpam automaticamente
     */
    void clear() {
        records.clear();
        index.clear();
        is_sorted = false;
    }
};

#endif // DATA_PROCESSOR_HPP
