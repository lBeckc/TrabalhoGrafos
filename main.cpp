#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <queue>
#include <chrono>
#include <iomanip>
#include "Grafo.hpp"
#include "Solucao.hpp"
#include "MaxFolhas.hpp"

using namespace std;

bool verificarSolucao(const Grafo& g, const Solucao& sol) {
    int n = g.quantidadeVertices();
    const auto& arestasSol = sol.arestas();

    if (static_cast<int>(arestasSol.size()) != n - 1) {
        return false;
    }

    vector<vector<int>> adj(n);
    for (const auto& a : arestasSol) {
        if (!g.temAresta(a.u, a.v)) {
            return false;
        }
        adj[a.u].push_back(a.v);
        adj[a.v].push_back(a.u);
    }

    vector<bool> visitado(n, false);
    queue<int> fila;
    visitado[0] = true;
    fila.push(0);
    int alcancados = 1;

    while (!fila.empty()) {
        int u = fila.front();
        fila.pop();
        for (int v : adj[u]) {
            if (!visitado[v]) {
                visitado[v] = true;
                alcancados++;
                fila.push(v);
            }
        }
    }

    return alcancados == n;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cerr << "Uso: " << argv[0] << " <caminho_da_instancia>\n";
        return 1;
    }

    ifstream file(argv[1]);
    if (!file.is_open()) {
        cerr << "Erro ao abrir o arquivo: " << argv[1] << "\n";
        return 1;
    }

    string rotulo, linhaCabecalho;
    int numVertices = 0, numArestas = 0;

    if (!(file >> rotulo >> numVertices >> rotulo >> numArestas)) {
        cerr << "Erro ao ler V e E do arquivo.\n";
        return 1;
    }
    getline(file, linhaCabecalho);
    getline(file, linhaCabecalho);

    Grafo g(numVertices);
    string edgeId;
    int u, v;

    for (int i = 0; i < numArestas; i++) {
        if (!(file >> edgeId >> u >> v)) break;
        g.adicionarAresta(u - 1, v - 1);
    }
    file.close();

    MaxFolhas solver;

    auto t0 = chrono::high_resolution_clock::now();
    Solucao sol = solver.gulosoDeterministico(g);
    auto t1 = chrono::high_resolution_clock::now();
    double tempoMs = chrono::duration<double, milli>(t1 - t0).count();

    bool valida = verificarSolucao(g, sol);

    cout << fixed << setprecision(2);
    cout << "Instancia: " << argv[1]
         << " | V: " << g.quantidadeVertices()
         << " | E: " << g.quantidadeArestas()
         << " | Folhas: " << sol.quantidadeFolhas()
         << " | Valida: " << (valida ? "SIM" : "NAO")
         << " | Tempo: " << tempoMs << " ms\n";

    return 0;
}