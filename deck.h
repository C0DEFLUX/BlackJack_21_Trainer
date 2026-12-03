#ifndef DECK_H
#define DECK_H

// Structure representing a single playing card
struct Card {
    int rank; // 1 = Ace, 2-10 = Number cards, 11 = Jack, 12 = Queen, 13 = King
    int suit; // 0 = Hearts, 1 = Diamonds, 2 = Clubs, 3 = Spades
};

// Deck management functions
void createDeck(Card deck[], int numDecks);
void shuffleDeck(Card deck[], int totalCards);
Card drawCard(Card deck[], int &currentIndex, int totalCards, int &runningCount);
int getCardValue(Card c);
int getHiLoValue(Card c);

#endif