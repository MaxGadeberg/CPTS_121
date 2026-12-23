#include "header.h"

// counts how many of each face are in a hand
void count_faces(Hand* hand, int counts[13]) {
	for (int i = 0; i < 13; i++) {
		counts[i] = 0;
	}
	for (int i = 0; i < 5; i++) {
		counts[hand->cards[i].face_index]++;
	}
}

void deal(const int wDeck[][13], const char* wFace[], const char* wSuit[], Hand *hand, int *card_count)
{
	int row = 0;    /* row number */
	int column = 0; /*column number */

	for (int card = *card_count+1; card < *card_count + 6; card++)
	{
		/* loop through rows of wDeck */
		for (row = 0; row <= 3; row++)
		{
			/* loop through columns of wDeck for current row */
			for (column = 0; column <= 12; column++)
			{
				/* if slot contains current card, add to hand */
				if (wDeck[row][column] == card)
				{
					hand->cards[card - *card_count - 1].face_index = column;
					hand->cards[card - *card_count - 1].suit_index = row;
				}
			}
		}
	}
	*card_count += 5;
}

void draw_cards(const int wDeck[][13], Hand *hand, int *card_count, int replace_indices[], int num_replace)
{
	for (int i = 0; i < num_replace; i++)
	{
		(*card_count)++;
		int card = *card_count;

		for (int row = 0; row <= 3; row++)
		{
			for (int column = 0; column <= 12; column++)
			{
				if (wDeck[row][column] == card)
				{
					hand->cards[replace_indices[i]].face_index = column;
					hand->cards[replace_indices[i]].suit_index = row;
				}
			}
		}
	}
}

void shuffle(int wDeck[][13])
{
	int row = 0;    /* row number */
	int column = 0; /*column number */
	int card = 0;   /* card counter */

	/* for each of the 52 cards, choose slot of deck randomly */
	for (card = 1; card <= 52; card++)
	{
		/* choose new random location until unoccupied slot found */
		do
		{
			row = rand() % 4;
			column = rand() % 13;
		} while (wDeck[row][column] != 0);

		/* place card number in chosen slot of deck */
		wDeck[row][column] = card;
	}
}

void menu() {

	int choice;
	do {
		printf("--------------------------\n");
		printf("Welcome to Poker!\n");
		printf("1. Play Game\n");
		printf("2. Print Rules\n");
		printf("3. Exit\n");
		printf("--------------------------\n");
		printf("Choice: ");
		scanf("%d", &choice);

		if (choice == 2) {
			printf("--------------------------\n");
			printf("5-Card Draw Poker Rules:\n");
			printf("1. You and the dealer each get 5 cards.\n");
			printf("2. You may replace up to 3 cards.\n");
			printf("3. The dealer replaces up to 3 cards automatically.\n");
			printf("4. Best hand wins (pair, two pair, three of a kind,\n");
			printf("   straight, flush, full house, four of a kind).\n");
			printf("--------------------------\n");
		}
		else if (choice == 3) {
			printf("--------------------------\n");
			printf("Thanks for playing!\n");
			printf("--------------------------\n");
			exit(0);
		}
	} while (choice != 1);
}

void print_hand(Hand* hand, const char* wFace[], const char* wSuit[]) {
	for (int i = 0; i < 5; i++) {
		printf("%d: %s of %s\n", i + 1, wFace[hand->cards[i].face_index], wSuit[hand->cards[i].suit_index]);
	}
}

int contains_pair(Hand* hand) {
	int counts[13];
	count_faces(hand, counts);

	for (int i = 0; i < 13; i++) {
		if (counts[i] == 2) {
			return 1;
		}
	}
	return 0;
}

int contains_two_pairs(Hand* hand) {
	int counts[13];
	count_faces(hand, counts);

	int pairs = 0;
	for (int i = 0; i < 13; i++) {
		if (counts[i] == 2) {
			pairs++;
		}
	}
	return pairs == 2;
}

int contains_three_of_a_kind(Hand* hand) {
	int counts[13];
	count_faces(hand, counts);

	for (int i = 0; i < 13; i++) {
		if (counts[i] == 3) {
			return 1;
		}
	}
	return 0;
}

int contains_four_of_a_kind(Hand* hand) {
	int counts[13];
	count_faces(hand, counts);

	for (int i = 0; i < 13; i++) {
		if (counts[i] == 4) {
			return 1;
		}
	}
	return 0;
}

int contains_full_house(Hand* hand) {
	return contains_three_of_a_kind(hand) && contains_pair(hand);
}

int contains_flush(Hand* hand) {
	int suit = hand->cards[0].suit_index;
	for (int i = 1; i < 5; i++) {
		if (hand->cards[i].suit_index != suit) {
			return 0;
		}
	}
	return 1;
}

