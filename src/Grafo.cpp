#include "Grafo.hpp"

#include <iostream>

#include "cstdlib"
#include <algorithm> // para manipular os dados, como em find()

using namespace std;

// construtor 
Grafo::Grafo(int n){
    if(n<0){
        cout<< "Erro: número de vértices informado inválido!";
        exit(1); 
    }

    numVertices = n;
    vadjacente.resize(n); // n ou n-1 ? testar aqui 
}

void Grafo::validarVertice(int v) const {
    if (v < 0 || v >= numVertices) {
        
    }
}