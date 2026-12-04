#include "Grafo.hpp"
#include <iostream>
#include <cstdlib>

using namespace std;

Grafo::Grafo(int n) {
    if (n < 0) {
        cout << "Erro: numero de vertices informado invalido!" << endl;
        exit(1);
    }
    numVertices = n;
    vAdjacente.resize(n);
}

void Grafo::validarVertice(int v) const {
    if (v < 0 || v >= numVertices) {
        cout << "Erro: vertice invalido (" << v << ")!" << endl;
        exit(1);
    }
}

int Grafo::quantidadeArestas() const {
    return static_cast<int>(listaArestas.size());
}

int Grafo::quantidadeVertices() const {
    return numVertices;
}

bool Grafo::adicionarAresta(int u, int v) {
    validarVertice(u);
    validarVertice(v);

    if (u == v || temAresta(u, v)) {
        return false;
    }

    vAdjacente[u].push_back(v);
    vAdjacente[v].push_back(u);
    listaArestas.push_back({u, v});

    return true;
}

const vector<pair<int, int>>& Grafo::arestas() const {
    return listaArestas;
}

int Grafo::grau(int v) const {
    validarVertice(v);
    return static_cast<int>(vAdjacente[v].size());
}

const vector<int>& Grafo::vizinhos(int v) const {
    validarVertice(v);
    return vAdjacente[v];
}

bool Grafo::temAresta(int u, int v) const {
    validarVertice(u);
    validarVertice(v);

    for (size_t i = 0; i < vAdjacente[u].size(); i++) {
        if (vAdjacente[u][i] == v) {
            return true;
        }
    }
    return false;
}