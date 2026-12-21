#ifndef PERSON_H
#define PERSON_H

#define COUNT 10

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define TYPE_COUNT 9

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
int add_person(People *people, const char *name, Type type);
int free_people(People *people);

int type_from_string(const char *str, Type *type);
const char *type_to_string(Type type);

#endif