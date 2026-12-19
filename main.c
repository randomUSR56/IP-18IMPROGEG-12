#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "falcon.h"
#include "keyboard_listener.h"
#include "terminal_draw.h"
#include "asteroid.h"

int main(void)
{
    // start listening on input
    Action *action = malloc(sizeof (Action));
    *action = None;
    start_keyboard_listener_async(action);

    // get screen dimensions
    int terminal_height;
    int terminal_width;

    int *terminal_width_p = &terminal_width;
    int *terminal_height_p = &terminal_height;

    get_screen_size(terminal_width_p, terminal_height_p);

    // set mfalcon
    int start_x = (terminal_width/2);
    const int start_y = (terminal_height);

    Ship mfalcon = { .position.x = start_x, .position.y =  start_y };
    Ship *mfalcon_p = &mfalcon;

    Asteroids asteroids;
    Asteroids *asteroids_p = &asteroids;
    if (init_asteroids(asteroids_p) != 0)
    {
        fprintf(stderr, "Failed to allocate asteroids\n");
        return EXIT_FAILURE;
    }

    srand(time(NULL));

    do
    {
        clear_screen();
        move_ship(mfalcon_p, action);
        *action = None; // consume the key so the ship moves once per press
        draw_mfalcon(mfalcon_p);
        if (update_asteroids(asteroids_p) != 0)
            break;
        move_draw_asteroids(asteroids_p);
        sleep_ms(90);
    }
    while(!check_collision(mfalcon_p, asteroids_p));

    clear_screen();
    print_at((terminal_width/2), (terminal_height/2), "Game over, man!");
    sleep_ms(300);

    destroy_asteroids(asteroids_p);
    free(action);
    return 0;
}