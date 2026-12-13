#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "archive.h"
#include "buffer.h"
#include "fileio.h"
#include "rle.h"
#include "stats.h"

// teljes folyamat: tomorit, ment, visszaolvas, kitomorit, osszehasonlit
// 0 siker, -1 hiba; minden lefoglalt memoriat itt szabaditunk fel
static int feldolgoz(const char *path, const Buffer *input)
{
    int eredmeny = -1;
    char *archive_path = NULL;
    TomoritettAdat *tomoritett = NULL;
    TomoritettAdat *betoltott = NULL;
    char *kitomoritett = NULL;

    // a lezaro \0 nem resze a fajlnak
    size_t eredeti_meret = input->size - 1;
    const char *nyers_szoveg = (const char *)input->data;

    if (strlen(nyers_szoveg) != eredeti_meret)
    {
        fprintf(stderr, "%s: a fajl \\0 bajtot tartalmaz, nem szoveg\n", path);
        return -1;
    }

    archive_path = archive_nev(path);
    if (archive_path != NULL)
    {
        tomoritett = tomorit(nyers_szoveg);
    }

    if (tomoritett != NULL && archive_ment(archive_path, tomoritett) == 0)
    {
        betoltott = archive_betolt(archive_path);
    }

    if (betoltott != NULL)
    {
        kitomoritett = kitomorit(betoltott);
    }

    if (kitomoritett != NULL)
    {
        long archive_meret = file_size(archive_path);

        if (strcmp(nyers_szoveg, kitomoritett) != 0)
        {
            fprintf(stderr, "HIBA: a kitomoritett tartalom nem egyezik az eredetivel\n");
        }
        else if (archive_meret >= 0)
        {
            printf("Tartalom egyezik az eredetivel.\n");
            printf("Eredeti meret: %zu bajt\n", eredeti_meret);
            printf("Tomoritett meret: %ld bajt\n", archive_meret);
            printf("Tomorites rata: %.2f%%\n", tomorites_rata((size_t)archive_meret, eredeti_meret));
            eredmeny = 0;
        }
    }

    free(kitomoritett);
    tomoritett_felszabadit(betoltott);
    tomoritett_felszabadit(tomoritett);
    free(archive_path);
    return eredmeny;
}

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        fprintf(stderr, "hasznalat: <%s> <filename>\n", argv[0]);
        return 1;
    }

    Buffer input;
    if (read_file(argv[1], &input) != 0)
    {
        return 1;
    }

    int eredmeny = feldolgoz(argv[1], &input);

    buffer_free(&input);
    return 0 == eredmeny ? 0 : 1;
}
