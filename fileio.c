#include "fileio.h"

int read_database(FILE *data)
{
    Buffer *buffer_p = malloc(CHAR_COUNT);
    if (NULL == buffer_p)
    {
        fprintf(stderr, "No memory\n");
        return EXIT_FAILURE;
    }

    Buffer buffer = 
    {
        .buf = buffer_p,
        .capacity = CHAR_COUNT,
        .usage = 0
    };

    
}

int grow_buffer(Buffer *buffer)
{
    int current_size = length(buffer->buf);

    Buffer *tmp = realloc(buffer->buf, current_size*2);
    if (NULL == tmp)
    {
        fprintf(stderr, "No memory\n");
        return EXIT_FAILURE;
    }
    
    buffer->buf = tmp;

    int new_capacity = buffer->capacity*2;
    buffer->capacity = new_capacity;

    return 0;
}

int free_buffer(Buffer *buffer)
{
    free(buffer->buf);
    buffer->buf = NULL;
    buffer->capacity = 0;
    buffer->usage = 0;
}