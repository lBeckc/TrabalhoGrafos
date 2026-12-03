# Usando C++17, cabeçalhos em include e arquivos cpp em src
# O executável será chamado TrabalhoGrafos

cmake_minimum_required(VERSION 3.16)

project(TrabalhoGrafos)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

file(GLOB SOURCES "src/*.cpp")

add_executable(TrabalhoGrafos ${SOURCES})