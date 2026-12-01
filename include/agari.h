#include "game.h"
#include <stdbool.h>

bool IsAgari(int* handTiles, int* melds);

void To34Tiles(int* handTiles, int* hand34);

void To34TilesNoMelds(int* handTiles, int* hand34, int* melds);

void RemoveMeldsFrom34(int* hand34, int* melds);