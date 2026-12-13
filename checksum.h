#ifndef CHECKSUM_H
#define CHECKSUM_H

#include "tomoritett.h"

#define CHECKSUM_SZORZO 31ULL
#define CHECKSUM_MODULUS 1000000007ULL

unsigned long long checksum_szamol(const TomoritettAdat *adat);

#endif
