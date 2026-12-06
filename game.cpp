// Environnement : implémentation des règles du jeu 2048 (interface dans env.h).
#include "env.h"

#include <utility>
#include <vector>

namespace {   // fonctions internes : invisibles hors de ce fichier

int moveRight(Grid& g, bool& moved) {
    int score = 0;
    moved = false;
    for (int r = 0; r < N; ++r) {
        int tmp[N] = {0, 0, 0, 0};
        int n = 0;
        for (int c = N - 1; c >= 0; --c)
            if (g[r][c] != 0) tmp[n++] = g[r][c];

        int out[N] = {0, 0, 0, 0};
        int k = 0;
        for (int i = 0; i < n;) {
            if (i + 1 < n && tmp[i] == tmp[i + 1]) {
                out[k++] = 2 * tmp[i];
                score += 2 * tmp[i];
                i += 2;
            } else {
                out[k++] = tmp[i++];
            }
        }

        for (int c = N - 1, i = 0; c >= 0; --c, ++i) {
            if (g[r][c] != out[i]) moved = true;
            g[r][c] = out[i];
        }
    }
    return score;
}

int moveLeft(Grid& g, bool& moved) {
    int score = 0;
    moved = false;
    for (int r = 0; r < N; ++r) {
        int tmp[N] = {0, 0, 0, 0};
        int n = 0;
        for (int c = 0; c < N; ++c)
            if (g[r][c] != 0) tmp[n++] = g[r][c];

        int out[N] = {0, 0, 0, 0};
        int k = 0;
        for (int i = 0; i < n;) {
            if (i + 1 < n && tmp[i] == tmp[i + 1]) {
                out[k++] = 2 * tmp[i];
                score += 2 * tmp[i];
                i += 2;
            } else {
                out[k++] = tmp[i++];
            }
        }

        for (int c = 0; c < N; ++c) {
            if (g[r][c] != out[c]) moved = true;
            g[r][c] = out[c];
        }
    }
    return score;
}

int moveUp(Grid& g, bool& moved) {
    int score = 0;
    moved = false;
    for (int c = 0; c < N; ++c) {
        int tmp[N] = {0, 0, 0, 0};
        int n = 0;
        for (int r = 0; r < N; ++r)
            if (g[r][c] != 0) tmp[n++] = g[r][c];

        int out[N] = {0, 0, 0, 0};
        int k = 0;
        for (int i = 0; i < n;) {
            if (i + 1 < n && tmp[i] == tmp[i + 1]) {
                out[k++] = 2 * tmp[i];
                score += 2 * tmp[i];
                i += 2;
            } else {
                out[k++] = tmp[i++];
            }
        }

        for (int r = 0; r < N; ++r) {
            if (g[r][c] != out[r]) moved = true;
            g[r][c] = out[r];
        }
    }
    return score;
}

int moveDown(Grid& g, bool& moved) {
    int score = 0;
    moved = false;
    for (int c = 0; c < N; ++c) {
        int tmp[N] = {0, 0, 0, 0};
        int n = 0;
        for (int r = N - 1; r >= 0; --r)
            if (g[r][c] != 0) tmp[n++] = g[r][c];

        int out[N] = {0, 0, 0, 0};
        int k = 0;
        for (int i = 0; i < n;) {
            if (i + 1 < n && tmp[i] == tmp[i + 1]) {
                out[k++] = 2 * tmp[i];
                score += 2 * tmp[i];
                i += 2;
            } else {
                out[k++] = tmp[i++];
            }
        }

        for (int r = N - 1, i = 0; r >= 0; --r, ++i) {
            if (g[r][c] != out[i]) moved = true; 
            g[r][c] = out[i];
        }
    }
    return score;
}

int playmove(Grid& g, Action a, bool& moved) {
    switch (a) {
        case Up:    return moveUp(g, moved);
        case Down:  return moveDown(g, moved);
        case Left:  return moveLeft(g, moved);
        case Right: return moveRight(g, moved);
        default:    moved = false; return 0;
    }
}

void spawn_tile(Grid& g, std::mt19937& rng) {
    std::vector<std::pair<int, int>> empties;
    for (int r = 0; r < N; ++r)
        for (int c = 0; c < N; ++c)
            if (g[r][c] == 0) empties.push_back({r, c});
    if (empties.empty()) return;

    std::uniform_int_distribution<int> pick(0, int(empties.size()) - 1);
    auto [r, c] = empties[pick(rng)];

    std::bernoulli_distribution is_two(0.9);
    g[r][c] = is_two(rng) ? 2 : 4;
}

bool grid_is_win(const Grid& g) {
    for (const auto& row : g)
        for (int v : row)
            if (v >= WIN_TILE) return true;
    return false;
}

}  // namespace

// ---------------- Interface de l'environnement ----------------

State reset(std::mt19937& rng) {
    State s;
    spawn_tile(s.grid, rng);
    spawn_tile(s.grid, rng);
    return s;
}

int step(State& s, Action a, std::mt19937& rng, bool& moved) {
    int reward = playmove(s.grid, a, moved);
    if (moved) spawn_tile(s.grid, rng);
    s.score += reward;
    return reward;
}

std::vector<Action> legal_actions(const State& s) {
    std::vector<Action> actions;
    for (Action a : MOVES) {
        Grid copy = s.grid;          // on teste sur une copie : la vraie grille ne bouge pas
        bool moved = false;
        playmove(copy, a, moved);
        if (moved) actions.push_back(a);
    }
    return actions;
}

bool is_win(const State& s) { return grid_is_win(s.grid); }

bool is_terminal(const State& s) {
    return is_win(s) || legal_actions(s).empty();
}
