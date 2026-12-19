#ifndef ASTEROID_H
#define ASTEROID_H

#define START_CAPACITY 20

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

void init_asteroids(Asteroids *asteroids);
void destroy_asteroids(Asteroids *asteroids);

#endif // ASTEROID_H