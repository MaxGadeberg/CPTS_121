#include "header.h"

#include <stdio.h>

void press_any_key(void) {
    int ch;

    // Consume leftover input through the previous line's newline.
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }

    printf("\nPress Enter to continue...\n\n");

    // Wait for a new line.
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

void clear_screen() {
	#ifdef _WIN32
		system("cls");
	#else
		system("clear");
	#endif
}

void random_animation(void)
{
	const char* frames[] = { "|", "/", "-", "\\" };

	for (int i = 0; i < 10; i++) {
		printf("\r%s", frames[i % 4]);
		fflush(stdout);
		Sleep(100);  // milliseconds
	}

	printf("\r\n");
}

void print_rules() {
	printf("Battleship rules:\n"
		"1. Each player places their ships on a hidden grid.\n"
		"2. Players take turns calling out a coordinate, such as B4.\n"
		"3. The opponent says whether the guess is a hit or a miss.\n"
		"4. Mark hits and misses on your tracking grid.\n"
		"5. Sink a ship by hitting every space it occupies.\n"
		"6. The first player to sink all of the opponent's ships wins!\n");
	press_any_key();
}

void print_board(char player[10][10]) {

	printf("\n------Player's Board------\n");
	// print the board with 0-9 on the top and left for the indexes
	for (int i = 0; i < 11; i++) {
		for (int j = 0; j < 11; j++) {
			if (i == 0 && j == 0) {
				printf("  ");
			}
			else if (i == 0) {
				printf("%d ", j-1);
			}
			else if (j == 0) {
				printf("%d ", i-1);
			}
			else {
				printf("%c ", player[i-1][j-1]);
			}
		}
		printf("\n");
	}
	printf("\n");
}

void print_target_board(char player_target[10][10]) {
	printf("\n------Target Board------\n");
	// print the board with 0-9 on the top and left for the indexes
	for (int i = 0; i < 11; i++) {
		for (int j = 0; j < 11; j++) {
			if (i == 0 && j == 0) {
				printf("  ");
			}
			else if (i == 0) {
				printf("%d ", j-1);
			}
			else if (j == 0) {
				printf("%d ", i-1);
			}
			else {
				printf("%c ", player_target[i-1][j-1]);
			}
		}
		printf("\n");
	}
	printf("\n");
}

int validate_ship_placement(int position[10], char player[10][10], int ship_size) {

	// ex. 
	// 0 1 0 2 0 3 0 4 0 5
	// x y x y x y x y x y
	// row, column, row, column, ...
	// x is the row, y is the column
	
	// ship must be placed on the board
	for (int i = 0; i < ship_size; i++) {
        int row = position[2 * i];
        int col = position[2 * i + 1];

        if (row < 0 || row >= 10 || col < 0 || col >= 10) {
            return 0;
        }
    }

	int same_row = 1;
    int same_col = 1;

    for (int i = 1; i < ship_size; i++) {
        if (position[i * 2] != position[0]) {
            same_row = 0;
        }
        if (position[i * 2 + 1] != position[1]) {
            same_col = 0;
        }
    }

    // dont allow diagonal placements, determine by checking that all row or column values are the same
    if (!same_row && !same_col) {
        return 0;
    }


	// verify that every consecutive cell in the list is adjacent.
    for (int i = 0; i < ship_size - 1; i++) {
        int row1 = position[i * 2];
        int col1 = position[i * 2 + 1];
        int row2 = position[(i + 1) * 2];
        int col2 = position[(i + 1) * 2 + 1];

        int distance = same_row ? abs(col1 - col2) : abs(row1 - row2);
        if (distance != 1) {
            return 0;
        }
    }

	// ship cannot overlap with other ships
	for (int i = 0; i < ship_size; i++) {
		if (player[position[i*2]][position[i*2 + 1]] != '-') {
			return 0;
		}
	}
	
	return 1;
}

void random_ship_placement(char player[10][10]) {
    int ship_sizes[5] = {5, 4, 3, 3, 2};

    for (int i = 0; i < 5; i++) {
        int positions[10];  // row, col pairs, up to 5 cells
        int valid = 0;

        while (!valid) {
            int row = rand() % 10;
            int col = rand() % 10;
            int horizontal = rand() % 2;

            for (int j = 0; j < ship_sizes[i]; j++) {
                positions[2 * j]     = row + (horizontal ? 0 : j);
                positions[2 * j + 1] = col + (horizontal ? j : 0);
            }

            valid = validate_ship_placement(positions, player, ship_sizes[i]);
        }

		// handle r and s being same length
		char ship_type[5] = {'c', 'b', 'r', 's', 'd'};
        for (int j = 0; j < ship_sizes[i]; j++) {
            player[positions[2 * j]][positions[2 * j + 1]] = ship_type[i];
        }
    }
}

