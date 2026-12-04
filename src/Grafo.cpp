#include "Grafo.hpp"

#include <iostream>

#include <cstdlib>
#include <algorithm> // para manipular os dados, como em find()

using namespace std;

// construtor 
Grafo::Grafo(int n){
    if(n<0){
        cout<< "Erro: número de vértices informado inválido!" << endl;
        exit(1); 
    }

    numVertices = n;
    vAdjacente.resize(n); // n ou n-1 ? testar aqui 
}

// verificação para o índice 
void Grafo::validarVertice(int v) const {
    if (v < 0 || v >= numVertices) {
        cout << "erro:  vértice inválido!" << endl;
        exit(1);
    }
}


int Grafo::quantidadeArestas() const{
    return listaArestas.size();
}

int Grafo::quantidadeVertices() const {
    return numVertices;
}

bool Grafo::adicionarAresta(int u, int v){

    // validando 
    validarVertice(u);
    validarVertice(v);

      if (u == v) {
        cerr << "erro: laco nao permitido!" << endl;
        exit(1);
    }

    // veriifcando se a aresta ja existe;
    if (temAresta(u, v)) {
        return false;
    }

    // adicionamos o vértice v como vizinho de u adicionando ao final da 
    // lista vAdjacente, e adiciona na lista de arestas.
    vAdjacente[u].push_back(v);
    vAdjacente[v].push_back(u);

    listaArestas.push_back({u, v});

    return true;
    
}

    //  todas as arestas
    const vector<pair<int, int>>& Grafo::arestas() const {
        return listaArestas;
    }

    //  grau de um vértice
    int Grafo::grau(int v) const {
        validarVertice(v);
        return vAdjacente[v].size();
    }

       //  os vizinhos de um vértice
    const vector<int>& Grafo::vizinhos(int v) const {
        validarVertice(v);
        return vAdjacente[v];
    }

        // se existe areastas entre 2 vértices
        // ao validarmos, vemos se as arestas existem no grafo
   bool Grafo::temAresta(int u, int v) const {
    validarVertice(u);
    validarVertice(v);

    for (int i = 0; i < vAdjacente[u].size(); i++) {
        if (vAdjacente[u][i] == v) {
            return true;
        }
    }

    return false;
}

