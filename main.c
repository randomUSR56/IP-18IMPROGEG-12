#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "colors.h"
#include "canvas.h"

int main(int argc, char *argv[])
{
    if (argc == 4)
    {
        // Canvas canvas;
        // canvas.szelesseg = atoi(argv[1]);
        // canvas.magassag = atoi(argv[2]);
        // canvas.hatterszin = atoi(argv[3]);
        // Canvas *canvasp = &canvas;

        // canvas_print(canvas);
    }
    else if (argc == 2)
    {
        FILE *filep = fopen(argv[1], "r");
        if (NULL == filep)
        {
            fprintf(stderr, "A(z) <%s> fajlt nem sikerult megnyitni.\nLeallas..\n", argv[1]);
            return 1;
        }
        //canvas_load_from_file(filep);
        fclose(filep);
    }
    else
    {
        fprintf(stderr, "Nem megfelelo az argumentumok szama!\nHasznalat: <%s> <szelesseg> <magassag> <hatterszin>\nVAGY\n<%s> <canvas_file>\nLeallas..\n", argv[0], argv[0]);
        return 1;
    }
    
    
    return 0;
}