#include "asteroid.h"
#include <stdlib.h>

void init_asteroids(Asteroids *asteroids)
{
    asteroids->usage = 0;
    asteroids->capacity = START_CAPACITY;
    asteroids->asteroids = malloc(asteroids->capacity * sizeof(Asteroid));
    if (asteroids->asteroids == NULL)
        asteroids->capacity = 0;
}

void destroy_asteroids(Asteroids *asteroids)
{
    free(asteroids->asteroids);
    asteroids->asteroids = NULL;
    asteroids->usage = 0;
    asteroids->capacity = 0;
}