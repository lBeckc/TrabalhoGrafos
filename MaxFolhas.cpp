#include "MaxFolhas.hpp"
#include <stdexcept>
#include <cmath>
#include <vector>

#include <algorithm>
#include <cstdlib>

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


size_t indiceAleatorio(const vector<double>& pesos) {
    double somaPesos = 0.0;
    for (double peso : pesos) {
        somaPesos += peso;
    }

    double r = static_cast<double>(rand()) / RAND_MAX * somaPesos;
    double acumulado = 0.0;

    for (size_t i = 0; i < pesos.size(); ++i) {
        acumulado += pesos[i];
        if (r <= acumulado) {
            return i;
        }
    }

    return pesos.size() - 1;
}

void atualizarProbabilidades(vector<double>& probabilidades, const vector<double>& medias, const int melhorResultado, const double delta = 1.0) {

    vector<double> q(medias.size(), 0.0);
    double somaQ = 0.0;

    for (size_t i = 0; i < probabilidades.size(); ++i) {
        q[i] = pow(medias[i] / melhorResultado, delta);
        somaQ += q[i];
    }

    for (size_t i = 0; i < probabilidades.size(); ++i) {
        probabilidades[i] = q[i] / somaQ;
    }
}


Solucao MaxFolhas::gulosoRadomizadoReativo(const Grafo& g, vector<double> alphas, size_t numIter, size_t bloco, double delta = 1.0) {
    if (alphas.empty()) {
        throw invalid_argument("alphas não pode ser vazio.");
    }
    if (numIter == 0 || bloco == 0) {
        throw invalid_argument("numIter e bloco devem ser maiores que zero.");
    }

    Solucao melhorSolucao(g.quantidadeVertices());
    int melhorResultado = melhorSolucao.quantidadeFolhas();

    vector<double> probabilidades(alphas.size(), 1.0 / alphas.size());
    vector<double> medias(alphas.size(), melhorResultado);
    vector<size_t> contagens(alphas.size(), 0);

    for (size_t i = 0; i < numIter; ++i) {
        if (i > 0 && i % bloco == 0) {
            atualizarProbabilidades(probabilidades, medias, melhorResultado, delta);
        }

        size_t indice = indiceAleatorio(probabilidades);
        double alpha = alphas[indice];

        Solucao solTemp = gulosoRandomizado(g, alpha);
        int resultadoTemp = solTemp.quantidadeFolhas();

        size_t n = contagens[indice];
        medias[indice] = (medias[indice] * n + resultadoTemp) / static_cast<double>(n + 1);
        contagens[indice]++;

        if (resultadoTemp > melhorResultado) {
            melhorResultado = resultadoTemp;
            melhorSolucao = solTemp;
        }
    }

    return melhorSolucao;
}


// dados para o randomizado 

Solucao MaxFolhas::gulosoRandomizado(const Grafo& g, double alpha, size_t numIter) {
    if (alpha < 0.0 || alpha > 1.0) {
        throw invalid_argument("alpha deve estar entre 0 e 1.");
    }

    Solucao melhorSolucao(g.quantidadeVertices());

    for (size_t iter = 0; iter < numIter; iter++) {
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

        if (raiz == -1) break;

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
            vector<pair<int, int>> candidatos;

            for (int u = 0; u < n; u++) {
                if (naArvore[u]) {
                    int livres = 0;

                    for (int w : g.vizinhos(u)) {
                        if (!naArvore[w]) {
                            livres++;
                        }
                    }

                    if (livres > 0) {
                        candidatos.push_back({livres, u});
                    }
                }
            }

            if (candidatos.empty()) break;

            sort(candidatos.begin(), candidatos.end(),
                [](const pair<int, int>& a, const pair<int, int>& b) {
                    return a.first > b.first;
                });

            int k = max(1, static_cast<int>(ceil(alpha * candidatos.size())));

            
            int indice = rand() % k;

            int escolhido = candidatos[indice].second;

            for (int w : g.vizinhos(escolhido)) {
                if (!naArvore[w]) {
                    naArvore[w] = true;
                    sol.adicionarAresta(escolhido, w);
                    verticesNaArvore++;
                }
            }
        }

        if (iter == 0 || sol.quantidadeFolhas() > melhorSolucao.quantidadeFolhas()) {
            melhorSolucao = sol;
        }
    }

    return melhorSolucao;
}
