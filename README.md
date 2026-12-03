# Blackjack (21) & Card Counting Trainer

## 1. Program description

### 1.1 General description

**Blackjack (21) & Card Counting Trainer** is a console-based card game
written in C++17. It simulates a simplified game of Blackjack against a
dealer and includes an additional training mode for practising the Hi-Lo
card-counting system.

The objective in Blackjack is to achieve a hand value closer to 21 than
the dealer without exceeding 21. The program supports between one and
six standard 52-card decks. The player starts with a virtual balance of
\$500 and places bets before each round.

The application has two gameplay modes:

-   **Standard Mode** -- play Blackjack without a card-counting quiz.
-   **Card Counting Trainer Mode** -- play a round and then answer a
    question about the current Hi-Lo running count. The program also
    displays the true count and a basic strategy tip based on that
    count.

The program is intended for learning and practice. It uses virtual money
and does not connect to a casino, payment service, or external game
service.

### 1.2 Main menu

After starting the program and selecting the number of decks, the user
can choose from five menu options:

1.  **Play Blackjack (Standard Mode)** -- starts a normal round.
2.  **Play Blackjack (Card Counting Trainer Mode)** -- starts a round
    followed by a card-counting quiz.
3.  **How to Play & Hi-Lo Counting Guide** -- displays the game rules
    and the Hi-Lo counting values.
4.  **View Session Statistics** -- displays the player's balance, hands
    played, wins, losses, ties and counting quiz accuracy.
5.  **Exit Program** -- closes the application and displays the final
    balance.

### 1.3 Description of function blocks

The program is divided into three main functional blocks, each
implemented in separate source and header files.

#### A. Deck management -- `deck.cpp` and `deck.h`

This block manages the cards used during the game.

Main functions:

-   `createDeck()` -- creates one or more standard 52-card decks and
    stores the cards in an array.
-   `shuffleDeck()` -- randomly shuffles all cards using the
    Fisher--Yates algorithm.
-   `drawCard()` -- returns the next card from the deck. If all cards
    have been used, the shoe is shuffled again and the running count is
    reset.
-   `getCardValue()` -- returns the Blackjack value of a card. Number
    cards use their face value, face cards are worth 10, and an Ace is
    initially worth 11.
-   `getHiLoValue()` -- returns the Hi-Lo counting value of a card: +1,
    0 or -1.

The `Card` structure stores two integer values: `rank` and `suit`.

#### B. Game logic -- `game.cpp` and `game.h`

This block contains the main Blackjack rules and card-counting training
logic.

Main functions:

-   `calculateHandScore()` -- calculates the value of a hand and adjusts
    Aces from 11 to 1 when the hand would otherwise exceed 21.
-   `playRound()` -- controls a complete Blackjack round, including
    dealing cards, player decisions, the dealer's turn and the final
    result.
-   `runCountingQuiz()` -- asks the player to enter the current running
    count, checks the answer, calculates the true count and displays a
    strategy tip.
-   `showStats()` -- displays the current session statistics.

The `PlayerStats` structure stores the player's balance and the number
of hands won, lost, pushed (tied), and counting quiz answers.

During the player's turn, the available actions are:

-   **Hit** -- draw another card.
-   **Stand** -- stop drawing cards.
-   **Double Down** -- double the bet and receive exactly one additional
    card. This option is available when the player has two cards and
    enough balance to cover the doubled bet.

The dealer reveals the hidden card and draws additional cards while the
dealer's hand value is below 17.

#### C. User interface -- `ui.cpp` and `ui.h`

This block handles communication with the user through the console.

Main functions:

-   `printWelcomeBanner()` -- displays the program title.
-   `printMainMenu()` -- displays the available menu options.
-   `printRulesAndCountingGuide()` -- displays the Blackjack rules and
    Hi-Lo guide.
-   `printHand()` -- displays cards using text-based card graphics. It
    can hide the dealer's first card during the initial deal.
