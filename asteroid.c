#include "asteroid.h"
#include "terminal_draw.h"
#include <stdlib.h>

// an asteroid that left the terminal is marked with a negative y
#define GONE_Y (-1)
#define SHIP_SIZE 5

static int is_gone(const Asteroid *asteroid)
{
    return asteroid->position.y < 0;
}

int init_asteroids(Asteroids *asteroids)
{
    asteroids->usage = 0;
    asteroids->capacity = START_CAPACITY;
    asteroids->asteroids = malloc(asteroids->capacity * sizeof(Asteroid));
    if (asteroids->asteroids == NULL)
    {
        asteroids->capacity = 0;
        return -1;
    }
    return 0;
}

void destroy_asteroids(Asteroids *asteroids)
{
    free(asteroids->asteroids);
    asteroids->asteroids = NULL;
    asteroids->usage = 0;
    asteroids->capacity = 0;
}

void move_draw_asteroids(Asteroids *asteroids)
{
    int width, height;
    get_screen_size(&width, &height);

    for (int i = 0; i < asteroids->usage; i++)
    {
        Asteroid *asteroid = &asteroids->asteroids[i];
        if (is_gone(asteroid))
            continue;

        asteroid->position.y += asteroid->v_velocity;
        if (asteroid->position.y >= height)
            asteroid->position.y = GONE_Y;
        else
            draw_char(asteroid->position.x, asteroid->position.y, asteroid->fill_char, WHITE);
    }
}

int update_asteroids(Asteroids *asteroids)
{
    if (rand() % 100 >= SPAWN_PERCENT)
        return 0;

    int width, height;
    get_screen_size(&width, &height);

    Asteroid fresh = {
        .position.x = rand() % width,
        .position.y = 0,
        .v_velocity = 1, //+ rand() % 2,
        .fill_char = 'o'
    };

    // reuse the slot of an asteroid that left the terminal
    for (int i = 0; i < asteroids->usage; i++)
    {
        if (is_gone(&asteroids->asteroids[i]))
        {
            asteroids->asteroids[i] = fresh;
            return 0;
        }
    }

    if (asteroids->usage == asteroids->capacity)
    {
        int new_capacity = asteroids->capacity + GROW_STEP;
        Asteroid *grown = realloc(asteroids->asteroids, new_capacity * sizeof(Asteroid));
        if (grown == NULL)
            return -1;
        asteroids->asteroids = grown;
        asteroids->capacity = new_capacity;
    }

    asteroids->asteroids[asteroids->usage++] = fresh;
    return 0;
}

int check_collision(const Ship *ship, const Asteroids *asteroids)
{
    // the ship's position is its bottom-left corner
    int left = ship->position.x;
    int bottom = ship->position.y;

    for (int i = 0; i < asteroids->usage; i++)
    {
        const Asteroid *asteroid = &asteroids->asteroids[i];
        if (is_gone(asteroid))
            continue;

        if (asteroid->position.x >= left && asteroid->position.x < left + SHIP_SIZE &&
            asteroid->position.y > bottom - SHIP_SIZE && asteroid->position.y <= bottom)
            return 1;
    }
    return 0;
}