int contains_straight(Hand* hand) {
	int vals[5];
	for (int i = 0; i < 5; i++) {
		vals[i] = hand->cards[i].face_index;
	}

	/* sort face indices ascending */
	for (int i = 0; i < 4; i++) {
		for (int j = 0; j < 4 - i; j++) {
			if (vals[j] > vals[j + 1]) {
				int temp = vals[j];
				vals[j] = vals[j + 1];
				vals[j + 1] = temp;
			}
		}
	}

	/* duplicates cannot form a straight */
	for (int i = 0; i < 4; i++) {
		if (vals[i] == vals[i + 1]) {
			return 0;
		}
	}

	/* normal run, including A-2-3-4-5 (Ace index 0) */
	if (vals[4] - vals[0] == 4) {
		return 1;
	}

	/* Ace-high: 10 J Q K A */
	if (vals[0] == 0 && vals[1] == 9 && vals[2] == 10 && vals[3] == 11 && vals[4] == 12) {
		return 1;
	}

	return 0;
}

int get_hand_rank(Hand* hand) {
	if (contains_four_of_a_kind(hand)) {
		return 7;
	}
	if (contains_full_house(hand)) {
		return 6;
	}
	if (contains_flush(hand)) {
		return 5;
	}
	if (contains_straight(hand)) {
		return 4;
	}
	if (contains_three_of_a_kind(hand)) {
		return 3;
	}
	if (contains_two_pairs(hand)) {
		return 2;
	}
	if (contains_pair(hand)) {
		return 1;
	}
	return 0;
}

void print_hand_rank(Hand* hand) {
	switch (get_hand_rank(hand)) {
		case 7: printf("Four of a Kind"); break;

		case 6: printf("Full House"); break;

		case 5: printf("Flush"); break;

		case 4: printf("Straight"); break;

		case 3: printf("Three of a Kind"); break;

		case 2: printf("Two Pair"); break;

		case 1: printf("One Pair"); break;

		default: printf("High Card"); break;
	}
}

void player_draw(const int wDeck[][13], Hand *hand, int *card_count, const char* wFace[], const char* wSuit[]) {
	int num_replace = 0;

	printf("\nHow many cards would you like to replace (0-3)? ");
	scanf("%d", &num_replace);

	if (num_replace < 0) {
		num_replace = 0;
	}
	if (num_replace > 3) {
		num_replace = 3;
	}

	if (num_replace == 0) {
		return;
	}

	int replace_indices[3] = { 0 };
	for (int i = 0; i < num_replace; i++) {
		int card_num = 0;
		printf("Enter card number to replace (1-5): ");
		scanf("%d", &card_num);
		replace_indices[i] = card_num - 1;
	}

	draw_cards(wDeck, hand, card_count, replace_indices, num_replace);

	printf("\nYour new hand:\n");
	print_hand(hand, wFace, wSuit);
}

void dealer_draw(const int wDeck[][13], Hand *hand, int *card_count) {
	int counts[13];
	int discard[3] = { 0 };
	int num_discard = 0;

	count_faces(hand, counts);

	/* already strong - keep all */
	if (contains_four_of_a_kind(hand) || contains_full_house(hand) ||
		contains_flush(hand) || contains_straight(hand)) {
		printf("\nDealer stands pat.\n");
		return;
	}

	if (contains_three_of_a_kind(hand)) {
		/* keep the three, discard the other two */
		int three_face = -1;
		for (int i = 0; i < 13; i++) {
			if (counts[i] == 3) {
				three_face = i;
			}
		}
		for (int i = 0; i < 5; i++) {
			if (hand->cards[i].face_index != three_face) {
				discard[num_discard++] = i;
			}
		}
	}
	else if (contains_two_pairs(hand)) {
		/* discard the kicker */
		for (int i = 0; i < 5; i++) {
			if (counts[hand->cards[i].face_index] == 1) {
				discard[num_discard++] = i;
			}
		}
	}
	else if (contains_pair(hand)) {
		/* keep the pair, discard the other three */
		int pair_face = -1;
		for (int i = 0; i < 13; i++) {
			if (counts[i] == 2) {
				pair_face = i;
			}
		}
		for (int i = 0; i < 5; i++) {
			if (hand->cards[i].face_index != pair_face) {
				discard[num_discard++] = i;
			}
		}
	}
	else {
		/* high card - keep 2 highest, discard 3 lowest (Ace high) */
		int order[5] = { 0, 1, 2, 3, 4 };
		for (int i = 0; i < 4; i++) {
			for (int j = 0; j < 4 - i; j++) {
				int v1 = hand->cards[order[j]].face_index;
				int v2 = hand->cards[order[j + 1]].face_index;
				if (v1 == 0) v1 = 13;
				if (v2 == 0) v2 = 13;
				if (v1 > v2) {
					int temp = order[j];
					order[j] = order[j + 1];
					order[j + 1] = temp;
				}
			}
		}
		discard[0] = order[0];
		discard[1] = order[1];
		discard[2] = order[2];
		num_discard = 3;
	}

	draw_cards(wDeck, hand, card_count, discard, num_discard);
	printf("\nDealer draws %d card(s).\n", num_discard);
}

int compare_hands(Hand* player, Hand* dealer) {
	int player_rank = get_hand_rank(player);
	int dealer_rank = get_hand_rank(dealer);

	if (player_rank > dealer_rank) {
		return 1;
	}
	if (player_rank < dealer_rank) {
		return -1;
	}
	return 0;
}
