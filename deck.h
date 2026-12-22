#pragma once

#include <stdlib.h>
#include "card.h"

typedef struct
{
    Card *cards;
    int size; // Number of cards in the cards array.
    int capacity; // Number of cards the cards array can hold at most
} Deck;

int free_deck(Deck *deck);
int set_deck_to_null(Deck *deck);
