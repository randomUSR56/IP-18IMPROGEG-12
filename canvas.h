#ifndef CANVAS_H
#define CANVAS_H

#include <stdio.h>
#include "colors.h"

typedef struct Canvas
{
    int width;
    int height;
    color_e **pixels;
} Canvas;

#endif