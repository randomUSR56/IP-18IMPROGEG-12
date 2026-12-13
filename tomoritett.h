#ifndef TOMORITETT_H
#define TOMORITETT_H

#include <stddef.h>

#define BLOKK_KEZDETI_KAPACITAS 8

// egy blokk: ugyanabbol a karakterbol darabszam db egymas utan
typedef struct
{
    char karakter;
    unsigned int darabszam;
} RleBlokk;

typedef struct
{
    RleBlokk *blokkok;
    size_t blokk_szam;
    size_t kapacitas;
} TomoritettAdat;

TomoritettAdat *tomoritett_letrehoz(void);
int blokk_hozzaad(TomoritettAdat *adat, char karakter, unsigned int darabszam);
void tomoritett_zsugorit(TomoritettAdat *adat);
void tomoritett_felszabadit(TomoritettAdat *adat);

#endif
