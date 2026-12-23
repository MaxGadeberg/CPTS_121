#include "header.h"


int main() {

	srand(time(NULL));
	print_menu();
	
	// init varibles
	int dice_1[5] = { 0 };
	int combos_1[14] = { 0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 };
	int dice_2[5] = { 0 };
	int combos_2[14] = { 0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 };

	int done_1 = 0;
	int done_2 = 0;

	// finish loop
	while (done_1 == 0 && done_2 == 0) {

		//player 1
		if (done_1 == 0) {
			char choice_1 = roll_loop(dice_1, 1);
			choice_loop(dice_1, combos_1, 1, choice_1);
			print_combos(combos_1, 14, 1);

			int done_1 = 1;
			for (int i = 0; i < 14; i++) {
				if (combos_1[i] == -1) {
					done_1 = 0;
				}
			}
		}
	
		//player 2
		if (done_2 == 0) {
			char choice_2 = roll_loop(dice_2, 2);
			choice_loop(dice_2, combos_2, 2, choice_2);
			print_combos(combos_2, 14, 2);

			int done_2 = 1;
			for (int i = 0; i < 14; i++) {
				if (combos_2[i] == -1) {
					done_2 = 0;
				}
			}
		}
	}

	// game finished
	int score_1 = 0;
	int upper_1 = 0;
	int score_2 = 0;
	int upper_2 = 0;

	// tally player 1
	for (int i = 1; i < 13; i++) {
		if (i <= 6) {
			upper_1 += combos_1[i];
		}
		score_1 += combos_1[i];
	}

	// tally player 2
	for (int i = 1; i < 13; i++) {
		if (i <= 6) {
			upper_2 += combos_2[i];
		}
		score_2 += combos_2[i];
	}

	// determine bonus
	if (score_1 >= 63) score_1 += 35;
	if (score_2 >= 63) score_2 += 35;

	// determine winner
	if (score_1 > score_2) {
		printf("\n-----------PLAYER 1 WINS----------\n");
		printf("Player 1 scored %d\n", score_1);
		printf("Player 2 scored %d\n", score_2);
	}
	else if (score_1 < score_2) {
		printf("\n-----------PLAYER 2 WINS----------\n");
		printf("Player 1 scored %d\n", score_1);
		printf("Player 2 scored %d\n", score_2);
	}
	else {
		printf("\n-------------TIED GAME------------\n");
		printf("Player 1 scored %d\n", score_1);
		printf("Player 2 scored %d\n", score_2);
	}

	return 0;
}