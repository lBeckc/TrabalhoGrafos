#include "Solucao.hpp"

#include <iostream>
#include <cassert>

using namespace std;

int main() {
    Solucao s(4);

    assert(s.quantidadeVertices() == 4);
    assert(s.quantidadeArestas() == 0);

    // adicionando arestas
    assert(s.adicionarAresta(0, 1));
    assert(s.adicionarAresta(0, 2));
    assert(s.adicionarAresta(2, 3));

    // vendo se bate
    assert(s.quantidadeArestas() == 3);

    // graus
    assert(s.grau(0) == 2);
    assert(s.grau(1) == 1);
    assert(s.grau(2) == 2);
    assert(s.grau(3) == 1);

    // verificando folhas (vertices com grau  1)
    // aqui esperamos 2 folhas 
    assert(s.quantidadeFolhas() == 2);

    cout << "Teste da Solucao deu sucesso!" << endl;

    return 0;
}