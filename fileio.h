#ifndef FILEIO_H
#define FILEIO_H

#define CHAR_COUNT 150

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

typedef struct
{
    char *buf;
    int capacity;
    int usage;
} Buffer;

int read_database(FILE *data);
int grow_buffer(Buffer *buffer);
int free_buffer(Buffer *buffer);

#endif