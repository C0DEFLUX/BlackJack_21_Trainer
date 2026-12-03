#include "deck.h"
#include <iostream>
#include <random> // library used for random number generation

using namespace std;

// fill the array with standard 52 card decks [Made with help from Google Gemini AI]
void createDeck(Card deck[], int numDecks) {
    int index = 0;
    for (int d = 0; d < numDecks; d++) {
        for (int s = 0; s < 4; s++) {
            for (int r = 1; r <= 13; r++) {
                deck[index].rank = r;
                deck[index].suit = s;
                index++;
            }
        }
    }
}

// shuffle the deck using std::mt19937 (Fisher-Yates shuffle) [Made with help from Google Gemini AI]
void shuffleDeck(Card deck[], int totalCards) {
    random_device rd;  // Used to obtain a seed for the random number engine
    mt19937 gen(rd()); // Standard mersenne_twister_engine seeded with rd()

    for (int i = totalCards - 1; i > 0; i--)
    {
        // Define a uniform distribution between 0 and i
        uniform_int_distribution<int> dist(0, i);
        int j = dist(gen);

        // Swap cards
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

// Draws the next card and updates the Hi-Lo running count
Card drawCard(Card deck[], int &currentIndex, int totalCards, int &runningCount) {
    // Reshuffle automatically if we reach the end of the shoe
    if (currentIndex >= totalCards)
    {
        cout << "\n[SHOE EMPTY] Reshuffling all decks... Running count reset to 0!\n";
        shuffleDeck(deck, totalCards);
        currentIndex = 0;
        runningCount = 0;
    }

    Card drawn = deck[currentIndex];
    currentIndex++;
    return drawn;
}

int getCardValue(Card c) {
    if (c.rank >= 10) {
        return 10; // 10, jack, queen, king
    }
    if (c.rank == 1) {
        return 11; // ace is 11 (adjusted to 1 in hand calculation if needed)
    }
    return c.rank;
}

// Returns Hi-Lo card counting value (+1, 0, or -1)
int getHiLoValue(Card c) {
    if (c.rank >= 2 && c.rank <= 6) {
        return 1;  // low cards increase the count
    }
    if (c.rank >= 7 && c.rank <= 9) {
        return 0;  // doesnt change the count
    }
    return -1;     // 10, J, Q, K, A decreases the count
}