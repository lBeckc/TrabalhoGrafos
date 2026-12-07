#pragma once
#include "Grafo.hpp"
#include "Solucao.hpp"
#include <vector>

using namespace std;

class MaxFolhas {
public:
    Solucao gulosoDeterministico(const Grafo& g);
    // Solucao gulosoRandomizado(const Grafo& g, double alpha);
    Solucao gulosoRandomizado(const Grafo& g, double alpha, size_t numIter = 1);
    Solucao gulosoRadomizadoReativo(const Grafo& g, vector<double> alphas, size_t numIter, size_t bloco, double delta);
};