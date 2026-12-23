#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// define structs
typedef struct {
	int face_index;
	int suit_index;
} Card;

typedef struct {
	Card cards[5];
} Hand;

// deals a hand of 5 cards to the player or computer
void deal(const int wDeck[][13], const char* wFace[], const char* wSuit[], Hand *hand, int *card_count);

// draws/replaces cards in a hand from the deck
void draw_cards(const int wDeck[][13], Hand *hand, int *card_count, int replace_indices[], int num_replace);

// shuffles the deck of cards
void shuffle(int wDeck[][13]);

// displays the menu; returns when user chooses play, exits on exit
void menu();

// prints the hand of the player or computer
void print_hand(Hand* hand, const char* wFace[], const char* wSuit[]);

// hand evaluation
int contains_pair(Hand* hand);
int contains_two_pairs(Hand* hand);
int contains_three_of_a_kind(Hand* hand);
int contains_four_of_a_kind(Hand* hand);
int contains_full_house(Hand* hand);
int contains_flush(Hand* hand);
int contains_straight(Hand* hand);

// returns hand rank
int get_hand_rank(Hand* hand);

// prints the name of the hand rank
void print_hand_rank(Hand* hand);

// player replaces up to 3 cards
void player_draw(const int wDeck[][13], Hand *hand, int *card_count, const char* wFace[], const char* wSuit[]);

// dealer auto replaces up to 3 unneeded cards
void dealer_draw(const int wDeck[][13], Hand *hand, int *card_count);

// compares hands, 1 player wins, -1 dealer wins, 0 tie
int compare_hands(Hand* player, Hand* dealer);
