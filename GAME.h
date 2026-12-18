#ifndef GAME_H
#define GAME_H

#include <string>
#include "card.h"

const int MAX_HAND = 12;

struct Player {
    std::string name;
    Card hand[MAX_HAND];
    int count;
    int score;
};

inline bool isBust(int score) { return score > MAX_SCORE; }
inline bool dealerMustHit(int score) { return score < 17; }
inline bool isNatural(const Player& p) { return p.count == 2 && p.score == MAX_SCORE; }

void print(const Card& card);
void print(const Player& player);

typedef bool (*Action)(Deck&, Player&);
bool hitAction(Deck& deck, Player& player);
bool standAction(Deck& deck, Player& player);

void initPlayer(Player& player, const std::string& name);
void addCard(Player& player, const Card& card);
void dealerTurn(Deck& deck, Player& dealer);
void playerTurn(Deck& deck, Player& player);
void showResult(const Player& player, const Player& dealer);
void playRound();

#endif