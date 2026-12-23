#include "deck.h"

int free_deck(Deck *deck)
{
    free(deck->cards);

    return EXIT_SUCCESS;
}

int set_deck_to_null(Deck *deck)
{
    deck->cards = NULL;
    deck->capacity = 0;
    deck->size = 0;

    return EXIT_SUCCESS;
}

int init_deck(Deck *deck)
{
    deck->cards = malloc(START_CAPACITY * sizeof(Card));
    if (deck->cards == NULL)
    {
        return EXIT_FAILURE;
    }
    
    deck->capacity = START_CAPACITY;
    deck->size = 0;

    return EXIT_SUCCESS;
}

int grow_deck(Deck *deck)
{
    int new_capacity = deck->capacity * 2;
    Card *tmp = realloc(deck->cards, new_capacity * sizeof(Card));
    if (tmp == NULL)
    {
        return EXIT_FAILURE;   // old deck->cards is still valid
    }

    deck->cards = tmp;
    deck->capacity = new_capacity;
    return EXIT_SUCCESS;
}

int shrink_deck(Deck *deck)
{
    if (deck->size == deck->capacity)
    {
        return EXIT_SUCCESS;
    }

    // realloc with size 0 is implementation-defined, so release the memory explicitly
    if (deck->size == 0)
    {
        free(deck->cards);
        deck->cards = NULL;
        deck->capacity = 0;
        return EXIT_SUCCESS;
    }

    Card *tmp = realloc(deck->cards, deck->size * sizeof(Card));
    if (tmp == NULL)
    {
        return EXIT_FAILURE;   // old deck->cards is still valid
    }

    deck->cards = tmp;
    deck->capacity = deck->size;
    return EXIT_SUCCESS;
}

int add_card(Deck *deck, Card card)
{
    if (deck->size == deck->capacity)
    {
        if (grow_deck(deck) != EXIT_SUCCESS)
        {
            return EXIT_FAILURE;
        }
    }

    deck->cards[deck->size] = card;
    deck->size++;
    return EXIT_SUCCESS;
}