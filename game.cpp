#include "game.h"
#include "ui.h"
#include <iostream>
#include <cmath>

using namespace std;

int calculateHandScore(Card hand[], int cardCount)
{
    int total = 0;
    int aceCount = 0;

    // sum all cards and count ace cards
    for (int i = 0; i < cardCount; i++)
    {
        int val = getCardValue(hand[i]);
        total += val;

        if (hand[i].rank == 1) aceCount++;
    }

    // change ace value from 11 to 1 if total is more than 21
    while (total > 21 && aceCount > 0)
    {
        total -= 10;
        aceCount--;
    }

    return total;
}

void runCountingQuiz(int runningCount, int totalCards, int currentIndex, PlayerStats &stats)
{
    cout << "\n--- CARD COUNTING CHECK ---\n";
    int userRunning = getValidatedInt("What is the current Running Count? ", -100, 100);

    stats.countGuessesTotal++;

    if (userRunning == runningCount)
    {
        cout << "Correct! The Running Count is indeed " << runningCount << ".\n";
        stats.countGuessesCorrect++;
    }
    else
    {
        cout << "Incorrect. You guessed " << userRunning << ", but the actual Running Count is " << runningCount << ".\n";
    }

    //calculate remaining decks (minimum .5 to avoid deviding by 0)
    int cardsLeft = totalCards - currentIndex;
    double decksRemaining = (double)cardsLeft / 52.0;

    if (decksRemaining < 0.5) decksRemaining = 0.5;

    int trueCount = (int)round(runningCount / decksRemaining);

    cout << "Cards remaining: " << cardsLeft<< " (~" << decksRemaining << " decks) | True Count: " << trueCount << "\n";

    // advice for training mode based on true count
    if (trueCount >= 2)
    {
        cout << "Strategy Tip: Deck is rich in 10s/Aces! Consider increasing your bet.\n";
    }
    else if (trueCount <= -1)
    {
        cout << "Strategy Tip: Deck has many low cards left. Stick to minimum bets.\n";
    }
    else
    {
        cout << "Strategy Tip: Neutral deck. Play standard basic strategy.\n";
    }
    cout << "---------------------------\n";
}

