#pragma once
// Données du jeu : grille, actions, état et score.
#include <array>
#include <cstdint>

inline constexpr int N = 4;
inline constexpr int WIN_TILE = 2048;

using Grid = std::array<std::array<int, N>, N>;
// Grille binaire : 16 cases x 4 bits. Chaque case stocke l'exposant de la tuile
// (0 = vide, 1 = 2, 2 = 4, ..., 11 = 2048). La case (r, c) commence au bit 4*(4*r + c).
using Grid_binary = std::uint64_t;


// Quit et None ne servent qu'à l'interface clavier : l'agent ne les choisit jamais.
enum Action { Up, Down, Left, Right, Quit, None };

inline constexpr std::array<Action, 4> MOVES = {Up, Down, Left, Right};

struct State {
    Grid grid{};
    int score = 0;
};

struct BitState {
    Grid_binary grid{};
    int score = 0;
};
