// Agent MCTS (interface dans agent.h).
// Le modèle utilisé pour simuler est l'environnement (env.h).
// MCTS "open-loop" : l'arbre porte sur les séquences d'actions ; l'aléa
// (apparition des tuiles) est re-tiré à chaque simulation depuis la racine.
#include "agent.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <memory>
#include <vector>

#include "env.h"

namespace {

struct Node {
    int visits = 0;
    double total_reward = 0.0;
    std::array<std::unique_ptr<Node>, 4> children;   // indexé par Up, Down, Left, Right
};

double uct(const Node& parent, const Node& child, double max_reward, double c) {
    double mean = child.total_reward / child.visits / max_reward;   // normalisé dans [0, 1]
    return mean + c * std::sqrt(std::log(double(parent.visits)) / child.visits);
}

// Rollout : coups aléatoires jusqu'à la fin de partie ou la profondeur max.
void rollout(State& s, std::mt19937& rng, int depth) {
    for (int d = 0; d < depth && !is_terminal(s); ++d) {
        std::vector<Action> acts = legal_actions(s);
        std::uniform_int_distribution<size_t> pick(0, acts.size() - 1);
        bool moved = false;
        step(s, acts[pick(rng)], rng, moved);
    }
}

}  // namespace

Action choose_action(const State& root_state, std::mt19937& rng, const MCTSParams& p) {
    std::vector<Action> root_actions = legal_actions(root_state);
    if (root_actions.empty()) return None;
    if (root_actions.size() == 1) return root_actions[0];

    Node root;
    double max_reward = 1.0;

    for (int it = 0; it < p.iterations; ++it) {
        State s = root_state;
        Node* node = &root;
        std::vector<Node*> path{node};

        // 1. Sélection (UCT) + 2. Expansion d'un seul nouveau nœud
        while (!is_terminal(s)) {
            std::vector<Action> acts = legal_actions(s);
            Action chosen = None;
            bool expanded = false;

            for (Action a : acts) {
                if (!node->children[a]) {
                    node->children[a] = std::make_unique<Node>();
                    chosen = a;
                    expanded = true;
                    break;
                }
            }
            if (!expanded) {
                double best = -std::numeric_limits<double>::infinity();
                for (Action a : acts) {
                    double v = uct(*node, *node->children[a], max_reward, p.exploration);
                    if (v > best) { best = v; chosen = a; }
                }
            }

            bool moved = false;
            step(s, chosen, rng, moved);
            node = node->children[chosen].get();
            path.push_back(node);
            if (expanded) break;
        }

        // 3. Simulation
        rollout(s, rng, p.rollout_depth);

        // 4. Rétropropagation : récompense = points gagnés depuis la racine
        double reward = s.score - root_state.score;
        max_reward = std::max(max_reward, reward);
        for (Node* n : path) {
            n->visits += 1;
            n->total_reward += reward;
        }
    }

    // Action finale : l'enfant le plus visité (choix robuste)
    Action best = root_actions[0];
    int best_visits = -1;
    for (Action a : root_actions) {
        if (root.children[a] && root.children[a]->visits > best_visits) {
            best_visits = root.children[a]->visits;
            best = a;
        }
    }
    return best;
}
