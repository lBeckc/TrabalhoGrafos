#include "Solucao.hpp"
#include <iostream>
#include <cstdlib>

using namespace std;

Solucao::Solucao(int n) {
    if (n < 0) {
        cout << "Erro: numero de vertices invalido!" << endl;
        exit(1);
    }
    numVertices = n;
    grauVertices.resize(n, 0);
}

int Solucao::quantidadeVertices() const {
    return numVertices;
}

int Solucao::quantidadeArestas() const {
    return static_cast<int>(listaArestas.size());
}

void Solucao::validarVertice(int v) const {
    if (v < 0 || v >= numVertices) {
        cout << "Erro: vertice invalido (" << v << ")!" << endl;
        exit(1);
    }
}

int Solucao::grau(int v) const {
    validarVertice(v);
    return grauVertices[v];
}

int Solucao::quantidadeFolhas() const {
    int folhas = 0;
    for (int i = 0; i < numVertices; i++) {
        if (grauVertices[i] == 1) {
            folhas++;
        }
    }
    return folhas;
}

const vector<Aresta>& Solucao::arestas() const {
    return listaArestas;
}

bool Solucao::adicionarAresta(int u, int v) {
    validarVertice(u);
    validarVertice(v);

    if (u == v) {
        return false;
    }

    for (size_t i = 0; i < listaArestas.size(); i++) {
        if ((listaArestas[i].u == u && listaArestas[i].v == v) ||
            (listaArestas[i].u == v && listaArestas[i].v == u)) {
            return false;
        }
    }

    Aresta novaAresta{u, v};
    listaArestas.push_back(novaAresta);

    grauVertices[u]++;
    grauVertices[v]++;

    return true;
}