#include <stdio.h>

#include "fileio.h"

int read_file(const char *path, Buffer *out)
{
    FILE *file = fopen(path, "rb");
    if (NULL == file)
    {
        perror(path);
        return -1;
    }

    if (buffer_init(out, BUF_INIT_SIZE) != 0)
    {
        fclose(file);
        return -1;
    }

    int c;
    while ((c = fgetc(file)) != EOF)
    {
        if (buffer_push(out, (unsigned char)c) != 0)
        {
            buffer_free(out);
            fclose(file);
            return -1;
        }
    }

    if (ferror(file))
    {
        perror(path);
        buffer_free(out);
        fclose(file);
        return -1;
    }

    fclose(file);

    if (0 == out->size)
    {
        fprintf(stderr, "%s: ures fajl\n", path);
        buffer_free(out);
        return -1;
    }

    if (buffer_push(out, '\0') != 0)
    {
        buffer_free(out);
        return -1;
    }

    buffer_shrink(out);
    return 0;
}

long file_size(const char *path)
{
    FILE *file = fopen(path, "rb");
    if (NULL == file)
    {
        perror(path);
        return -1;
    }

    if (fseek(file, 0, SEEK_END) != 0)
    {
        perror(path);
        fclose(file);
        return -1;
    }

    long size = ftell(file);
    if (size < 0)
    {
        perror(path);
    }

    fclose(file);
    return size;
}
