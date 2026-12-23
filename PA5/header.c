#include "header.h"

void print_menu() {

	int choice;

	do {
		printf("---------------------------------\n");
		printf("1. Show rules\n");
		printf("2. Play game\n");
		printf("3. Exit\n");
		printf("---------------------------------\n");
		printf("Enter your choice: ");
		scanf("%d", &choice);
	} while (choice < 1 || choice > 3);

	if (choice == 1) {
		print_rules();
	}
	else if (choice == 2) {
		printf("Starting the game...\n");
	}
	else {
		printf("Exiting the program...\n");
		exit(0);
	}
}

void print_rules() {
	// Yahtzee rules
	printf("---------------------------------\n");
	printf("YAHTZEE RULES\n"
		"1. Roll 5 dice up to 3 times on your turn.\n"
		"2. Keep any dice you like; reroll the rest.\n"
		"3. Choose one unused score category and record your points.\n"
		"4. Play 13 turns, filling each category once.\n"
		"5. Highest total score wins!\n");
	printf("---------------------------------\n");
	// back to menu
	print_menu();
}

void roll_animation(void) {
	printf("---------------------------------\n");
	for (int i = 0; i < 10; i++) {
		printf("\rRolling... %d ", rand() % 6 + 1);
		fflush(stdout);

		clock_t start = clock();
		while ((double)(clock() - start) / CLOCKS_PER_SEC < 0.1) {
		}
	}
	printf("\n");
}

void roll_dice(int dice[], int num_dice) {

	printf("Press any key to roll the dice...\n");
	int c; while ((c = getchar()) != '\n' && c != EOF) {} if (c != EOF) getchar(); // press any key break

	roll_animation();
	int i = 0;
	for (i = 0; i < num_dice; i++) {
		dice[i] = rand() % 6 + 1; // roll a die (1-6)
	}
}

void reroll_dice(int dice[], int count, int pos[]) {

	for (int i = 0; i < count; i++) {

		dice[pos[i]] = rand() % 6 + 1;

	}
}

char roll_loop(int dice[], int player) {

	printf("-------------PLAYER %d------------\n", player);

	roll_dice(dice, 5);

	printf("Player %d rolled: ", player);

	for (int i = 0; i < 5; i++) {
		printf("%d ", dice[i]);
	}
	printf("\n");

	char choice;
	do {
		printf("\nUse roll for combo? ");
		scanf(" %c", &choice);
	} while (choice != 'n' && choice != 'N' && choice != 'y' && choice != 'Y');

	return choice;
}

void choice_loop(int dice[], int combos[], int player, char choice) {

	printf("---------------------------------\n");
	int rerolls = 0;

	while ((choice == 'n' || choice == 'N') && rerolls < 2) {
		int reroll_pos[5] = { 0 };
		int count, index;

		printf("How many dice to reroll? ");
		scanf("%d", &count);

		if (count < 1) count = 1;
		if (count > 5) count = 5;

		printf("Which dice to reroll? choose index(s) (1-5) ");
		for (int i = 0; i < count; i++) {
			scanf("%d", &index);
			if (index >= 1 && index <= 5)
				reroll_pos[i] = index - 1;
		}

		reroll_dice(dice, count, reroll_pos);
		rerolls++;

		for (int i = 0; i < 5; i++) {
			printf("%d ", dice[i]);
		}
		printf("\n");

		if (rerolls < 2) {
			printf("Use roll for combo? ");
			scanf(" %c", &choice);
		}
		else {
			choice = 'y';
		}
	}

	if (choice == 'y' || choice == 'Y') {

		int combo = 0;
		int point = 0;

		do {

			print_combos(combos, 13, player);
			printf("Choose a combo: ");
			scanf("%d", &combo);

		} while (combos[combo] != -1);

		if (combo >= 1 && combo <= 6) {
			point = sum_of_dice(dice, 5, combo);
		}
		else if (combo == 7) {
			point = dice_kind(dice, 5, 3);
		}
		else if (combo == 8) {
			point = dice_kind(dice, 5, 4);
		}
		else if (combo == 9) {
			point = full_house(dice, 5);
		}
		else if (combo == 10) {
			point = straight(dice, 5, 4);
		}
		else if (combo == 11) {
			point = straight(dice, 5, 5);
		}
		else if (combo == 12) {
			point = dice_kind(dice, 5, 5);
		}
		else if (combo == 13) {
			point = chance(dice, 5);
		}
		combos[combo] = point;

	}

}

int sum_of_dice(int dice[], int count, int die) {
	int n = 0;

	for (int i = 0; i < count; i++) {
		if (dice[i] == die) {
			n += die;
		};
	}

	return n;
}

int dice_kind(int dice[], int count, int kind) {
	int arr[6] = { 0 };
	int tot = 0;

	for (int i = 0; i < count; i++) {
		tot += dice[i];
		arr[dice[i] - 1]++;
	}

	for (int i = 0; i < 6; i++) {
		if (arr[i] == kind) {
			return tot;
		}
	}

	return 0;
}

int full_house(int dice[], int count) {
	int arr[6] = { 0 };

	for (int i = 0; i < count; i++) {
		arr[dice[i] - 1]++;
	}

	int two = 0;
	int three = 0;

	for (int i = 0; i < 6; i++) {
		if (arr[i] == 2) {
			two = 1;
		}
		else if (arr[i] == 3) {
			three = 1;
		}
	}

	if (two == 1 && three == 1) {
		return 25;
	}

	return 0;
}

int straight(int dice[], int count, int amount) {
	int arr[6] = { 0 };

	for (int i = 0; i < count; i++) {
		arr[dice[i] - 1]++;
	}

	for (int start = 0; start <= 6 - amount; start++) {
		int consecutive = 1;

		for (int i = start; i < start + amount; i++) {
			if (arr[i] == 0) {
				consecutive = 0;
				break;
			}
		}

		if (consecutive) {
			if (amount == 4) return 30;
			if (amount == 5) return 40;
		}
	}

	return 0;
}

int chance(int dice[], int count) {
	int n = 0;

	for (int i = 0; i < count; i++) {
		n += dice[i];
	}

	return n;
}

void print_combos(int combos[], int count, int player) {
	printf("\n-------------PLAYER %d------------\n", player);

	if (count > 7)  printf("1. Sum of 1's: [%d]\t7. Three-of-a-kind: [%d]\n", combos[1], combos[7]);
	if (count > 8)  printf("2. Sum of 2's: [%d]\t8. Four-of-a-kind: [%d]\n", combos[2], combos[8]);
	if (count > 9)  printf("3. Sum of 3's: [%d]\t9. Full house: [%d]\n", combos[3], combos[9]);
	if (count > 10) printf("4. Sum of 4's: [%d]\t10. Small straight: [%d]\n", combos[4], combos[10]);
	if (count > 11) printf("5. Sum of 5's: [%d]\t11. Large straight: [%d]\n", combos[5], combos[11]);
	if (count > 12) printf("6. Sum of 6's: [%d]\t12. Yahtzee: [%d]\n", combos[6], combos[12]);
	if (count > 13) printf("13. Chance: [%d]\n", combos[13]);
	printf("\n");
}
