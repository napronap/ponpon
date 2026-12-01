#include <stdbool.h>
#include <string.h>
#include <stdio.h>

#include "../include/agari.h"
#include "../include/game.h"
#include "../include/globals.h"
#include "../include/tileutils.h"

bool IsAgari(int* handTiles, int* melds) {
	int tiles[34];

	To34Tiles(handTiles, tiles);

	if (sizeof(&melds) / sizeof(melds[0]) > 0) {
		RemoveMeldsFrom34(tiles, melds);
	}

	return true;
}

void To34Tiles(int* handTiles, int* hand34) {
	int copy[TILES_IN_HAND];

	memcpy(copy, handTiles, sizeof(copy));

	ReplaceRed5(copy, TILES_IN_HAND);

	for (int i = 0; i < TILES_IN_HAND; ++i) {
		int tile = copy[i];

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