#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        fprintf(stderr, "Puzzle data not provided in second argument.\nusage: <%s> <puzzle_data.txt>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (NULL == file)
    {
        fprintf(stderr, "Unable to open file: <%s>\nExiting..\n", argv[1]);
        return 1;
    }
    
    fseek(file, 0, SEEK_END);   /* move to end of file */
    long size = ftell(file);    /* current position = size in bytes */
    rewind(file);               /* go back to the start before reading */

    if (size <= 0)
    {
        fprintf(stderr, "File provided was empty.\nExiting..\n");
        fclose(file);
        return 1;
    }

    
    
    return 0;
}