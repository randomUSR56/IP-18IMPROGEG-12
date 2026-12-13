#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

#include "rle.h"

TomoritettAdat *tomorit(const char *nyers_szoveg)
{
    TomoritettAdat *adat = tomoritett_letrehoz();
    if (NULL == adat)
    {
        return NULL;
    }

    const char *p = nyers_szoveg;
    while (*p != '\0')
    {
        RleBlokk *utolso = NULL;
        if (adat->blokk_szam > 0)
        {
            utolso = adat->blokkok + (adat->blokk_szam - 1);
        }

        // folytatjuk az utolso blokkot, ha ugyanaz a karakter (es belefer)
        if (utolso != NULL && utolso->karakter == *p && utolso->darabszam < UINT_MAX)
        {
            utolso->darabszam = utolso->darabszam + 1;
        }
        else if (blokk_hozzaad(adat, *p, 1) != 0)
        {
            tomoritett_felszabadit(adat);
            return NULL;
        }

        p++;
    }

    tomoritett_zsugorit(adat);
    return adat;
}

char *kitomorit(const TomoritettAdat *adat)
{
    const RleBlokk *p = adat->blokkok;
    const RleBlokk *vege = adat->blokkok + adat->blokk_szam;

    // vegleges hossz: minden darabszam osszege + lezaro \0
    size_t hossz = 1;
    while (p < vege)
    {
        hossz = hossz + p->darabszam;
        p++;
    }

    char *szoveg = malloc(hossz * sizeof *szoveg);
    if (NULL == szoveg)
    {
        perror("malloc");
        return NULL;
    }

    char *cel = szoveg;
    p = adat->blokkok;
    while (p < vege)
    {
        unsigned int i;
        for (i = 0; i < p->darabszam; i++)
        {
            *cel++ = p->karakter;
        }
        p++;
    }

    *cel = '\0';
    return szoveg;
}
