#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "canvas.h"

Canvas *canvas_create(int width, int height, color_e background)
{
    Canvas *c = malloc(sizeof(Canvas));
    if (c == NULL) return NULL;

    c->width = width;
    c->height = height;
    c->pixels = malloc(height * sizeof(color_e *));
    if (c->pixels == NULL) { free(c); return NULL; }

    for (int y = 0; y < height; y++)
    {
        c->pixels[y] = malloc(width * sizeof(color_e));
        if (c->pixels[y] == NULL)
        {
            for (int i = 0; i < y; i++) free(c->pixels[i]);
            free(c->pixels);
            free(c);
            return NULL;
        }
        for (int x = 0; x < width; x++)
            c->pixels[y][x] = background;
    }
    return c;
}

void canvas_free(Canvas *c)
{
    if (c == NULL) return;
    for (int y = 0; y < c->height; y++)
        free(c->pixels[y]);   // rows first
    free(c->pixels);          // then the row array
    free(c);                  // then the struct
}