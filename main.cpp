#include <iostream>
#include "deck.h"
#include "game.h"
#include "ui.h"

using namespace std;

int main() {
    printWelcomeBanner();

    int numDecks = getValidatedInt("Enter number of decks to play with (1-6): ", 1, 6);
    int totalCards = numDecks * 52;

    Card shoe[312];
    int currentCardIndex = 0;
    int runningCount = 0;

    createDeck(shoe, numDecks);
    shuffleDeck(shoe, totalCards);
    cout << "\nShuffled " << numDecks << " deck(s) (" << totalCards << " cards total).\n";

    // player stats at the start
    PlayerStats stats = {500, 0, 0, 0, 0, 0, 0};

    bool running = true;
    while (running) {
        printMainMenu();
        int menuChoice = getValidatedInt("Select an option (1-5): ", 1, 5);

        switch (menuChoice) {
            case 1:
                playRound(shoe, currentCardIndex, totalCards, numDecks, runningCount, stats, false);
                break;
            case 2:
                playRound(shoe, currentCardIndex, totalCards, numDecks, runningCount, stats, true);
                break;
            case 3:
                printRulesAndCountingGuide();
                break;
            case 4:
                showStats(stats);
                break;
            case 5:
                cout << "\nThank you for playing! Final balance: $" << stats.balance << "\n";
                running = false;
                break;
        }
    }

    return 0;
}