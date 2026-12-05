CXX = g++
CXXFLAGS = -O3 -Wall

all: programa

programa: main.cpp Grafo.cpp Solucao.cpp MaxFolhas.cpp Grafo.hpp Solucao.hpp MaxFolhas.hpp
	$(CXX) $(CXXFLAGS) main.cpp Grafo.cpp Solucao.cpp MaxFolhas.cpp -o programa

clean:
	rm -f programa teste_grafo teste_solucao
