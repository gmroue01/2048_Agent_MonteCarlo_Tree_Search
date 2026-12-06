#pragma once
// Interface utilisateur : affichage et lecture du clavier.
#include "2048.h"

void display(const State& s);
Action read_action();   // Windows uniquement (conio.h)
