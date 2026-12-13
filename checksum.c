#include "checksum.h"

unsigned long long checksum_szamol(const TomoritettAdat *adat)
{
    unsigned long long cs = 0;
    const RleBlokk *p = adat->blokkok;
    const RleBlokk *vege = adat->blokkok + adat->blokk_szam;

    while (p < vege)
    {
        cs = cs * CHECKSUM_SZORZO;
        // unsigned char: a negativ char ne adjon hatalmas szamot
        cs = cs + (unsigned int)(unsigned char)p->karakter + p->darabszam;
        cs = cs % CHECKSUM_MODULUS;
        p++;
    }

    return cs;
}
