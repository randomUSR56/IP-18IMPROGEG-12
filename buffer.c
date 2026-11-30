#include <stdio.h>
#include <stdlib.h>

#include "buffer.h"

int buffer_init(Buffer *b, size_t capacity)
{
    b->data = malloc(capacity * sizeof *b->data);
    if (NULL == b->data)
    {
        perror("malloc");
        b->size = 0;
        b->capacity = 0;
        return -1;
    }

    b->size = 0;
    b->capacity = capacity;
    return 0;
}

int buffer_push(Buffer *b, unsigned char byte)
{
    if (b->size == b->capacity)
    {
        size_t new_capacity = b->capacity * 2;
        unsigned char *tmp = realloc(b->data, new_capacity * sizeof *tmp);
        if (NULL == tmp)
        {
            perror("realloc");
            return -1;
        }

        b->data = tmp;
        b->capacity = new_capacity;
    }

    b->data[b->size] = byte;
    b->size = b->size + 1;
    return 0;
}

void buffer_shrink(Buffer *b)
{
    unsigned char *tmp = realloc(b->data, b->size * sizeof *tmp);
    if (NULL == tmp)
    {
        return; // old block is still valid, keep it
    }

    b->data = tmp;
    b->capacity = b->size;
}

void buffer_free(Buffer *b)
{
    free(b->data);
    b->data = NULL;
    b->size = 0;
    b->capacity = 0;
}
