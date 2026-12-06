#pragma once
// Environnement : règles du jeu 2048 (implémentées dans game.cpp).
#include <random>
#include <vector>

#include "2048.h"

// Nouvelle partie : grille vide + deux tuiles aléatoires.
State reset(std::mt19937& rng);

// Joue l'action a : déplacement/fusion puis apparition d'une tuile si la grille a bougé.
// Renvoie la récompense (points gagnés par les fusions) et met à jour s.score.
int step(State& s, Action a, std::mt19937& rng, bool& moved);

// Actions (parmi Up, Down, Left, Right) qui modifient la grille.
std::vector<Action> legal_actions(const State& s);

bool is_win(const State& s);
bool is_terminal(const State& s);   // victoire ou plus aucun coup légal

// ---------------- Grille binaire (bitgrid.cpp) ----------------

// Conversions entre la grille normale et la grille binaire.
Grid_binary to_binary(const Grid& g);
Grid        to_grid(Grid_binary b);

// Outils internes de la grille binaire, exposés uniquement pour les tests.
// L'agent ne doit pas les utiliser : il passe par les fonctions ci-dessus.
namespace bitgrid {

// Une ligne = 16 bits = 4 exposants de 4 bits, la case 0 dans les bits de poids faible.
// Déplace la ligne vers la gauche ; score reçoit les points gagnés par les fusions.
std::uint16_t move_row_left(std::uint16_t row, int& score);

// Inverse l'ordre des 4 cases d'une ligne : [a, b, c, d] -> [d, c, b, a].
std::uint16_t reverse_row(std::uint16_t row);

// Même résultat que le calcul, mais lu dans les tables précalculées (rapide).
std::uint16_t table_left(std::uint16_t row, int& score);
std::uint16_t table_right(std::uint16_t row, int& score);

}  // namespace bitgrid
