#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "archive.h"
#include "checksum.h"

char *archive_nev(const char *eredeti_nev)
{
    size_t hossz = strlen(eredeti_nev) + strlen(ARCHIVE_KITERJESZTES) + 1;
    char *nev = malloc(hossz * sizeof *nev);
    if (NULL == nev)
    {
        perror("malloc");
        return NULL;
    }

    strcpy(nev, eredeti_nev);
    strcat(nev, ARCHIVE_KITERJESZTES);
    return nev;
}

int archive_ment(const char *path, const TomoritettAdat *adat)
{
    FILE *file = fopen(path, "w");
    if (NULL == file)
    {
        perror(path);
        return -1;
    }

    fprintf(file, "HEADER: %zu;CS:%llu\n", adat->blokk_szam, checksum_szamol(adat));

    // karakter ASCII kodkent, igy a szokoz es a sortores sem zavar
    const RleBlokk *p = adat->blokkok;
    const RleBlokk *vege = adat->blokkok + adat->blokk_szam;
    while (p < vege)
    {
        fprintf(file, "%u;%u\n", (unsigned int)(unsigned char)p->karakter, p->darabszam);
        p++;
    }

    if (ferror(file))
    {
        fprintf(stderr, "%s: iras hiba\n", path);
        fclose(file);
        return -1;
    }

    if (fclose(file) != 0)
    {
        perror(path);
        return -1;
    }

    return 0;
}

// fejlec beolvasasa, sikeres ha pontosan a sor vegeig egyezik a formatum
static int fejlec_olvas(const char *sor, size_t *blokk_szam, unsigned long long *cs)
{
    int hossz = 0;
    if (sscanf(sor, "HEADER: %zu;CS:%llu%n", blokk_szam, cs, &hossz) != 2)
    {
        return -1;
    }

    if (sor[hossz] != '\n' && sor[hossz] != '\0')
    {
        return -1;
    }

    return 0;
}

// egy blokk sor beolvasasa: "<ascii>;<darabszam>"
static int blokk_olvas(const char *sor, char *karakter, unsigned int *darabszam)
{
    unsigned int kod = 0;
    int hossz = 0;
    if (sscanf(sor, "%u;%u%n", &kod, darabszam, &hossz) != 2)
    {
        return -1;
    }

    if (sor[hossz] != '\n' && sor[hossz] != '\0')
    {
        return -1;
    }

    if (kod > 255 || 0 == *darabszam)
    {
        return -1;
    }

    *karakter = (char)(unsigned char)kod;
    return 0;
}

TomoritettAdat *archive_betolt(const char *path)
{
    FILE *file = fopen(path, "r");
    if (NULL == file)
    {
        perror(path);
        return NULL;
    }

    char sor[ARCHIVE_SOR_MAX];
    size_t elvart_db = 0;
    unsigned long long elvart_cs = 0;

    if (NULL == fgets(sor, sizeof sor, file) || fejlec_olvas(sor, &elvart_db, &elvart_cs) != 0)
    {
        fprintf(stderr, "%s: hibas fejlec\n", path);
        fclose(file);
        return NULL;
    }

    TomoritettAdat *adat = tomoritett_letrehoz();
    if (NULL == adat)
    {
        fclose(file);
        return NULL;
    }

    while (fgets(sor, sizeof sor, file) != NULL)
    {
        char karakter = '\0';
        unsigned int darabszam = 0;

        if (blokk_olvas(sor, &karakter, &darabszam) != 0 || blokk_hozzaad(adat, karakter, darabszam) != 0)
        {
            fprintf(stderr, "%s: hibas blokk sor\n", path);
            tomoritett_felszabadit(adat);
            fclose(file);
            return NULL;
        }
    }

    fclose(file);

    // integritas ellenorzes: blokkszam es checksum is egyezzen a fejleccel
    if (adat->blokk_szam != elvart_db || checksum_szamol(adat) != elvart_cs)
    {
        fprintf(stderr, "KRITIKUS HIBA: %s modositva lett (checksum nem egyezik), kitomorites megtagadva\n", path);
        tomoritett_felszabadit(adat);
        return NULL;
    }

    return adat;
}