void ship_placement(char player[10][10]) {

	int ship_sizes[5] = { 5, 4, 3, 3, 2 }; // Carrier, Battleship, Cruiser, Submarine, Destroyer
	int positions[5][10]; // store positions for each ship, 5 ships, 10 positions each


	do {
		// ask for the positions of the Carrier
		printf("\nPlease enter the cells to place the Carrier across as indexes (row, column) (e.g., 0 1 0 2 0 3 0 4 0 5): ");
		scanf("%d %d %d %d %d %d %d %d %d %d", &positions[0][0], &positions[0][1], &positions[0][2], &positions[0][3], &positions[0][4], &positions[0][5], &positions[0][6], &positions[0][7], &positions[0][8], &positions[0][9]);

	} while (validate_ship_placement(positions[0], player, ship_sizes[0]) == 0);

	// place the Carrier
	for (int i = 0; i < 5; i++) {
		int row = positions[0][i * 2];
		int col = positions[0][i * 2 + 1];
		player[row][col] = 'c';
	}
	// print the board
	print_board(player);


	do {
		// ask for the positions of the Battleship
		printf("\nPlease enter the cells to place the Battleship across as indexes (row, column) (e.g., 0 1 0 2 0 3 0 4): ");
		scanf("%d %d %d %d %d %d %d %d", &positions[1][0], &positions[1][1], &positions[1][2], &positions[1][3], &positions[1][4], &positions[1][5], &positions[1][6], &positions[1][7]);
	} while (validate_ship_placement(positions[1], player, ship_sizes[1]) == 0);
	
	// place the Battleship
	for (int i = 0; i < 4; i++) {
		int row = positions[1][i * 2];
		int col = positions[1][i * 2 + 1];
		player[row][col] = 'b';
	}
	// print the board
	print_board(player);


	do {
		// ask for the positions of the Cruiser
		printf("\nPlease enter the cells to place the Cruiser across as indexes (row, column) (e.g., 0 1 0 2 0 3): ");
		scanf("%d %d %d %d %d %d", &positions[2][0], &positions[2][1], &positions[2][2], &positions[2][3], &positions[2][4], &positions[2][5]);
	} while (validate_ship_placement(positions[2], player, ship_sizes[2]) == 0);

	// place the Cruiser
	for (int i = 0; i < 3; i++) {
		int row = positions[2][i * 2];
		int col = positions[2][i * 2 + 1];
		player[row][col] = 'r';
	}
	// print the board
	print_board(player);


	do {
	// ask for the positions of the Submarine
	printf("\nPlease enter the cells to place the Submarine across as indexes (row, column) (e.g., 0 1 0 2 0 3): ");
	scanf("%d %d %d %d %d %d", &positions[3][0], &positions[3][1], &positions[3][2], &positions[3][3], &positions[3][4], &positions[3][5]);
	} while (validate_ship_placement(positions[3], player, ship_sizes[3]) == 0);

	// place the Submarine
	for (int i = 0; i < 3; i++) {
		int row = positions[3][i * 2];
		int col = positions[3][i * 2 + 1];
		player[row][col] = 's';
	}
	// print the board
	print_board(player);


	do {
	// ask for the positions of the Destroyer
	printf("\nPlease enter the cells to place the Destroyer across as indexes (row, column) (e.g., 0 1 0 2): ");
	scanf("%d %d %d %d", &positions[4][0], &positions[4][1], &positions[4][2], &positions[4][3]);
	} while (validate_ship_placement(positions[4], player, ship_sizes[4]) == 0);
	
	// place the Destroyer
	for (int i = 0; i < 2; i++) {
		int row = positions[4][i * 2];
		int col = positions[4][i * 2 + 1];
		player[row][col] = 'd';
	}
	// print the board
	print_board(player);

	return;
}

