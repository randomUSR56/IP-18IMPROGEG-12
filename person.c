#include "person.h"

int init_people(People *people)
{
    people->people = malloc(COUNT*sizeof(Person));
    if (NULL == people)
    {
        fprintf(stderr, "No memory\n");
        return EXIT_FAILURE;
    }
    
    people->capacity = COUNT;
    people->usage = 0;

    return 0;
}

int grow_people(People *people)
{
    int current_size = sizeof(*(people->people))/(sizeof(Person));

    Person *tmp = realloc(people->people, current_size*2);
    if (NULL == tmp)
    {
        fprintf(stderr, "No memory\n");
        return EXIT_FAILURE;
    }
    
    people->people = tmp;

    int new_capacity = people->capacity*2;
    people->capacity = new_capacity;

    return 0;
}

int free_people(People *people)
{
    free(people->people);
    people->people = NULL;
    people->capacity = 0;
    people->usage = 0;

    return 0;
}