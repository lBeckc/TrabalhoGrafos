#pragma once
#include <vector>

using namespace std;

struct Aresta {
    int u;
    int v;
};

class Solucao {
private:
    int numVertices;
    vector<int> grauVertices;
    vector<Aresta> listaArestas;

    void validarVertice(int v) const;

public:
    Solucao() : numVertices(0) {}
    Solucao(int n);

    int quantidadeVertices() const;
    int quantidadeArestas() const;

    int quantidadeFolhas() const;
    int grau(int v) const;

    const vector<Aresta>& arestas() const;
    bool adicionarAresta(int u, int v);
};