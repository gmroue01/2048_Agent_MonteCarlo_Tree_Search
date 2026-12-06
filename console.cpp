#include "console.h"

#include <conio.h>
#include <iomanip>
#include <iostream>
#include <string>

void display(const State& s) {
    const Grid& g = s.grid;
    const std::string line = "+------+------+------+------+";
    std::cout << line << "\n";
    for (int i = 0; i < N; ++i) {
        std::cout << "|";
        for (int j = 0; j < N; ++j) {
            if (g[i][j] == 0) std::cout << "      |";
            else std::cout << std::setw(5) << g[i][j] << " |";
        }
        std::cout << "\n" << line << "\n";
    }
    std::cout << "Score : " << s.score << "\n";
}

Action read_action() {
    int ch = _getch();
    if (ch == 0 || ch == 224) {           // flèches
        switch (_getch()) {
            case 72: return Up;
            case 80: return Down;
            case 75: return Left;
            case 77: return Right;
            default: return None;
        }
    }
    switch (ch) {                         // ZQSD, Échap, x
        case 'z': case 'Z': return Up;
        case 's': case 'S': return Down;
        case 'q': case 'Q': return Left;
        case 'd': case 'D': return Right;
        case 27:  case 'x': return Quit;
        default:            return None;
    }
}