-   `getValidatedInt()` -- reads an integer and checks that it is within
    the required range. Invalid text and out-of-range numbers are
    rejected.

### 1.4 Important data structures and rules

**Card structure**

Each card contains: - `rank` -- 1 represents Ace, 2--10 represent number
cards, 11 represents Jack, 12 represents Queen and 13 represents King. -
`suit` -- 0 represents Hearts, 1 Diamonds, 2 Clubs and 3 Spades.

**PlayerStats structure**

The session statistics contain: - `balance` -- current virtual money
balance. - `handsPlayed` -- total number of completed hands. -
`handsWon` -- number of wins. - `handsLost` -- number of losses. -
`handsPushed` -- number of ties. - `countGuessesCorrect` -- correct
counting quiz answers. - `countGuessesTotal` -- total counting quiz
answers.

**Hi-Lo counting system**

  Card                           Counting value
  ---------------------------- ----------------
  2, 3, 4, 5, 6                              +1
  7, 8, 9                                     0
  10, Jack, Queen, King, Ace                 -1

The **running count** is the sum of the counting values of the cards
that have been revealed. The **true count** is calculated by dividing
the running count by the estimated number of decks remaining.

The program uses a minimum estimate of 0.5 decks remaining to avoid
division by zero or an excessively small divisor.

## 2. Description of the libraries used

The project uses the C++ Standard Library. It does not depend on an
external third-party library.

### `<iostream>`

This library provides console input and output.

The program uses: - `std::cout` to display menus, cards, game results
and statistics. - `std::cin` to receive the player's choices, bets and
quiz answers.

Example from the program:

``` cpp
cout << "Your current score: " << playerScore << "\n";
cin >> value;
```

### `<random>`

This library provides random-number generation facilities. It is used in
`deck.cpp` to shuffle the cards.

The program uses: - `std::random_device` to obtain a seed. -
`std::mt19937` as the random-number engine. -
`std::uniform_int_distribution<int>` to generate an index in a specified
range.

These facilities are used by the Fisher--Yates shuffle implementation.

### `<cmath>`

This library provides mathematical functions. The program uses `round()`
in `runCountingQuiz()` to calculate the integer true count.

Example:

``` cpp
int trueCount = (int)round(runningCount / decksRemaining);
```

### Project headers

The project also uses its own header files:

-   `deck.h` -- declares the `Card` structure and deck-related
    functions.
-   `game.h` -- declares `PlayerStats` and game-related functions.
-   `ui.h` -- declares the user-interface functions.

These are project files, not external libraries. They allow the source
code to be separated into modules.

## 3. Implementation of the used library in the program

The `<random>` library is used to shuffle the cards before the game
begins. The implementation is located in `deck.cpp`, inside the
`shuffleDeck()` function.

### Example from the program

``` cpp
#include <random>

void shuffleDeck(Card deck[], int totalCards) {
    random_device rd;
    mt19937 gen(rd());

    for (int i = totalCards - 1; i > 0; i--) {
        uniform_int_distribution<int> dist(0, i);
        int j = dist(gen);

        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}
```

### Explanation

1.  `random_device rd` obtains a seed for the random-number engine.
2.  `mt19937 gen(rd())` creates a Mersenne Twister random-number
    generator using that seed.
3.  The loop starts at the last card and moves backwards through the
    array.
4.  `uniform_int_distribution<int> dist(0, i)` generates a random index
    between zero and the current index, including both endpoints.
5.  The card at the current index is swapped with the card at the
    randomly selected index.
6.  When the loop finishes, the deck has been shuffled.

This is an implementation of the Fisher--Yates shuffle algorithm. It
avoids simply assigning random positions independently to cards and
instead performs a sequence of swaps.

The same function works with one deck or multiple decks because
`totalCards` determines how many array elements are shuffled.

## 4. Test cases and demonstration of program operation

