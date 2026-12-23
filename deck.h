#pragma once

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "card.h"

#define START_CAPACITY 52

typedef struct
{
    Card *cards;
    int size; // Number of cards in the cards array.
    int capacity; // Number of cards the cards array can hold at most
} Deck;

int init_deck(Deck *deck);
int free_deck(Deck *deck);
int set_deck_to_null(Deck *deck);
int load_deck(Deck *deck);
int grow_deck(Deck *deck);
int shrink_deck(Deck *deck);
int add_card(Deck *deck, Card card);
