#ifndef FILEIO_H
#define FILEIO_H

#include "buffer.h"

int read_file(const char *path, Buffer *out);
long file_size(const char *path);

#endif
