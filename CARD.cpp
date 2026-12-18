#include "card.h"
#include <cstdlib>
#include <ctime>
#include <utility>

extern const int MAX_SCORE = 21;

int cardPoints(Rank rank) {
    if (rank == ACE) return 11;
    if (rank >= JACK) return 10;
    return static_cast<int>(rank);
}

void initDeck(Deck& deck) {
    int k = 0;
    for (int s = SPADES; s <= HEARTS; ++s) {
        for (int r = SIX; r <= ACE; ++r) {
            deck.cards[k].suit = static_cast<Suit>(s);
            deck.cards[k].rank = static_cast<Rank>(r);
            deck.cards[k].points = cardPoints(static_cast<Rank>(r));
            ++k;
        }
    }
    deck.top = 0;
}

void shuffleDeck(Deck* deck) {
    static bool seeded = false;
    if (!seeded) {
        std::srand(static_cast<unsigned>(std::time(nullptr)));
        seeded = true;
    }
    for (int i = DECK_SIZE - 1; i > 0; --i) {
        int j = std::rand() % (i + 1);
        std::swap(deck->cards[i], deck->cards[j]);
    }
    deck->top = 0;
}

Card dealCard(Deck& deck) {
    return deck.cards[deck.top++];
}