#include "MaxFolhas.hpp"
#include <vector>

using namespace std;

Solucao MaxFolhas::gulosoDeterministico(const Grafo& g) {
    int n = g.quantidadeVertices();
    Solucao sol(n);
    if (n <= 1) return sol;

    vector<bool> naArvore(n, false);

    int raiz = -1;
    int maiorGrau = 0;

    for (int i = 0; i < n; i++) {
        if (g.grau(i) > maiorGrau) {
            maiorGrau = g.grau(i);
            raiz = i;
        }
    }

    if (raiz == -1) return sol;

    naArvore[raiz] = true;
    int verticesNaArvore = 1;

    for (int w : g.vizinhos(raiz)) {
        if (!naArvore[w]) {
            naArvore[w] = true;
            sol.adicionarAresta(raiz, w);
            verticesNaArvore++;
        }
    }

    while (verticesNaArvore < n) {
        int melhorU = -1;
        int maxLivres = 0;

        for (int u = 0; u < n; u++) {
            if (naArvore[u]) {
                int livres = 0;
                for (int w : g.vizinhos(u)) {
                    if (!naArvore[w]) {
                        livres++;
                    }
                }
                if (livres > maxLivres) {
                    maxLivres = livres;
                    melhorU = u;
                }
            }
        }

        if (melhorU == -1) break;

        for (int w : g.vizinhos(melhorU)) {
            if (!naArvore[w]) {
                naArvore[w] = true;
                sol.adicionarAresta(melhorU, w);
                verticesNaArvore++;
            }
        }
    }

    return sol;
}