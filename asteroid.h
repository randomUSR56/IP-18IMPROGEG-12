#ifndef ASTEROID_H
#define ASTEROID_H

#define START_CAPACITY 20
#define GROW_STEP 10
#define SPAWN_PERCENT 40

#include "falcon.h"

typedef struct
{
    struct
    {
        int x;
        int y;
    } position;

    int v_velocity;
    char fill_char;
} Asteroid;

typedef struct
{
    Asteroid *asteroids;
    int usage;
    int capacity;
} Asteroids;

// returns 0 on success, -1 if the allocation failed
int init_asteroids(Asteroids *asteroids);
void destroy_asteroids(Asteroids *asteroids);

// moves every asteroid down and draws those still on the terminal
void move_draw_asteroids(Asteroids *asteroids);

// randomly spawns a new asteroid; returns 0 on success, -1 if memory ran out
int update_asteroids(Asteroids *asteroids);

// returns 1 if any asteroid overlaps the 5x5 area of the ship, otherwise 0
int check_collision(const Ship *ship, const Asteroids *asteroids);

#endif // ASTEROID_H