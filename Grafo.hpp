#pragma once
#include <vector>
#include <utility> // para armazenar par de valores. 
using namespace std;

class Grafo { 
    private: 

        int numVertices;
        vector<pair<int, int>> listaArestas;

        // o vizinho de cada vértice senod armazenado
        vector<vector<int>> vAdjacente; 

        // verificando se o vértice existe no grafo
        void validarVertice(int v) const;

    public:
        Grafo( int n ); // construtor com n vértices

        int quantidadeVertices() const;
        int quantidadeArestas() const;

        bool adicionarAresta(int u, int v);

        // apenas para consultar conexões 
            // ver se usar por referência vai acabar sendo melhor
        const vector<int>& vizinhos(int v) const;
        const vector<pair<int, int>>& arestas() const;

        int grau(int v) const;
        bool temAresta(int u, int v) const; // entre 2 vértices 
    
}; 
