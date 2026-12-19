#ifndef MILLENIUM_FALCON_H
#define MILLENIUM_FALCON_H

#include "keyboard_listener.h"

typedef struct
{
    struct
    {
        int x;
        const int y;
    } position;
} Ship;

void draw_mfalcon(Ship * falcon);
void move_ship(Ship *falcon, const Action *action);

#endif // MILLENIUM_FALCON_H
