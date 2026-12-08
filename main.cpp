#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <queue>
#include <chrono>
#include <iomanip>
#include <cstdlib>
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

    //MaxFolhas solver;

    // auto t0 = chrono::high_resolution_clock::now();

    // Solucao sol = solver.gulosoDeterministico(g);
    
    // reaizando teste de funcionamento do randomizado
    // com a instancia dada, alpha e o numero de interações.
    // Solucao sol = solver.gulosoRandomizado(g, 0.5, 30);

    // INTERFACE 
    MaxFolhas solver;

        int opcao;
        Solucao sol(g.quantidadeVertices());

        cout << "\n------------ Árvore Geradora de Máximo de Folhas --------------\n";
        cout << "\n1 - Guloso deterministico\n";
        cout << "2 - Guloso randomizado\n";
        cout << "3 - Guloso randomizado reativo\n";
        cout << "\nEscolha o algoritmo:";
        cin >> opcao;

        auto t0 = chrono::high_resolution_clock::now();
		
		unsigned int semente = static_cast<unsigned int>(
			chrono::high_resolution_clock::now().time_since_epoch().count()
		);
		srand(semente);

        switch (opcao) {
            case 1:
                sol = solver.gulosoDeterministico(g);
                break;

            case 2: {
                double alpha;
                int numIter;

                cout << "Informe o alpha: ";
                cin >> alpha;

                cout << "Informe o numero de construcoes: ";
                cin >> numIter;

                sol = solver.gulosoRandomizado(g, alpha, numIter);
                break;
            }

            case 3: {

            int quantidadeAlphas;
            vector<double> alphas;
            size_t numIter, bloco;

            cout << "Informe quantos valores de alpha serão usados: ";
            cin >> quantidadeAlphas;

            for (int i = 0; i < quantidadeAlphas; i++) {
                double alpha;
                cout << "Informe o alpha " << i + 1 << ": ";
                cin >> alpha;
                alphas.push_back(alpha);
            }

            cout << "Informe o numero de iteracoes: ";
            cin >> numIter;

            cout << "Informe o tamanho do bloco: ";
            cin >> bloco;

            sol = solver.gulosoRadomizadoReativo(g, alphas, numIter, bloco, 1.0);
            break;
        }

            default:
                cerr << "Opcao invalida!\n";
                return 1;
        }


    // medição de tempo de execução do algoritmo 
    auto t1 = chrono::high_resolution_clock::now();
    double tempoMs = chrono::duration<double, milli>(t1 - t0).count();

    // verificando as soluções
    bool valida = verificarSolucao(g, sol);

    cout << fixed << setprecision(2);
    cout << "\nInstancia: " << argv[1]
         << " | V: " << g.quantidadeVertices()
         << " | E: " << g.quantidadeArestas()
         << " | Folhas: " << sol.quantidadeFolhas()
         << " | Valida: " << (valida ? "SIM" : "NAO")
		 << " | Semente: " << semente
         << " | Tempo: " << tempoMs << " ms\n";
        

    return 0;
}