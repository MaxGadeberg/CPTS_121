#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// prints menu
void print_menu();

// prints rules
void print_rules();

// prints a roll animation (used in roll_dice())
void roll_animation();

// rolls dices, accepts dice arr and num of dice, no return
void roll_dice(int dice[], int num_dice);

// rerolls dice at indexs, accepts dice arr, count (number of dice), and pos (index's of dice to reroll), no return
void reroll_dice(int dice[], int count, int pos[]);

// main rool loop, accepts dice arr, and player as int. returns choice (y/n) as char
char roll_loop(int dice[], int player);

// main choice loop (for rerolls/picking combos), accepts dice arr, combos arr, player as int, and choice as char. no return
void choice_loop(int dice[], int combos[], int player, char choice);

// the following are combo helper functions/validators
int sum_of_dice(int dice[], int count, int die);

int dice_kind(int dice[], int count, int kind);

int full_house(int dice[], int count);

int straight(int dice[], int count, int amount);

int chance(int dice[], int count);

// prints combos as grid, accepts combos arr, count, and player as int
void print_combos(int combos[], int count, int player);