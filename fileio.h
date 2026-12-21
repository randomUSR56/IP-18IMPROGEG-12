#ifndef FILEIO_H
#define FILEIO_H

#define CHAR_COUNT 150

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "person.h"

/* Reads name/type line pairs from data into people. Returns 0 on success. */
int read_database(FILE *data, People *people);

#endif
