/*
Author: Max Gadeberg
Class: CPT_S 121, WSU
Date: 2026-11-09
Version: 1.0
Description: BattleShip game.
*/

#include "header.h"

int main(void)
{
	// seed the random number generator	
	srand(time(NULL));

	// player1 (person)
	char player1[10][10] = { { '-', '-', '-', '-', '-', '-', '-', '-', '-', '-' }, { '-', '-', '-', '-', '-', '-', '-', '-', '-', '-' }, { '-', '-', '-', '-', '-', '-', '-', '-', '-', '-' }, { '-', '-', '-', '-', '-', '-', '-', '-', '-', '-' }, { '-', '-', '-', '-', '-', '-', '-', '-', '-', '-' }, { '-', '-', '-', '-', '-', '-', '-', '-', '-', '-' }, { '-', '-', '-', '-', '-', '-', '-', '-', '-', '-' }, { '-', '-', '-', '-', '-', '-', '-', '-', '-', '-' }, { '-', '-', '-', '-', '-', '-', '-', '-', '-', '-' }, { '-', '-', '-', '-', '-', '-', '-', '-', '-', '-' }, };
	char player1_target[10][10] = { { '-', '-', '-', '-', '-', '-', '-', '-', '-', '-' }, { '-', '-', '-', '-', '-', '-', '-', '-', '-', '-' }, { '-', '-', '-', '-', '-', '-', '-', '-', '-', '-' }, { '-', '-', '-', '-', '-', '-', '-', '-', '-', '-' }, { '-', '-', '-', '-', '-', '-', '-', '-', '-', '-' }, { '-', '-', '-', '-', '-', '-', '-', '-', '-', '-' }, { '-', '-', '-', '-', '-', '-', '-', '-', '-', '-' }, { '-', '-', '-', '-', '-', '-', '-', '-', '-', '-' }, { '-', '-', '-', '-', '-', '-', '-', '-', '-', '-' }, { '-', '-', '-', '-', '-', '-', '-', '-', '-', '-' }, };
	// player2 (computer)
	char player2[10][10] = { { '-', '-', '-', '-', '-', '-', '-', '-', '-', '-' }, { '-', '-', '-', '-', '-', '-', '-', '-', '-', '-' }, { '-', '-', '-', '-', '-', '-', '-', '-', '-', '-' }, { '-', '-', '-', '-', '-', '-', '-', '-', '-', '-' }, { '-', '-', '-', '-', '-', '-', '-', '-', '-', '-' }, { '-', '-', '-', '-', '-', '-', '-', '-', '-', '-' }, { '-', '-', '-', '-', '-', '-', '-', '-', '-', '-' }, { '-', '-', '-', '-', '-', '-', '-', '-', '-', '-' }, { '-', '-', '-', '-', '-', '-', '-', '-', '-', '-' }, { '-', '-', '-', '-', '-', '-', '-', '-', '-', '-' }, };
	random_ship_placement(player2); // random ship placement for player2 (computer)

	FILE* log_file = fopen("battleship.txt", "w");

	printf("--- Welcome to BattleShip! ---\n\n");
    print_rules();

	clear_screen();

	int choice = 0;
	do {
		printf("1. Enter positions of ships manually.\n");
		printf("2. Allow the program to randomly select positions of ships.\n");
		printf("\nChoose an option: ");
		scanf("%d", &choice);
	} while (choice != 1 && choice != 2);

	if (choice == 1) {
		clear_screen();
		printf("Player 1, place your ships:\n\n");
		print_board(player1);
		ship_placement(player1);
		print_board(player1);
		//clear_screen();
	}
	else {
		clear_screen();
		printf("Player 1, random ship placement:\n\n");
		random_ship_placement(player1);
		print_board(player1);
		//clear_screen();
	}

	press_any_key();
	clear_screen();

	game_loop(player1, player2, player1_target, log_file);

	fclose(log_file);

	return 0;
}
