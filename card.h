#pragma once

typedef enum
{
    ACE,
    RANK2,
    RANK3,
    RANK4,
    RANK5,
    RANK6,
    RANK7,
    RANK8,
    RANK9,
    RANK10,
    JACK,
    QUEEN,
    KING
} Rank;

typedef enum
{
    HEART,
    DIAMOND,
    CLUB,
    SPADE
} Suit;

typedef enum
{
    WIN,
    LOSE,
    TIE,
    NONE
} Outcome;

typedef struct
{
    Rank rank;
    Suit suit;
    int value;
} Card;

