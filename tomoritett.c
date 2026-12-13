#include <stdio.h>
#include <stdlib.h>

#include "tomoritett.h"

TomoritettAdat *tomoritett_letrehoz(void)
{
    TomoritettAdat *adat = malloc(sizeof *adat);
    if (NULL == adat)
    {
        perror("malloc");
        return NULL;
    }

    adat->blokkok = malloc(BLOKK_KEZDETI_KAPACITAS * sizeof *adat->blokkok);
    if (NULL == adat->blokkok)
    {
        perror("malloc");
        free(adat);
        return NULL;
    }

    adat->blokk_szam = 0;
    adat->kapacitas = BLOKK_KEZDETI_KAPACITAS;
    return adat;
}

int blokk_hozzaad(TomoritettAdat *adat, char karakter, unsigned int darabszam)
{
    if (adat->blokk_szam == adat->kapacitas)
    {
        size_t uj_kapacitas = adat->kapacitas * 2;
        RleBlokk *tmp = realloc(adat->blokkok, uj_kapacitas * sizeof *tmp);
        if (NULL == tmp)
        {
            perror("realloc");
            return -1;
        }

        adat->blokkok = tmp;
        adat->kapacitas = uj_kapacitas;
    }

    adat->blokkok[adat->blokk_szam].karakter = karakter;
    adat->blokkok[adat->blokk_szam].darabszam = darabszam;
    adat->blokk_szam = adat->blokk_szam + 1;
    return 0;
}

void tomoritett_zsugorit(TomoritettAdat *adat)
{
    if (0 == adat->blokk_szam)
    {
        return;
    }

    RleBlokk *tmp = realloc(adat->blokkok, adat->blokk_szam * sizeof *tmp);
    if (NULL == tmp)
    {
        return; // a regi blokk meg ervenyes, marad
    }

    adat->blokkok = tmp;
    adat->kapacitas = adat->blokk_szam;
}

void tomoritett_felszabadit(TomoritettAdat *adat)
{
    if (NULL == adat)
    {
        return;
    }

    free(adat->blokkok);
    free(adat);
}
