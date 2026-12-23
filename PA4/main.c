/*

Author: Maximus Gadeberg
Date: 10/12/2926
Class: CPTS 121
Description: Simple implementation of the game of craps.

*/

#include "header.h"

int main() {

	// init seed
	srand((unsigned int)time(NULL));

	// display starting msg
	int choice = 0;
	int startingBal = 0;
	do {
		printf("[1] Display Rules\n");
		printf("[2] Play Game\n");
		printf("[3] Quit\n");
		printf("Enter your choice: ");
		scanf("%d", &choice);
	} while (choice < 1 || choice > 3);

	// handle user choice
	if (choice == 1) {
		displayRules();
	}
	else if (choice == 2) {

		printf("Starting the game...\n");
		printf("Enter your starting balance: ");
		scanf("%d", &startingBal);
		printf("Your starting balance is: $%d\n", startingBal);

		gameLoop(startingBal);
	}
	else if (choice == 3) {
		printf("Quitting the program.\n");
		return 0;
	}

	return 0;
}