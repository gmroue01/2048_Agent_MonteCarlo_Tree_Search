#pragma once
// Agent : choisit une action à partir de l'état (implémenté dans mcts.cpp).
#include <random>

#include "2048.h"

struct MCTSParams {
    int iterations = 1000;     // nombre de simulations par coup
    int rollout_depth = 50;    // coups aléatoires max pendant un rollout
    double exploration = 1.41; // constante c de UCT
};

// Renvoie la meilleure action selon le MCTS, ou None si aucun coup n'est possible.
Action choose_action(const State& s, std::mt19937& rng, const MCTSParams& p = {});
