cmake_minimum_required(VERSION 3.15)
project(takoyaki_fast CXX)

# Define o padrão do C++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Encontra o pacote da Raylib instalado no sistema
find_package(raylib REQUIRED)

# Coleta automaticamente todos os arquivos .cpp e .hpp na pasta src/
file(GLOB_RECURSE SOURCES "src/*.cpp" "src/*.hpp")

# Define o executável do seu projeto
add_executable(${PROJECT_NAME} ${SOURCES})

# Inclui os diretórios de cabeçalho do seu próprio projeto
target_include_directories(${PROJECT_NAME} PRIVATE src)

# Vincula a Raylib (e suas dependências internas) ao seu executável
target_link_libraries(${PROJECT_NAME} PRIVATE raylib)
