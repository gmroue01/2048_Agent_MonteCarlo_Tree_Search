// Environnement version grille binaire (interface dans env.h).
#include "env.h"

namespace {

// Position du premier bit de la case (r, c).
int shift_of(int r, int c) { return 4 * (N * r + c); }

// Valeur de la tuile -> exposant (0 -> 0, 2 -> 1, 4 -> 2, ...).
int to_exponent(int value) {
    int e = 0;
    while (value > 1) {
        value /= 2;
        ++e;
    }
    return e;
}

// Exposant -> valeur de la tuile (0 -> 0, 1 -> 2, 2 -> 4, ...).
int to_value(int e) { return e == 0 ? 0 : 1 << e; }

}  // namespace

Grid_binary to_binary(const Grid& g) {
    Grid_binary b = 0;
    for (int r = 0; r < N; ++r)
        for (int c = 0; c < N; ++c)
            // conversion en 64 bits AVANT le décalage, sinon débordement au-delà de 32 bits
            b |= Grid_binary(to_exponent(g[r][c])) << shift_of(r, c);
    return b;
}

Grid to_grid(Grid_binary b) {
    Grid g{};
    for (int r = 0; r < N; ++r)
        for (int c = 0; c < N; ++c)
            g[r][c] = to_value(int((b >> shift_of(r, c)) & 0xF));
    return g;
}

// ---------------- Déplacement d'une ligne ----------------

std::uint16_t bitgrid::move_row_left(std::uint16_t row, int& score) {
    score = 0;

    // 1. Extraire les exposants non nuls (ce qui tasse déjà vers la gauche)
    int tmp[N] = {0, 0, 0, 0};
    int n = 0;
    for (int i = 0; i < N; ++i) {
        int e = (row >> (4 * i)) & 0xF;
        if (e != 0) tmp[n++] = e;
    }

    // 2. Fusionner les paires égales, de gauche à droite (une seule fusion par tuile)
    int out[N] = {0, 0, 0, 0};
    int k = 0;
    for (int i = 0; i < n;) {
        // e < 15 : 15 + 1 = 16 ne tiendrait pas dans 4 bits (tuile 65536, jamais atteinte)
        if (i + 1 < n && tmp[i] == tmp[i + 1] && tmp[i] < 15) {
            out[k++] = tmp[i] + 1;
            score += 1 << (tmp[i] + 1);
            i += 2;
        } else {
            out[k++] = tmp[i++];
        }
    }

    // 3. Recomposer la ligne sur 16 bits
    std::uint16_t result = 0;
    for (int i = 0; i < N; ++i)
        result |= std::uint16_t(out[i] << (4 * i));
    return result;
}

std::uint16_t bitgrid::reverse_row(std::uint16_t row) {
    return std::uint16_t(((row & 0x000F) << 12) |   // case 0 -> case 3
                         ((row & 0x00F0) << 4)  |   // case 1 -> case 2
                         ((row & 0x0F00) >> 4)  |   // case 2 -> case 1
                         ((row & 0xF000) >> 12));   // case 3 -> case 0
}

// ---------------- Tables précalculées ----------------

namespace {

constexpr int ROWS = 1 << 16;   // 65 536 lignes possibles

struct RowTables {
    std::uint16_t left[ROWS];        // ligne après un déplacement à gauche
    std::uint16_t right[ROWS];       // ligne après un déplacement à droite
    int score_left[ROWS];            // points gagnés à gauche
    int score_right[ROWS];           // points gagnés à droite
};

RowTables build_tables() {
    RowTables t{};
    for (int r = 0; r < ROWS; ++r) {
        std::uint16_t row = std::uint16_t(r);
        t.left[r] = bitgrid::move_row_left(row, t.score_left[r]);

        // Droite = inverser, déplacer à gauche, ré-inverser.
        std::uint16_t rev = bitgrid::reverse_row(row);
        t.right[r] = bitgrid::reverse_row(bitgrid::move_row_left(rev, t.score_right[r]));
    }
    return t;
}

// Construites une seule fois, au démarrage du programme (avant main).
const RowTables TABLES = build_tables();

}  // namespace

std::uint16_t bitgrid::table_left(std::uint16_t row, int& score) {
    score = TABLES.score_left[row];
    return TABLES.left[row];
}

std::uint16_t bitgrid::table_right(std::uint16_t row, int& score) {
    score = TABLES.score_right[row];
    return TABLES.right[row];
}
