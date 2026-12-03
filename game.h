#ifndef GAME_H
#define GAME_H

#include "deck.h"

// Structure to track player progress across rounds
struct PlayerStats {
    int balance;
    int handsPlayed;
    int handsWon;
    int handsLost;
    int handsPushed;
    int countGuessesCorrect;
    int countGuessesTotal;
};

// Core game logic functions
int calculateHandScore(Card hand[], int cardCount);
void playRound(Card deck[], int &currentIndex, int totalCards, int numDecks,
               int &runningCount, PlayerStats &stats, bool trainerMode);
void runCountingQuiz(int runningCount, int totalCards, int currentIndex, PlayerStats &stats);
void showStats(PlayerStats stats);

#endif