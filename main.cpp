#include <iostream>
#include <cstdlib>
#include "game.h"

int main() {
    system("chcp 65001 > nul");

    char again = 'y';
    while (again == 'y' || again == 'Y') {
        playRound();
        std::cout << "\nСыграть ещё раз? (y/n): ";
        std::cin >> again;
    }
    std::cout << "Спасибо за игру!\n";
    return 0;
}