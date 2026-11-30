#include <stdio.h>

#include "buffer.h"
#include "fileio.h"

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        fprintf(stderr, "hasznalat: <%s> <filename>\n", argv[0]);
        return 1;
    }

    Buffer input;
    if (read_file(argv[1], &input) != 0)
    {
        return 1;
    }

    buffer_free(&input);
    return 0;
}
