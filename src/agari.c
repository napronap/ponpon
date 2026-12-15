#include <stdbool.h>
#include <string.h>
#include <stdio.h>

#include "../include/agari.h"
#include "../include/game.h"
#include "../include/globals.h"
#include "../include/tileutils.h"

int YAOCHUU[13] = {0, 8, 9, 17, 18, 26, 27, 28, 29, 30, 31, 32, 33};

// only checks if possible groups (3+3+3+3+2)
static bool only_groups(int tiles[34]) {
	for (int i = 0; i < 34; ++i) {
		if (tiles[i] >= 3) {
			// if trio remove
			tiles[i] -= 3;
		}

		int remainder = tiles[i];

		// no more than 3 of that copy
		if (remainder == 0) continue;

		// either honor or 8 and 9 of any type
		// can't start a sequence
		if (i >= 27 || i % 9 >= 7) {
			return false;
		}

		// no follow up for potential sequence
		if (tiles[i+1] < remainder || tiles[i+2] < remainder) {
			return false;
		}

		tiles[i] -= remainder;
		tiles[i+1] -= remainder;
		tiles[i+2] -= remainder;

	}

	return true;
}

bool IsAgari(int* handTiles, int* melds) {
	int tiles[34] = {0};

	To34Tiles(handTiles, tiles);

	bool is_kokushi = true;
	int sum = 0;

	// kokushi musou
	for (int i = 0; i < 13; ++i) {
		int target = tiles[YAOCHUU[i]];

		if (target < 1) {
			is_kokushi = false;
			break;
		}

		sum += target;
	}

	if (is_kokushi && sum == 14) {
		return true;
	}

	// chiitoitsu
	int pairs = 0;
	for (int i = 0; i < 34; i++) {
		if (tiles[i] == 2) {
			pairs++;
		}
	}

	if (pairs == 7) {
		return true;
	}

	// no special pairings
	for (int i = 0; i < 34; ++i) {
		if (tiles[i] < 2) {
			continue;
		}

		int copy[34];
		memcpy(copy, tiles, sizeof copy);
		copy[i] -= 2;

		if (only_groups(copy)) {
			return true;
		}
	}

	return false;
}

void To34Tiles(int* handTiles, int* hand34) {
	int copy[TILES_IN_HAND];

	memcpy(copy, handTiles, sizeof(copy));

	ReplaceRed5(copy, TILES_IN_HAND);

	for (int i = 0; i < TILES_IN_HAND; ++i) {
		int tile = copy[i];

		if (tile == -1) continue;

		++hand34[tile];
	}
}

void To34TilesNoMelds(int* handTiles, int* hand34, int* melds) {
	To34Tiles(handTiles, hand34);

	RemoveMeldsFrom34(hand34, melds);
}


void RemoveMeldsFrom34(int* hand34, int* melds) {
	for (int i = 0; i < MAX_MELDS; ++i) {
		int* meld = &melds[i];

		--hand34[meld[0]];
		--hand34[meld[1]];
		--hand34[meld[2]];

		if (sizeof(&meld)/sizeof(meld[0]) > 3) {
			--hand34[meld[3]];
		}
	}
}