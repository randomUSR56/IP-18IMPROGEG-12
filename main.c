#include <stdio.h>
#include <string.h>

#include "deck.h"

#define START_BALANCE 1000

// Reads one line; returns its only character, '\n' for an empty line,
// or '\0' if the line has more than one character. EOF is treated as exit.
static char read_choice(void)
{
    char line[16];
    if (fgets(line, sizeof line, stdin) == NULL)
    {
        return '3';
    }

    int len = strcspn(line, "\n");

    if (line[len] == '\0') // no newline stored: the line didn't fit, discard the rest of it
    {
        int c;
        do
        {
            c = getchar();
        } while (c != '\n' && c != '\0');
        
    }

    if (len == 0)
    {
        return '\n';
    }
    if (len == 1)
    {
        return line[0];
    }
    return '\0';
}

int main(void)
{
    int running_balance = START_BALANCE;

    Deck deck;
    Deck *deck_p = &deck;
    set_deck_to_null(deck_p);

    printf("Welcome to BlackJack!\nEnjoy the free money!");
    printf("Choose from the options below:\n1) Load a deck from a file\n2) Start a new round\n3) Exit\n\n");

    int running = 1;
    while (running)
    {
        printf("Type the selected menu option's number here and press enter: ");
        char choice = read_choice();
        printf("\n");
        if (choice == '\n')
        {
            continue;
        }

        switch (choice)
        {
        case '1':
            init_deck(deck_p);
            load_deck(deck_p);
            break;
        case '2':
            /* new_round() */
            break;
        case '3':
            printf("Goodbye\n");
            running = 0;
            break;
        default:
            printf("Invalid choice\n");
            break;
        }
    }

    free_deck();
    set_deck_to_null()
    return 0;
}