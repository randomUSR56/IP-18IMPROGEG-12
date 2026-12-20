#ifndef PERSON_H
#define PERSON_H

#define COUNT 10

#include <stdlib.h>
#include <stdio.h>

typedef enum
{
    CALISTHENICS,
    POWERLIFTER,
    BODYBUILDER,
    CROSSFITTER,
    OLYMPIC,
    CARDIO,
    FUNCTIONAL,
    REHABBER,
    SOCIALITE
} Type;

typedef struct
{
    char *name;
    Type type;
} Person;

typedef struct 
{
    Person *people;
    int capacity;
    int usage;
} People;

int init_people(People *people);
int grow_people(People *people);
int free_people(People *people);

#endif