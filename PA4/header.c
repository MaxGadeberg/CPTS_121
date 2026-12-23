#include "header.h"

void displayRules() {
	printf("CRAPS RULES:\n1. Bet on Pass Line before the first roll.\n2. First roll: 7 or 11 = WIN; 2, 3, or 12 = LOSE.\n3. If you roll 4, 5, 6, 8, 9, or 10, that number becomes the POINT.\n4. Keep rolling: hit the POINT again before a 7 = WIN.\n5. Roll a 7 before the POINT = LOSE.\n6. Pass Line wins pay 1:1 (bet $10, win $10 profit).");
}

void rollAnimation(void) {
	char frames[] = "|/-\\";

	for (int i = 0; i < 20; i++) {
		printf("\rRolling dice... %c", frames[i % 4]);
		fflush(stdout);

		clock_t start = clock();
		while ((double)(clock() - start) / CLOCKS_PER_SEC < 0.1);
	}

	printf("\rRolling dice... Done!   \n");
}

int rollDice() {

	printf("Press enter to roll the dice...\n");
	getchar();

	rollAnimation();

	int dice1 = (rand() % 6) + 1;
	int dice2 = (rand() % 6) + 1;

	printf("You rolled: %d\n", dice1 + dice2);

	return dice1 + dice2;
}

int getBetAmount(int balance) {
	int bet = 0;
	do {
		printf("Enter your bet amount: ");
		scanf("%d", &bet);
		getchar();
	} while (bet <= 0 || bet > balance);
	return bet;
}

void gameLoop(int balance) {

	int bet = 0;
	char playAgain = 'y';

	while (playAgain == 'y') {

		printf("\n--------------------------------------------------\n");

		bet = getBetAmount(balance);
		printf("Your bet is: $%d\n", bet);

		balance = playRound(balance, bet);

		if (balance <= 0) {
			printf("You are broke! Game over!\n");
			break;
		}

		printf("Your current balance is: $%d\n", balance);
		do {
			printf("Do you want to play again? (y/n): ");
			scanf(" %c", &playAgain);
			getchar();
		} while (playAgain != 'y' && playAgain != 'n');
	}
}

int playRound(int balance, int bet) {

	printf("--------------------------------------------------\n");

	int dieTotal = rollDice();

	if (dieTotal == 7 || dieTotal == 11) {
		printf("You win! +$%d\n", bet);
		balance += bet;
		return balance;
	}
	else if (dieTotal == 2 || dieTotal == 3 || dieTotal == 12) {
		printf("You suck! -$%d\n", bet);
		balance -= bet;
		return balance;
	}
	else {
		int point = dieTotal;

		printf("Your point is: %d\n", point);

		int rollAgain = 0;
		do {
			
			dieTotal = rollDice();

			if (dieTotal == point) {
				printf("You win! +$%d\n", bet);
				balance += bet;
				return balance;
			}
			else if (dieTotal == 7) {
				printf("You suck! -$%d\n", bet);
				balance -= bet;
				return balance;
			}
		} while (1);
	}
}