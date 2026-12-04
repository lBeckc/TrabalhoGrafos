
#include "Grafo.hpp"

#include <iostream>
#include <cassert> // funcionando como um assertEquals() para os testes 

using namespace std;

int main(){
    Grafo g(4);

    // assert deve avaliar de acordo com o valor esperado.

    assert(g.adicionarAresta(0, 1));
    assert(g.adicionarAresta(0, 2));
    assert(g.adicionarAresta(1, 2));
    assert(g.adicionarAresta(2, 3)); 

    assert(g.quantidadeVertices() == 4);
    assert(g.quantidadeArestas() == 4);

    // graus
    assert(g.grau(0) == 2);
    assert(g.grau(1) == 2);
    assert(g.grau(2) == 3);
    assert(g.grau(3) == 1);

    //  existencia de arestas
    assert(g.temAresta(0, 1));
    assert(g.temAresta(2, 3));
    assert(!g.temAresta(0, 3));

    // verificando vizinhos
    assert(g.vizinhos(0).size() == 2);
    assert(g.vizinhos(2).size() == 3);

    cout << "sucesso fi!" << endl;

    return 0;
}
