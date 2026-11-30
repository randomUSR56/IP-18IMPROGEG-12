#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUF_INIT_SIZE 16

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        fprintf(stderr, "hasznalat: <%s> <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (NULL == file)
    {
        perror(argv[1]);
        return 1;
    }
    
    char *buffer = malloc(BUF_INIT_SIZE * sizeof(*buffer));
    int c;
    while ((c = fgetc(file)) != EOF)
    {
        unsigned char byte = (unsigned char)c;
    }
    
    
    

    return 0;
}