#ifndef UI_H
#define UI_H

#include "deck.h"

void printWelcomeBanner();
void printMainMenu();
void printRulesAndCountingGuide();
void printHand(const char ownerName[], Card hand[], int cardCount, bool hideFirstCard);
int getValidatedInt(const char prompt[], int minVal, int maxVal);

#endif