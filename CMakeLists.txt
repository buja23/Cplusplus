cmake_minimum_required(VERSION 3.20)

project(DataProcessor
    VERSION 1.0
    DESCRIPTION "Data Processor - Advanced C++17 Algorithms and Data Structures"
    LANGUAGES CXX
)

# Configurações de C++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Modo de build padrão
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

message(STATUS "Build Type: ${CMAKE_BUILD_TYPE}")
message(STATUS "C++ Standard: ${CMAKE_CXX_STANDARD}")

# ============================================================================
# Configurações por Sistema Operacional e Compilador
# ============================================================================

# Diretórios
set(SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/src")
set(INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/include")

# Flags de compilação
if(MSVC)
    # Visual Studio / MSVC
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /W4 /WX /permissive-")
    set(CMAKE_CXX_FLAGS_DEBUG "/Od /Zi /MTd")
    set(CMAKE_CXX_FLAGS_RELEASE "/O2 /Ob2 /MT")
    
    message(STATUS "Compilador: MSVC")
    
elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU")
    # GCC
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Wpedantic")
    set(CMAKE_CXX_FLAGS_DEBUG "-g -O0")
    set(CMAKE_CXX_FLAGS_RELEASE "-O3 -march=native")
    
    message(STATUS "Compilador: GCC")
    
elseif(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    # Clang
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Wpedantic")
    set(CMAKE_CXX_FLAGS_DEBUG "-g -O0")
    set(CMAKE_CXX_FLAGS_RELEASE "-O3 -march=native")
    
    message(STATUS "Compilador: Clang")
    
else()
    message(STATUS "Compilador: Desconhecido")
endif()

# ============================================================================
# Definições de Projeto
# ============================================================================

# Lista de arquivos fonte
file(GLOB_RECURSE SOURCES "${SOURCE_DIR}/*.cpp")

message(STATUS "Arquivos fonte encontrados: ${SOURCES}")

# Cria executável principal
add_executable(${PROJECT_NAME} ${SOURCES})

# Includes
target_include_directories(${PROJECT_NAME} PRIVATE ${INCLUDE_DIR})

# ============================================================================
# Informações de Build
# ============================================================================

# Exibe configurações
message(STATUS "==========================================")
message(STATUS "  Projeto: ${PROJECT_NAME} v${PROJECT_VERSION}")
message(STATUS "  Descrição: ${PROJECT_DESCRIPTION}")
message(STATUS "  Diretório fonte: ${SOURCE_DIR}")
message(STATUS "  Diretório include: ${INCLUDE_DIR}")
message(STATUS "==========================================")

# Define output directory
set_target_properties(${PROJECT_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

# ============================================================================
# Targets Customizados
# ============================================================================

# Target para rodar o programa
add_custom_target(run
    COMMAND ${CMAKE_BINARY_DIR}/bin/${PROJECT_NAME}
    DEPENDS ${PROJECT_NAME}
    COMMENT "Executando o programa...")

# Target para limpar
add_custom_target(clean-build
    COMMAND ${CMAKE_COMMAND} -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/CleanBuild.cmake"
    COMMENT "Limpando arquivos de build...")

# ============================================================================
# Instalação (opcional)
# ============================================================================

# Para instalar o executável no sistema
install(TARGETS ${PROJECT_NAME}
    RUNTIME DESTINATION bin
)

install(DIRECTORY ${INCLUDE_DIR}/
    DESTINATION include
)

# ============================================================================
# Sumário
# ============================================================================

message(STATUS "")
message(STATUS "✅ Build configurado com sucesso!")
message(STATUS "")
message(STATUS "Próximos passos:")
message(STATUS "  mkdir build && cd build")
message(STATUS "  cmake ..")
message(STATUS "  cmake --build . --config Release")
message(STATUS "  cmake --build . --target run")
message(STATUS "")
message(STATUS "OU (com make):")
message(STATUS "  mkdir build && cd build")
message(STATUS "  cmake ..")
message(STATUS "  make")
message(STATUS "  make run")
message(STATUS "")
