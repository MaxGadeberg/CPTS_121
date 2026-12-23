#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/*
Name: display rules
Description: displays the rules of the craps game
*/
void displayRules();

/*
Name: roll animation
Description: displays a fun animation while rolling the dice
*/
void rollAnimation(void);

/*
Name: roll dice
Description: rolls the dice, displays and returns the result
*/
int rollDice();

/*
Name: get bet amount
Description: prompts the user to enter a bet amount and validates it, returns bet amount
*/
int getBetAmount(int balance);

/*
Name: game loop
Description: the main game loop that handles the flow of the game, including getting the bet amount, playing rounds (using playRound), and checking for balance.
*/
void gameLoop(int startingBalance);

/*
Name: play round
Description: plays a single round of the game, handling the logic for rolling dice and determining outcomes.
*/
int playRound(int startingBalance, int bet);