void game_loop(char player1[10][10], char player2[10][10], char player1_target[10][10], FILE *log_file) {

	// stats struct
	typedef struct {
		int total_shots;
		int total_hits;
		int total_misses;
		int hits_to_misses_ratio;
		int won;

	} player1_stats;

	typedef struct {
		int total_shots;
		int total_hits;
		int total_misses;
		int hits_to_misses_ratio;
		int won;

	} player2_stats;

	player1_stats p1_stats = { 0, 0, 0, 0, 0 };
	player2_stats p2_stats = { 0, 0, 0, 0, 0 };

	// choose a random player to go first
	int first_player = rand() % 2;
	if (first_player == 0) {
		printf("Player 1 goes first\n");
	}
	else {
		printf("Player 2 goes first\n");
	}

	int winner = 0;

	int player1_c_sunk = 0;
	int player1_b_sunk = 0;
	int player1_r_sunk = 0;
	int player1_s_sunk = 0;
	int player1_d_sunk = 0;

	int player2_c_sunk = 0;
	int player2_b_sunk = 0;
	int player2_r_sunk = 0;
	int player2_s_sunk = 0;
	int player2_d_sunk = 0;

	// game loop
	while (1) {

		print_target_board(player1_target);
		print_board(player1);

		// player 1's turn
		if (first_player == 0) {
			int target_row = 0;
			int target_col = 0;

			printf("Player 1's turn\n");
			// ask for the target
			printf("Please enter the target as indexes (row, column) (e.g., 0 1): ");
			scanf(" %d %d", &target_row, &target_col);

			// print and log the target
			fprintf(log_file, "Player 1 is targeting (%d, %d)\n", target_row, target_col);
			fflush(log_file);
			printf("Player 1 is targeting (%d, %d)\n", target_row, target_col);
			p1_stats.total_shots++;

			random_animation();
			// check if the target is a hit or a miss
			if (player2[target_row][target_col] != '-') {
				printf("Hit!\n");
				player2[target_row][target_col] = 'X';
				player1_target[target_row][target_col] = 'X';
				fprintf(log_file, "Player 1 hit a ship at (%d, %d)\n", target_row, target_col);
				fflush(log_file);
				p1_stats.total_hits++;
				random_animation();
			}
			else {
				printf("Miss!\n");
				player1_target[target_row][target_col] = 'O';
				fprintf(log_file, "Player 1 missed at (%d, %d)\n", target_row, target_col);
				p1_stats.total_misses++;
				fflush(log_file);
				random_animation();
			}

			// sunk logic (iterate through board looking for each ship's char), if the char is not found, it was sunk:
			int c_count = 0;
			int b_count = 0;
			int r_count = 0;
			int s_count = 0;
			int d_count = 0;

			for (int i = 0; i < 10; i++) {
				for (int j = 0; j < 10; j++) {
					if (player2[i][j] == 'c') {
						c_count++;
					} else if (player2[i][j] == 'b') {
						b_count++;
					} else if (player2[i][j] == 'r') {
						r_count++;
					} else if (player2[i][j] == 's') {
						s_count++;
					} else if (player2[i][j] == 'd') {
						d_count++;
					}
				}
			}
			if (c_count == 0 && player1_c_sunk == 0) {
				printf("Player 1 has sunk the Carrier!\n");
				fprintf(log_file, "Player 1 has sunk the Carrier!\n");
				fflush(log_file);
				random_animation();
				player1_c_sunk = 1;
			} else if (b_count == 0 && player1_b_sunk == 0) {
				printf("Player 1 has sunk the Battleship!\n");
				fprintf(log_file, "Player 1 has sunk the Battleship!\n");
				fflush(log_file);
				random_animation();
				player1_b_sunk = 1;
			} else if (r_count == 0 && player1_r_sunk == 0) {
				printf("Player 1 has sunk the Cruiser!\n");
				fprintf(log_file, "Player 1 has sunk the Cruiser!\n");
				fflush(log_file);
				random_animation();
				player1_r_sunk = 1;
			} else if (s_count == 0 && player1_s_sunk == 0) {
				printf("Player 1 has sunk the Submarine!\n");
				fprintf(log_file, "Player 1 has sunk the Submarine!\n");
				fflush(log_file);
				random_animation();
				player1_s_sunk = 1;
			} else if (d_count == 0 && player1_d_sunk == 0) {
				printf("Player 1 has sunk the Destroyer!\n");
				fprintf(log_file, "Player 1 has sunk the Destroyer!\n");
				fflush(log_file);
				random_animation();
				player1_d_sunk = 1;
			}
			if (c_count == 0 && b_count == 0 && r_count == 0 && s_count == 0 && d_count == 0) {
				printf("Player 1 has sunk all of Player 2's ships!\n");
				fprintf(log_file, "Player 1 has sunk all of Player 2's ships!\n");
				fflush(log_file);
				random_animation();
				winner = 1;
				break;
			}

			clear_screen();
		} else { // player 2's turn (computer)
			printf("Player 2's turn\n");
			random_animation();
			// choose a random target
			int target_row = rand() % 10;
			int target_col = rand() % 10;

			// print and log the target
			fprintf(log_file, "Player 2 is targeting (%d, %d)\n", target_row, target_col);
			fflush(log_file);
			printf("Player 2 is targeting (%d, %d)\n", target_row, target_col);

			// check if the target is a hit or a miss
			p2_stats.total_shots++;
			if (player1[target_row][target_col] != '-' && player1[target_row][target_col] != 'O') {
				printf("Hit!\n");
				fprintf(log_file, "Player 2 hit a ship at (%d, %d)\n", target_row, target_col);
				fflush(log_file);
				player1[target_row][target_col] = 'X';
				p2_stats.total_hits++;
				random_animation();
			}
			else {
				printf("Miss!\n");
				fprintf(log_file, "Player 2 missed at (%d, %d)\n", target_row, target_col);
				fflush(log_file);
				p2_stats.total_misses++;
				player1[target_row][target_col] = 'O';
				random_animation();
			}

			// sunk logic (iterate through board looking for each ship's char), if the char is not found, it was sunk:
			int c_count = 0;
			int b_count = 0;
			int r_count = 0;
			int s_count = 0;
			int d_count = 0;

			for (int i = 0; i < 10; i++) {
				for (int j = 0; j < 10; j++) {
					if (player1[i][j] == 'c') {
						c_count++;
					} else if (player1[i][j] == 'b') {
						b_count++;
					} else if (player1[i][j] == 'r') {
						r_count++;
					} else if (player1[i][j] == 's') {
						s_count++;
					} else if (player1[i][j] == 'd') {
						d_count++;
					}
				}
			}
			if (c_count == 0 && player2_c_sunk == 0) {
				printf("Player 2 has sunk the Carrier!\n");
				fprintf(log_file, "Player 2 has sunk the Carrier!\n");
				fflush(log_file);
				random_animation();
				player2_c_sunk = 1;
			} else if (b_count == 0 && player2_b_sunk == 0) {
				printf("Player 2 has sunk the Battleship!\n");
				fprintf(log_file, "Player 2 has sunk the Battleship!\n");
				fflush(log_file);
				random_animation();
				player2_b_sunk = 1;
			} else if (r_count == 0 && player2_r_sunk == 0) {
				printf("Player 2 has sunk the Cruiser!\n");
				fprintf(log_file, "Player 2 has sunk the Cruiser!\n");
				fflush(log_file);
				random_animation();
				player2_r_sunk = 1;
			} else if (s_count == 0 && player2_s_sunk == 0) {
				printf("Player 2 has sunk the Submarine!\n");
				fprintf(log_file, "Player 2 has sunk the Submarine!\n");
				fflush(log_file);
				random_animation();
				player2_s_sunk = 1;
			} else if (d_count == 0 && player2_d_sunk == 0) {
				printf("Player 2 has sunk the Destroyer!\n");
				fprintf(log_file, "Player 2 has sunk the Destroyer!\n");
				fflush(log_file);
				random_animation();
				player2_d_sunk = 1;
			}
			if (c_count == 0 && b_count == 0 && r_count == 0 && s_count == 0 && d_count == 0) {
				printf("Player 2 has sunk all of Player 1's ships!\n");
				fprintf(log_file, "Player 2 has sunk all of Player 1's ships!\n");
				fflush(log_file);
				random_animation();
				winner = 2;
				break;
			}

			clear_screen();
		}

		if (winner != 0) {
			break;
		}
		// alternate turns
		first_player = !first_player;
	}

	p1_stats.hits_to_misses_ratio = (double)p1_stats.total_hits / (double)p1_stats.total_misses;
	p2_stats.hits_to_misses_ratio = (double)p2_stats.total_hits / (double)p2_stats.total_misses;

	if (winner == 1) {
		clear_screen();
		printf("Player 1 wins!\n");
		p1_stats.won = 1;
		fprintf(log_file, "Player 1 wins!\n");
		fflush(log_file);
	} else {
		clear_screen();
		printf("Player 2 wins!\n");
		p2_stats.won = 1;
		fprintf(log_file, "Player 2 wins!\n");
		fflush(log_file);
	}

	fprintf(log_file, "\n--- Player 1 Stats ---\n");
	fprintf(log_file, "Total Shots: %d\n", p1_stats.total_shots);
	fprintf(log_file, "Total Hits: %d\n", p1_stats.total_hits);
	fprintf(log_file, "Total Misses: %d\n", p1_stats.total_misses);
	fprintf(log_file, "Hits to Misses Ratio: %d\n", p1_stats.hits_to_misses_ratio);
	fprintf(log_file, "Won: %d\n", p1_stats.won);

	fprintf(log_file, "\n--- Player 2 Stats ---\n");
	fprintf(log_file, "Total Shots: %d\n", p2_stats.total_shots);
	fprintf(log_file, "Total Hits: %d\n", p2_stats.total_hits);
	fprintf(log_file, "Total Misses: %d\n", p2_stats.total_misses);
	fprintf(log_file, "Hits to Misses Ratio: %d\n", p2_stats.hits_to_misses_ratio);
	fprintf(log_file, "Won: %d\n", p2_stats.won);
}
