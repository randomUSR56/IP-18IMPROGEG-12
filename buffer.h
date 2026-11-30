#ifndef BUFFER_H
#define BUFFER_H

#include <stddef.h>

#define BUF_INIT_SIZE 16

typedef struct
{
    unsigned char *data;
    size_t size;
    size_t capacity;
} Buffer;

int buffer_init(Buffer *b, size_t capacity);
int buffer_push(Buffer *b, unsigned char byte);
void buffer_shrink(Buffer *b);
void buffer_free(Buffer *b);

#endif
