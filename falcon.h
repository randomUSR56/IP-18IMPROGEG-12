#ifndef MILLENIUM_FALCON_H
#define MILLENIUM_FALCON_H

typedef struct
{
    struct
    {
        int x;
        const int y;
    } position;
} Ship;

void draw_mfalcon(Ship * falcon);

#endif // MILLENIUM_FALCON_H
