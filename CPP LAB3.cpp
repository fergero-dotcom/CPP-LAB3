#ifndef CARD_H
#define CARD_H

enum Suit { SPADES, CLUBS, DIAMONDS, HEARTS };
enum Rank { SIX = 6, SEVEN, EIGHT, NINE, TEN, JACK, QUEEN, KING, ACE };

struct Card {
    Suit suit;
    Rank rank;
    int points;
};

const int DECK_SIZE = 36;

struct Deck {
    Card cards[DECK_SIZE];
    int top;
};

extern const int MAX_SCORE;

int cardPoints(Rank rank);
void initDeck(Deck& deck);
void shuffleDeck(Deck* deck);
Card dealCard(Deck& deck);

#endif