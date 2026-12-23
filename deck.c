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

// Parses text like "HA", "D10" or "SK" (suit letter followed by rank) into a card.
static int parse_card(const char *text, Card *card)
{
    static const char SUIT_CHARS[] = "HDCS";
    static const Suit SUITS[] = {HEART, DIAMOND, CLUB, SPADE};
    static const char *RANK_NAMES[] = {"A", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K"};

    const char *suit_pos = NULL;
    if (text[0] != '\0')
    {
        suit_pos = strchr(SUIT_CHARS, text[0]);
    }

    if (suit_pos == NULL)
    {
        return EXIT_FAILURE;
    }

    for (int rank = ACE; rank <= KING; rank++)
    {
        if (strcmp(text + 1, RANK_NAMES[rank]) == 0)
        {
            card->suit = SUITS[suit_pos - SUIT_CHARS];
            card->rank = (Rank)rank;
            card->value = rank == ACE ? 11 : (rank >= JACK ? 10 : rank + 1);
            return EXIT_SUCCESS;
        }
    }
    return EXIT_FAILURE;
}

int load_deck(Deck *deck)
{
    char filename[256];

    printf("Name of deck file: ");
    if (fgets(filename, sizeof filename, stdin) == NULL)
    {
        return EXIT_FAILURE;
    }

    size_t name_len = strcspn(filename, "\n");
    if (filename[name_len] == '\0') // no newline stored: discard the rest of the line
    {
        int c;
        while ((c = getchar()) != '\n' && c != EOF)
        {
        }
    }
    filename[name_len] = '\0';

    FILE *file = fopen(filename, "r");
    if (file == NULL)
    {
        printf("Could not open \"%s\"\n", filename);
        return EXIT_FAILURE;
    }

    // Build into a separate deck so a failed load leaves the current deck untouched.
    Deck loaded;
    if (init_deck(&loaded) != EXIT_SUCCESS)
    {
        fclose(file);
        return EXIT_FAILURE;
    }

    char line[16];
    int line_number = 0;
    while (fgets(line, sizeof line, file) != NULL)
    {
        line_number++;
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0') // tolerate blank lines
        {
            continue;
        }

        Card card;
        if (parse_card(line, &card) != EXIT_SUCCESS || add_card(&loaded, card) != EXIT_SUCCESS)
        {
            printf("Invalid card on line %d of \"%s\"\n", line_number, filename);
            free_deck(&loaded);
            fclose(file);
            return EXIT_FAILURE;
        }
    }
    fclose(file);

    if (loaded.size == 0)
    {
        printf("\"%s\" contains no cards\n", filename);
        free_deck(&loaded);
        return EXIT_FAILURE;
    }

    shrink_deck(&loaded);
    free_deck(deck);
    *deck = loaded;

    printf("Loaded %d cards\n", deck->size);
    return EXIT_SUCCESS;
}