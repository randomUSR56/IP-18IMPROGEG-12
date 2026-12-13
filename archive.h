#ifndef ARCHIVE_H
#define ARCHIVE_H

#include "tomoritett.h"

#define ARCHIVE_KITERJESZTES ".archive"
#define ARCHIVE_SOR_MAX 64

char *archive_nev(const char *eredeti_nev);
int archive_ment(const char *path, const TomoritettAdat *adat);
TomoritettAdat *archive_betolt(const char *path);

#endif
