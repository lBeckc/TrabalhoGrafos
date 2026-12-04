CXX = g++
CXXFLAGS = -O3 -Wall

all: teste_grafo teste_solucao

teste_grafo: Grafo.cpp testarTADGrafo.cpp Grafo.hpp
$(CXX) $(CXXFLAGS) Grafo.cpp testarTADGrafo.cpp -o teste_grafo

teste_solucao: Solucao.cpp testarTADSolucao.cpp Solucao.hpp
$(CXX) $(CXXFLAGS) Solucao.cpp testarTADSolucao.cpp -o teste_solucao

programa: main.cpp Grafo.cpp Solucao.cpp Grafo.hpp Solucao.hpp
$(CXX) $(CXXFLAGS) main.cpp Grafo.cpp Solucao.cpp -o programa

clean:
rm -f teste_grafo teste_solucao programa
