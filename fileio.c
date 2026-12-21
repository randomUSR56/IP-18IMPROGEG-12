#include "fileio.h"

/* Reads one line (without the line ending) into line. Returns 0 on success. */
static int read_line(FILE *data, char *line, int size)
{
    if (NULL == fgets(line, size, data))
    {
        return EXIT_FAILURE;
    }

    line[strcspn(line, "\r\n")] = '\0';

    return 0;
}

int read_database(FILE *data, People *people)
{
    if (NULL == data || NULL == people)
    {
        fprintf(stderr, "Invalid parameter\n");
        return EXIT_FAILURE;
    }

    if (0 != init_people(people))
    {
        return EXIT_FAILURE;
    }

    char name[CHAR_COUNT + 2];
    char type_str[CHAR_COUNT + 2];

    while (0 == read_line(data, name, sizeof(name)))
    {
        Type type;

        if (0 != read_line(data, type_str, sizeof(type_str)))
        {
            fprintf(stderr, "Missing type for \"%s\", entry skipped\n", name);
            break;
        }

        if (0 != type_from_string(type_str, &type))
        {
            fprintf(stderr, "Unknown type \"%s\" for \"%s\", entry skipped\n", type_str, name);
            continue;
        }

        if (0 != add_person(people, name, type))
        {
            free_people(people);
            return EXIT_FAILURE;
        }
    }

    return 0;
}
