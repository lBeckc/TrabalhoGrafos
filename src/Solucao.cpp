
#include "Solucao.hpp"

#include <iostream>
#include <cstdlib>

using namespace std;

// constr
Solucao::Solucao(int n){
    if(n < 0) {
        cout << "erro: numero de vertices invalidos!" <<endl;
        exit(1);
    }

    numVertices = n;
    grauVertices.resize(n, 0);
}

int Solucao::quantidadeVertices() const { 
    return numVertices;
}

int Solucao::quantidadeArestas() const{
    return listaArestas.size();
}

// verificando se ele existe 
void Solucao::validarVertice(int v) const { 
    if ( v < 0 || v >= numVertices ){
        cout << "erro: vertice inválido!" << endl;
        exit(1);
    }
}

// grau de um vértice
int Solucao::grau(int v) const {
    validarVertice(v);
    return grauVertices[v];
}

// quantidade de folhas
int Solucao::quantidadeFolhas() const {
    int folhas = 0;

    for (int i = 0; i < numVertices; i++) {
        if (grauVertices[i] == 1) {
            folhas++;
        }
    }

    return folhas;
}

// todas as arestas
const vector<Aresta>& Solucao::arestas() const {
    return listaArestas;
}

// ----------------------------------------------------
// ver melhor o funcionamento. Não consegui implementá-la bem

// adicionando aresta
bool Solucao::adicionarAresta(int u, int v) {
    validarVertice(u);
    validarVertice(v);

    if (u == v) {
        return false;
    }

    for (int i = 0; i < listaArestas.size(); i++) {
        if ((listaArestas[i].u == u && listaArestas[i].v == v) ||
            (listaArestas[i].u == v && listaArestas[i].v == u)) {
            return false;
        }
    }

    Aresta novaAresta;
    novaAresta.u = u;
    novaAresta.v = v;

    listaArestas.push_back(novaAresta);

    grauVertices[u]++;
    grauVertices[v]++;

    return true;
}
