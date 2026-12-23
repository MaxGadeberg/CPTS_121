#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <windows.h>

// simple press any key helper func
void press_any_key();

// clear the screen
void clear_screen();

// simple random animation helper func
void random_animation(void);

// print battleship rules
void print_rules();

// print board (accepts player 2d arr)
void print_board(char player[10][10]);

// print target board (for player 1)
void print_target_board(char player_target[10][10]);

// validate ship placement (accepts positions 2d arr, player 2d arr, and ship size)
int validate_ship_placement(int positions[5][5], char player[10][10], int ship_size);

// random ship placement (accepts player 2d arr) (used automatically for player 2 and optionally for player 1)
void random_ship_placement(char player[10][10]);

// ship placement (accepts player 2d arr) (used for player 1)
void ship_placement(char player[10][10]);

// main game loop (accepts player 1 and player 2 2d arrs, player 1 target 2d arr, and log file pointer)
void game_loop(char player1[10][10], char player2[10][10], char player1_target[10][10], FILE *log_file);
