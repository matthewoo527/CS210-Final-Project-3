# Source Code
## main.cpp
```cpp
#include "game.h"
#include <iostream>
#include <string>

int main() {
    cout << "SPACE INVADER: DATA STRUCTURE LEARNING LAB\n";
    cout << "1. Learning mode\n2. Normal mode\n0. Exit\nChoice: ";
    string input;
    while (getline(cin, input) && input != "0") {
        if (input != "1" && input != "2") {
            cout << "Choose 1, 2 or 0: ";
            continue;
        }
        bool learning = input == "1";
        Game game;
        cout << "Survive all " << Game::maxWaves << " waves to win.\n";
        cout << "A = ship, D = invader, | = shot\n";
        cout << "a/d move, f fire, af/df move + fire, Enter wait, q quit.\n";
        cout << "i inspect, g graph, s sort/search, k quiz, r stack review,\n";
        cout << "p/n history, l scores, t target hint, h shield.\n";
        while (true) {
            game.display(learning);
            if (game.over()) {
                if (game.won()) {
                    cout << "YOU WIN! All five waves completed.\n";
                } else {
                    cout << "GAME OVER! No health remaining.\n";
                }
                break;
            }
            cout << "> ";
            if (!getline(cin, input) || input == "q") {
                break;
            }
            if (input == "i") {
                game.display(true);
            } else if (input == "g") {
                game.inspectGraph();
            } else if (input == "s") {
                game.sortSearch();
            } else if (input == "k") {
                game.quiz(cin);
            } else if (input == "r") {
                game.reviewAction();
            } else if (input == "p") {
                game.previous();
            } else if (input == "n") {
                game.next();
            } else if (input == "l") {
                game.showScores();
            } else if (input == "t") {
                game.aim();
            } else if (input == "h") {
                game.useShield();
            } else if (input == "" || input == "f" || input == "a" || input == "d"
                       || input == "af" || input == "df") {
                int move = 0;
                if (input.find('a') != string::npos) {
                    move = -1;
                }
                if (input.find('d') != string::npos) {
                    move = 1;
                }
                game.step(move, input.find('f') != string::npos);
            } else {
                cout << "Invalid command. No turn advanced.\n";
            }
        }
        game.summary();
        cout << "\n1. Learning mode\n2. Normal mode\n0. Exit\nChoice: ";
    }
    return 0;
}
```

## game.h
