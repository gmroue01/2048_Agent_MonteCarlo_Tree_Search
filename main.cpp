
#include <iostream>
#include <random>

#include "2048.h"
#include "console.h"

int main() {
    std::mt19937 rng(std::random_device{}());
    Grid g = new_game(rng);
    int score = 0;

    while (!is_terminal(g)) {
        display(g, score);
        Action a = read_action();
        if (a == Quit) return 0;
        if (a == None) continue;

        bool moved = false;
        score += playmove(g, a, moved);
        if (!moved) continue;
        spawn_tile(g, rng);            
    }

    display(g, score);
    std::cout << (is_win(g) ? "Gagne !" : "Perdu.") << "\n";
    return 0;                          
}