void playRound(
    Card deck[],
    int &currentIndex,
    int totalCards,
    int numDecks,
    int &runningCount,
    PlayerStats &stats,
    bool trainerMode
    ){
    if (stats.balance <= 0)
    {
        cout << "\nYou are out of money! Here is 500 bucks..\n";
        stats.balance = 500;
    }

    cout << "\n========================================\n";
    cout << "Current Balance: $" << stats.balance << "\n";
    int bet = getValidatedInt("Place your bet ($10 - balance): ", 10, stats.balance);

    Card playerHand[12];
    Card dealerHand[12];
    int playerCount = 0;
    int dealerCount = 0;

    //deal two cards to player and dealer
    playerHand[playerCount++] = drawCard(deck, currentIndex, totalCards, runningCount);
    runningCount += getHiLoValue(playerHand[0]); //players 1st card

    //dealers 1st card (dont add to runningCount yet, because its not visable)
    dealerHand[dealerCount++] = drawCard(deck, currentIndex, totalCards, runningCount);

    playerHand[playerCount++] = drawCard(deck, currentIndex, totalCards, runningCount);
    runningCount += getHiLoValue(playerHand[1]); //player 2nd card

    dealerHand[dealerCount++] = drawCard(deck, currentIndex, totalCards, runningCount);
    runningCount += getHiLoValue(dealerHand[1]); //dealer 2nd card

    cout << "\n--- INITIAL DEAL ---\n";
    printHand("Dealer", dealerHand, dealerCount, true);
    printHand("Player", playerHand, playerCount, false);
    cout << "Your current score: " << calculateHandScore(playerHand, playerCount) << "\n";

    // Check for immediate Natural Blackjack
    int playerScore = calculateHandScore(playerHand, playerCount);
    int dealerScore = calculateHandScore(dealerHand, dealerCount);

    bool playerTurnOver = false;
    bool playerBusted = false;

    if (playerScore == 21)
    {
        cout << "BLACKJACK! You got 21 on the deal!\n";
        playerTurnOver = true;
    }

    // players turn loop
    while (!playerTurnOver) {
        cout << "\nChoose action: 1 = Hit, 2 = Stand";

        if (playerCount == 2 && stats.balance >= bet * 2)
        {
            cout << ", 3 = Double Down";
        }
        cout << "\n";

        int maxChoice = (playerCount == 2 && stats.balance >= bet * 2) ? 3 : 2;
        int choice = getValidatedInt("Your choice: ", 1, maxChoice);

        if (choice == 1) //hit option
        {
            playerHand[playerCount++] = drawCard(deck, currentIndex, totalCards, runningCount);
            runningCount += getHiLoValue(playerHand[playerCount - 1]);
            printHand("Player", playerHand, playerCount, false);
            playerScore = calculateHandScore(playerHand, playerCount);
            cout << "Your current score: " << playerScore << "\n";

            if (playerScore > 21)
            {
                cout << "BUST! You went over 21.\n";
                playerBusted = true;
                playerTurnOver = true;
            }
            else if (playerScore == 21)
            {
                cout << "You hit 21!\n";
                playerTurnOver = true;
            }
        }
        else if (choice == 2) //stand option
        {
            cout << "You stand with " << playerScore << ".\n";
            playerTurnOver = true;
        }
        else if (choice == 3) //double down option
        {
            bet *= 2;
            cout << "Doubling down! New bet: $" << bet << "\n";
            playerHand[playerCount++] = drawCard(deck, currentIndex, totalCards, runningCount);
            runningCount += getHiLoValue(playerHand[playerCount - 1]);
            printHand("Player", playerHand, playerCount, false);
            playerScore = calculateHandScore(playerHand, playerCount);
            cout << "Your final score: " << playerScore << "\n";

            if (playerScore > 21)
            {
                cout << "BUST! You went over 21.\n";
                playerBusted = true;
            }
            playerTurnOver = true;
        }
    }

    //dealers turn
    //show the hidden card and add it to the runningCount
    cout << "\n--- DEALER'S TURN ---\n";
    runningCount += getHiLoValue(dealerHand[0]);
    printHand("Dealer", dealerHand, dealerCount, false);
    dealerScore = calculateHandScore(dealerHand, dealerCount);
    cout << "Dealer's score: " << dealerScore << "\n";

    if (!playerBusted)
    {
        while (dealerScore < 17)
        {
            cout << "Dealer hits...\n";
            dealerHand[dealerCount++] = drawCard(deck, currentIndex, totalCards, runningCount);
            runningCount += getHiLoValue(dealerHand[dealerCount - 1]);
            printHand("Dealer", dealerHand, dealerCount, false);
            dealerScore = calculateHandScore(dealerHand, dealerCount);
            cout << "Dealer's score: " << dealerScore << "\n";
        }
    }

    //round end logic
    cout << "\n--- ROUND RESULT ---\n";
    stats.handsPlayed++;

    if (playerBusted)
    {
        cout << "Dealer wins! You lost $" << bet << ".\n";
        stats.balance -= bet;
        stats.handsLost++;
    }
    else if (dealerScore > 21)
    {
        cout << "Dealer busts! You win $" << bet << "!\n";
        stats.balance += bet;
        stats.handsWon++;
    }
    else if (playerScore > dealerScore)
    {
        if (playerScore == 21 && playerCount == 2)
        {
            int bonus = bet + (bet / 2); //1.5x payout for a natural blackjack with 2 cards
            cout << "Blackjack pays 3:2! You win $" << bonus << "!\n";
            stats.balance += bonus;
        }
        else
        {
            cout << "You beat the dealer! You win $" << bet << "!\n";
            stats.balance += bet;
        }
        stats.handsWon++;
    }
    else if (playerScore < dealerScore)
    {
        cout << "Dealer has a higher score. You lost $" << bet << ".\n";
        stats.balance -= bet;
        stats.handsLost++;
    }
    else
    {
        cout << "Push (Tie)! Your bet of $" << bet << " is returned.\n";
        stats.handsPushed++;
    }

    // if trainer mode is on show the user the quiz
    if (trainerMode) runCountingQuiz(runningCount, totalCards, currentIndex, stats);
}

void showStats(PlayerStats stats) {
    cout << "\n================ SESSION STATISTICS ================\n";
    cout << "Current Bankroll:      $" << stats.balance << "\n";
    cout << "Total Hands Played:    " << stats.handsPlayed << "\n";
    cout << "Hands Won:             " << stats.handsWon << "\n";
    cout << "Hands Lost:            " << stats.handsLost << "\n";
    cout << "Hands Pushed (Ties):   " << stats.handsPushed << "\n";

    if (stats.countGuessesTotal > 0) {
        double accuracy = ((double)stats.countGuessesCorrect / stats.countGuessesTotal) * 100.0;
        cout << "Counting Quiz Score:   " << stats.countGuessesCorrect << "/"
             << stats.countGuessesTotal << " (" << (int)accuracy << "%)\n";
    } else {
        cout << "Counting Quiz Score:   No quizzes taken yet.\n";
    }
    cout << "====================================================\n";
}