The following test cases describe how the program can be checked. They
include expected results based on the implemented rules. They should be
executed in the application before being reported as completed tests.

### 4.1 Test cases

  ------------------------------------------------------------------------
                           No. Test / input          Expected result
  ---------------------------- --------------------- ---------------------
                             1 Start the program     Welcome banner and
                                                     deck selection prompt
                                                     are displayed.

                             2 Enter `2` as the      The program creates
                               number of decks       and shuffles 104
                                                     cards.

                             3 Enter `0` or `7` for  The program rejects
                               the number of decks   the value and asks
                                                     again.

                             4 Enter letters instead The program displays
                               of a number at an     an invalid-input
                               integer prompt        message and asks
                                                     again.

                             5 Select menu option    Blackjack rules and
                               `3`                   the Hi-Lo counting
                                                     guide are displayed.

                             6 Select menu option    Session statistics
                               `4` before playing    are displayed, with
                                                     zero hands played and
                                                     no quizzes taken.

                             7 Play a round and      The player receives
                               select Hit            another card and the
                                                     hand score is
                                                     recalculated.

                             8 Play a round and      The player's turn
                               select Stand          ends and the dealer's
                                                     turn begins.

                             9 Double down with two  The bet is doubled
                               cards and sufficient  and the player
                               balance               receives exactly one
                                                     additional card.

                            10 Receive a hand value  The player busts and
                               above 21              loses the bet.

                            11 Finish a round with   The result is a push
                               equal player and      and the bet is
                               dealer scores,        returned.
                               neither busting       

                            12 Finish a round in     A running-count
                               Trainer Mode          question is
                                                     displayed, followed
                                                     by the true count and
                                                     a strategy tip.

                            13 Use all cards in the  The program
                               shoe                  reshuffles the shoe
                                                     and resets the
                                                     running count to
                                                     zero.

                            14 Select menu option    The program exits and
                               `5`                   displays the final
                                                     balance.
  ------------------------------------------------------------------------

**Note:** Card order is random, so tests involving a particular hand
cannot be reproduced reliably by entering only the same menu choices.
For controlled testing of specific hands, a test deck or fixed card
sequence would be needed.

### 4.2 Demonstration of program operation

The program workflow is:

```text
==============================================
     BLACKJACK (21) & CARD COUNTING TRAINER
==============================================
Enter number of decks to play with (1-6):1


Shuffled 1 deck(s) (52 cards total).

--- MAIN MENU ---
1. Play Blackjack (Standard Mode)
2. Play Blackjack (Card Counting Trainer Mode)
3. How to Play & Hi-Lo Counting Guide
4. View Session Statistics
5. Exit Program
Select an option (1-5):2


========================================
Current Balance: $500
Place your bet ($10 - balance):100


--- INITIAL DEAL ---
Dealer's Hand:
+-----+ +-----+
|/////| |7    |
|/////| |  S  |
|/////| |    7|
+-----+ +-----+
Player's Hand:
+-----+ +-----+
|10   | |9    |
|  C  | |  H  |
|   10| |    9|
+-----+ +-----+
Your current score: 19

Choose action: 1 = Hit, 2 = Stand, 3 = Double Down
Your choice:2

You stand with 19.

--- DEALER'S TURN ---
Dealer's Hand:
+-----+ +-----+
|5    | |7    |
|  S  | |  S  |
|    5| |    7|
+-----+ +-----+
Dealer's score: 12
Dealer hits...
Dealer's Hand:
+-----+ +-----+ +-----+
|5    | |7    | |J    |
|  S  | |  S  | |  H  |
|    5| |    7| |    J|
+-----+ +-----+ +-----+
Dealer's score: 22

--- ROUND RESULT ---
Dealer busts! You win $100!

--- CARD COUNTING CHECK ---
What is the current Running Count?2

Incorrect. You guessed 2, but the actual Running Count is -1.
Cards remaining: 47 (~0.903846 decks) | True Count: -1
Strategy Tip: Deck has many low cards left. Stick to minimum bets.
---------------------------

--- MAIN MENU ---
1. Play Blackjack (Standard Mode)
2. Play Blackjack (Card Counting Trainer Mode)
3. How to Play & Hi-Lo Counting Guide
4. View Session Statistics
5. Exit Program
Select an option (1-5):
```


