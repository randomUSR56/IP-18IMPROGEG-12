#include <stdio.h>
#include <stdlib.h>

#include "person.h"
#include "fileio.h"

#define DATABASE_PATH "people.txt"

int main(void)
{
    FILE *data = fopen(DATABASE_PATH, "r");
    if (NULL == data)
    {
        fprintf(stderr, "Cannot open %s\n", DATABASE_PATH);
        return EXIT_FAILURE;
    }

    People people;
    int result = read_database(data, &people);
    fclose(data);

    if (0 != result)
    {
        fprintf(stderr, "Failed to read the database\n");
        return EXIT_FAILURE;
    }

    printf("Database loaded: %d people.\n", people.usage);

    free_people(&people);

    return 0;
}