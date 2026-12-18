#include "game.h"
#include <iostream>

static const Action ACTIONS[2] = { hitAction, standAction };

static const char* suitName(Suit s) {
    switch (s) {
    case SPADES:   return "пики";
    case CLUBS:    return "трефы";
    case DIAMONDS: return "бубны";
    default:       return "червы";
    }
}

static std::string rankName(Rank r) {
    switch (r) {
    case JACK:  return "Валет";
    case QUEEN: return "Дама";
    case KING:  return "Король";
    case ACE:   return "Туз";
    default:    return std::to_string(static_cast<int>(r));
    }
}

void print(const Card& card) {
    std::cout << "[" << rankName(card.rank) << " " << suitName(card.suit) << "]";
}

void print(const Player& player) {
    std::cout << player.name << ": ";
    for (int i = 0; i < player.count; ++i) {
        print(player.hand[i]);
        std::cout << " ";
    }
    std::cout << "(очков: " << player.score << ")\n";
}

void initPlayer(Player& player, const std::string& name) {
    player.name = name;
    player.count = 0;
    player.score = 0;
}

void addCard(Player& player, const Card& card) {
    if (player.count < MAX_HAND) {
        player.hand[player.count++] = card;
        player.score += card.points;
    }
}

bool hitAction(Deck& deck, Player& player) {
    Card c = dealCard(deck);
    addCard(player, c);
    std::cout << "Вы взяли ";
    print(c);
    std::cout << "\n";
    print(player);
    return !isBust(player.score);
}

bool standAction(Deck&, Player&) {
    return false;
}

void playerTurn(Deck& deck, Player& player) {
    bool playing = true;
    while (playing) {
        int choice = -1;
        std::cout << "Выберите действие: 0 - Взять карту, 1 - Остановиться: ";
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
        }
        if (choice < 0 || choice > 1) {
            std::cout << "Неверный ввод.\n";
            continue;
        }
        playing = ACTIONS[choice](deck, player);
    }
}

void dealerTurn(Deck& deck, Player& dealer) {
    if (!dealerMustHit(dealer.score)) return;
    Card c = dealCard(deck);
    addCard(dealer, c);
    std::cout << "Дилер берёт ";
    print(c);
    std::cout << "\n";
    dealerTurn(deck, dealer);
}

void showResult(const Player& player, const Player& dealer) {
    static int rounds = 0;
    ++rounds;
    std::cout << "\n=== Итог раунда №" << rounds << " ===\n";
    print(player);
    print(dealer);

    if (isBust(player.score)) {
        std::cout << "Перебор! Вы проиграли.\n";
    }
    else if (isBust(dealer.score)) {
        std::cout << "У дилера перебор. Вы выиграли!\n";
    }
    else if (player.score > dealer.score) {
        std::cout << "Вы выиграли!\n";
    }
    else if (player.score < dealer.score) {
        std::cout << "Дилер выиграл.\n";
    }
    else {
        std::cout << "Ничья.\n";
    }
}

void playRound() {
    Deck deck;
    Player player, dealer;
    initDeck(deck);
    shuffleDeck(&deck);
    initPlayer(player, "Игрок");
    initPlayer(dealer, "Дилер");

    for (int i = 0; i < 2; ++i) {
        addCard(player, dealCard(deck));
        addCard(dealer, dealCard(deck));
    }

    std::cout << "\nКарта дилера: ";
    print(dealer.hand[0]);
    std::cout << " [скрыта]\n";
    print(player);

    if (isNatural(player)) {
        std::cout << "Натуральное очко!\n";
    }
    else {
        playerTurn(deck, player);
    }

    if (!isBust(player.score)) {
        dealerTurn(deck, dealer);
    }
    showResult(player, dealer);
}