## 5. Bibliography and references

The following materials and tools are relevant to the implementation and
documentation of this project.

1.  **cppreference.com -- C++ Standard Library documentation.**
    Reference for standard input/output, random-number generation and
    mathematical functions.\
    https://en.cppreference.com/w/cpp/standard_library

2.  **cppreference.com -- `<random>` library.** Reference for
    `random_device`, `mt19937` and `uniform_int_distribution`.\
    https://en.cppreference.com/w/cpp/numeric/random

3.  **cppreference.com -- `<iostream>` library.** Reference for console
    input and output using streams.\
    https://en.cppreference.com/w/cpp/header/iostream

4.  **cppreference.com -- `<cmath>` library.** Reference for
    mathematical functions such as `round()`.\
    https://en.cppreference.com/w/cpp/header/cmath

5.  **Fisher--Yates shuffle.** Background information about the
    card-shuffling algorithm implemented in `shuffleDeck()`.\
    https://en.wikipedia.org/wiki/Fisher%E2%80%93Yates_shuffle

6.  **Google Gemini AI.** Used as assistance during development of parts
    of the deck creation, shuffling and ASCII card-display code. The
    source files contain comments identifying the sections where Gemini
    assistance was used.

7.  **OpenAI ChatGPT.** Used to inspect the submitted project and help
    prepare this README documentation based on the existing source code.

8.  **Project source code.** The original implementation is contained in
    `main.cpp`, `deck.cpp`, `deck.h`, `game.cpp`, `game.h`, `ui.cpp` and
    `ui.h`.

**Project link:** \[Insert the URL of your project repository here, for
example your GitHub repository.\]

## 6. Commented program code

The program is separated into source (`.cpp`) and header (`.h`) files.
The header files contain declarations, while the source files contain
the function implementations.

Comments are used throughout the source code to explain important
operations, including deck creation, shuffling, card values, Ace
handling, card counting, dealing, player actions, dealer behaviour and
result calculation.

Examples of commented code from the project:

### Example 1 -- Adjusting Ace values (`game.cpp`)

``` cpp
// change ace value from 11 to 1 if total is more than 21
while (total > 21 && aceCount > 0) {
    total -= 10;
    aceCount--;
}
```

This prevents an Ace from causing a hand to exceed 21 when its value can
be reduced from 11 to 1.

### Example 2 -- Hi-Lo card values (`deck.cpp`)

``` cpp
// Returns Hi-Lo card counting value (+1, 0, or -1)
int getHiLoValue(Card c) {
    if (c.rank >= 2 && c.rank <= 6) {
        return 1;  // low cards increase the count
    }
    if (c.rank >= 7 && c.rank <= 9) {
        return 0;  // neutral cards
    }
    return -1;     // 10, J, Q, K, A decrease the count
}
```

This function converts each card into its corresponding Hi-Lo counting
value.

### Example 3 -- Validating user input (`ui.cpp`)

``` cpp
// safely read integer min/max value
int getValidatedInt(const char prompt[], int minVal, int maxVal) {
    int value;

    while (true) {
        cout << prompt;
        cin >> value;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Error: Invalid input! Please enter a valid number.\n";
        }
        else if (value < minVal || value > maxVal) {
            cin.ignore(10000, '\n');
            cout << "Error: Number out of range! Please enter a value between "
                 << minVal << " and " << maxVal << ".\n";
        }
        else {
            cin.ignore(10000, '\n');
            return value;
        }
    }
}
```

This function prevents invalid text and numbers outside the allowed
range from being accepted at integer input prompts.

