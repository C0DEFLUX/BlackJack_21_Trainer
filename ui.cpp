#include "ui.h"
#include <iostream>

using namespace std;

void printWelcomeBanner() {
    cout << "==============================================\n";
    cout << "     BLACKJACK (21) & CARD COUNTING TRAINER   \n";
    cout << "==============================================\n";
}

void printMainMenu() {
    cout << "\n--- MAIN MENU ---\n";
    cout << "1. Play Blackjack (Standard Mode)\n";
    cout << "2. Play Blackjack (Card Counting Trainer Mode)\n";
    cout << "3. How to Play & Hi-Lo Counting Guide\n";
    cout << "4. View Session Statistics\n";
    cout << "5. Exit Program\n";
}

void printRulesAndCountingGuide() {
    cout << "\n================ RULES & HI-LO GUIDE ================\n";
    cout << "GOAL: Get closer to 21 than the dealer without going over.\n";
    cout << "- Number cards (2-10) are worth their face value.\n";
    cout << "- Face cards (J, Q, K) are worth 10.\n";
    cout << "- Aces are worth 11, or 1 if 11 would cause a bust.\n\n";
    cout << "HI-LO CARD COUNTING SYSTEM:\n";
    cout << "Keep a 'Running Count' starting at 0 after a shuffle:\n";
    cout << "  +1 : Cards 2, 3, 4, 5, 6 (Low cards favor the dealer)\n";
    cout << "   0 : Cards 7, 8, 9       (Neutral cards)\n";
    cout << "  -1 : 10, J, Q, K, Ace    (High cards favor the player)\n\n";
    cout << "TRUE COUNT = Running Count / Remaining Decks.\n";
    cout << "A high positive count means more 10s and Aces remain!\n";
    cout << "=====================================================\n";
}

// Helper: returns short rank label ("A", "2".."10", "J", "Q", "K")
const char* getRankLabel(int rank) {
    if (rank == 1) return "A";
    if (rank == 10) return "10";
    if (rank == 11) return "J";
    if (rank == 12) return "Q";
    if (rank == 13) return "K";
    if (rank == 2) return "2";
    if (rank == 3) return "3";
    if (rank == 4) return "4";
    if (rank == 5) return "5";
    if (rank == 6) return "6";
    if (rank == 7) return "7";
    if (rank == 8) return "8";
    return "9";
}

// Helper: returns single-letter suit symbol
char getSuitChar(int suit) {
    if (suit == 0) return 'H'; // Hearts
    if (suit == 1) return 'D'; // Diamonds
    if (suit == 2) return 'C'; // Clubs
    return 'S';                // Spades
}

// Prints all cards in a hand side-by-side as ASCII art [Made with help from Google Gemini AI]
void printHand(const char ownerName[], Card hand[], int cardCount, bool hideFirstCard) {
    cout << ownerName << "'s Hand:\n";

    // Row 1: Top border
    for (int i = 0; i < cardCount; i++) {
        cout << "+-----+ ";
    }
    cout << "\n";

    // Row 2: Top-left rank (10 takes 2 spaces, others take 1)
    for (int i = 0; i < cardCount; i++) {
        if (i == 0 && hideFirstCard) {
            cout << "|/////| ";
        } else if (hand[i].rank == 10) {
            cout << "|10   | ";
        } else {
            cout << "|" << getRankLabel(hand[i].rank) << "    | ";
        }
    }
    cout << "\n";

    // Row 3: Center suit letter
    for (int i = 0; i < cardCount; i++) {
        if (i == 0 && hideFirstCard) {
            cout << "|/////| ";
        } else {
            cout << "|  " << getSuitChar(hand[i].suit) << "  | ";
        }
    }
    cout << "\n";

    // Row 4: Bottom-right rank
    for (int i = 0; i < cardCount; i++) {
        if (i == 0 && hideFirstCard) {
            cout << "|/////| ";
        } else if (hand[i].rank == 10) {
            cout << "|   10| ";
        } else {
            cout << "|    " << getRankLabel(hand[i].rank) << "| ";
        }
    }
    cout << "\n";

    // Row 5: Bottom border
    for (int i = 0; i < cardCount; i++) {
        cout << "+-----+ ";
    }
    cout << "\n";
}

// safely read integer min/max value
int getValidatedInt(const char prompt[], int minVal, int maxVal) {
    int value;
    while (true)
    {
        cout << prompt;
        cin >> value;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Error: Invalid input! Please enter a valid number.\n";
        }

        else if (value < minVal || value > maxVal)
        {
            cin.ignore(10000, '\n');
            cout << "Error: Number out of range! Please enter a value between "<< minVal << " and " << maxVal << ".\n";
        }
        else
        {
            cin.ignore(10000, '\n');
            return value;
        }
    }
}