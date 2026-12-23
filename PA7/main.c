/*
	Author: Max Gadeberg
	Class: CPTS 121
	Date: 12/1/2026
	Name: PA7 (Poker)
	Desc: Poker, player vs computer, CLI.
*/

#include "header.h"

int main(void) {
	srand((unsigned)time(NULL)); /* seed random-number generator */

	/* initialize suit array */
	const char* suit[4] = { "Hearts", "Diamonds", "Clubs", "Spades" };

	/* initialize face array */
	const char* face[13] = { "Ace", "Deuce", "Three", "Four", "Five", "Six", "Seven", "Eight",
		"Nine", "Ten", "Jack", "Queen", "King" };

	// game loop
	while (1) {
		menu(); // display menu, continue when play is chosen

		/* initalize deck array */
		int deck[4][13] = { 0 };
		Hand player_hand;
		Hand computer_hand;
		int card_count = 0;

		shuffle(deck);
		deal(deck, face, suit, &player_hand, &card_count); // deal player hand
		deal(deck, face, suit, &computer_hand, &card_count); // deal computer hand

		printf("\nYour Hand:\n");
		print_hand(&player_hand, face, suit);

		printf("\nDealer Hand: [hidden]\n");

		player_draw(deck, &player_hand, &card_count, face, suit);
		dealer_draw(deck, &computer_hand, &card_count);

		printf("\n----- Showdown -----\n");
		printf("\nYour Hand:\n");
		print_hand(&player_hand, face, suit);
		printf("Hand rank: ");
		print_hand_rank(&player_hand);
		printf("\n");

		printf("\nDealer Hand:\n");
		print_hand(&computer_hand, face, suit);
		printf("Hand rank: ");
		print_hand_rank(&computer_hand);
		printf("\n");

		int result = compare_hands(&player_hand, &computer_hand);
		printf("\n");
		if (result > 0) {
			printf("You win!\n");
		}
		else if (result < 0) {
			printf("Dealer wins!\n");
		}
		else {
			printf("It's a tie!\n");
		}
		printf("\n");
	}

	return 0;
}
