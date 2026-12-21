#include "person.h"

static const char *const TYPE_NAMES[TYPE_COUNT] =
{
    "CALISTHENICS",
    "POWERLIFTER",
    "BODYBUILDER",
    "CROSSFITTER",
    "OLYMPIC",
    "CARDIO",
    "FUNCTIONAL",
    "REHABBER",
    "SOCIALITE"
};

int init_people(People *people)
{
    if (NULL == people)
    {
        fprintf(stderr, "Invalid people pointer\n");
        return EXIT_FAILURE;
    }

    people->people = malloc(COUNT * sizeof(Person));
    if (NULL == people->people)
    {
        fprintf(stderr, "No memory\n");
        people->capacity = 0;
        people->usage = 0;
        return EXIT_FAILURE;
    }

    people->capacity = COUNT;
    people->usage = 0;

    return 0;
}

int grow_people(People *people)
{
    if (NULL == people || NULL == people->people || people->capacity <= 0)
    {
        fprintf(stderr, "Invalid people pointer\n");
        return EXIT_FAILURE;
    }

    int new_capacity = people->capacity * 2;

    Person *tmp = realloc(people->people, new_capacity * sizeof(Person));
    if (NULL == tmp)
    {
        fprintf(stderr, "No memory\n");
        return EXIT_FAILURE;
    }

    people->people = tmp;
    people->capacity = new_capacity;

    return 0;
}

int add_person(People *people, const char *name, Type type)
{
    if (NULL == people || NULL == people->people || NULL == name)
    {
        fprintf(stderr, "Invalid parameter\n");
        return EXIT_FAILURE;
    }

    if (people->usage == people->capacity && 0 != grow_people(people))
    {
        return EXIT_FAILURE;
    }

    char *name_copy = malloc(strlen(name) + 1);
    if (NULL == name_copy)
    {
        fprintf(stderr, "No memory\n");
        return EXIT_FAILURE;
    }
    strcpy(name_copy, name);

    people->people[people->usage].name = name_copy;
    people->people[people->usage].type = type;
    people->usage++;

    return 0;
}

int free_people(People *people)
{
    if (NULL == people)
    {
        return EXIT_FAILURE;
    }

    for (int i = 0; i < people->usage; i++)
    {
        free(people->people[i].name);
    }

    free(people->people);
    people->people = NULL;
    people->capacity = 0;
    people->usage = 0;

    return 0;
}

int type_from_string(const char *str, Type *type)
{
    if (NULL == str || NULL == type)
    {
        return EXIT_FAILURE;
    }

    for (int i = 0; i < TYPE_COUNT; i++)
    {
        if (0 == strcmp(str, TYPE_NAMES[i]))
        {
            *type = (Type)i;
            return 0;
        }
    }

    return EXIT_FAILURE;
}

const char *type_to_string(Type type)
{
    if (type < 0 || type >= TYPE_COUNT)
    {
        return "UNKNOWN";
    }

    return TYPE_NAMES[type];
}
