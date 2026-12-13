# Tomorito program - dokumentacio

RLE (run-length encoding) tomorito C-ben. Beolvas egy szovegfajlt, tomoriti, kimenti
`<fajlnev>.archive` fajlba, visszaolvassa, ellenorzi a checksumot, kitomoriti,
osszehasonlitja az eredetivel, es kiirja a tomoritesi ratat.

## Forditas es futtatas

```sh
make            # gcc -W -Wall -Wextra -pedantic, 0 warning
./tomorito fajl.txt
make clean
```

Pelda kimenet:

```text
Tartalom egyezik az eredetivel.
Eredeti meret: 10 bajt
Tomoritett meret: 34 bajt
Tomorites rata: 340.00%
```

Fontos: kis fajlnal az `.archive` **nagyobb**, mint az eredeti (szoveges formatum,
fejlec + `kod;db` sorok). A rata ezert lehet 100% felett. Ez nem hiba, a feladat
szoveges formatumot ker.

Kilepesi kod: `0` siker, `1` hiba (nincs fajl, ures fajl, checksum hiba, eltero tartalom...).

## Fajlstruktura (forrasegysegek)

| Egyseg | Feladat | Reszfeladat |
|---|---|---|
| `buffer.h/.c` | dinamikusan novekvo bajt puffer | 1 |
| `fileio.h/.c` | fajl beolvasas pufferbe, fajlmeret | 1, 5 |
| `tomoritett.h/.c` | `RleBlokk`, `TomoritettAdat` struktura es kezelese | 2 |
| `rle.h/.c` | `tomorit()` es `kitomorit()` | 2, 4 |
| `checksum.h/.c` | checksum szamitas pointer-aritmetikaval | 3 |
| `archive.h/.c` | `.archive` mentes, betoltes, validalas | 3 |
| `stats.h/.c` | tomoritesi rata | 5 |
| `main.c` | folyamat osszefogasa | 5 |
| `Makefile` | forditas | - |

Fuggosegek (ki kit hasznal):

```text
main -> fileio -> buffer
main -> rle -> tomoritett
main -> archive -> checksum -> tomoritett
main -> stats
```

## Adatszerkezetek

### `Buffer` ([buffer.h](buffer.h))

```c
typedef struct { unsigned char *data; size_t size; size_t capacity; } Buffer;
```

- `size`: hany bajt van benne, `capacity`: hany bajt fer bele.
- `buffer_init` 16 bajttal indul (`BUF_INIT_SIZE`).
- `buffer_push` ha tele van, **duplazza** a meretet (`realloc`).
- `buffer_shrink` pontosra zsugorit (`size` == `capacity`).
- `buffer_free` felszabadit, nullaz.

### `RleBlokk` es `TomoritettAdat` ([tomoritett.h](tomoritett.h))

```c
typedef struct { char karakter; unsigned int darabszam; } RleBlokk;
typedef struct { RleBlokk *blokkok; size_t blokk_szam; size_t kapacitas; } TomoritettAdat;
```

- `AAAAABBB` -> `{A,5}`, `{B,3}`.
- `blokkok` dinamikus tomb, kezdeti kapacitas 8 (`BLOKK_KEZDETI_KAPACITAS`).
- `blokk_hozzaad` egy uj blokkot tesz a vegere, tele tombnel duplaz.
- `tomoritett_zsugorit` pontosra vagja a tombot.
- `tomoritett_felszabadit` a tombot es a structot is felszabaditja (`NULL`-t elvisel).

## Reszfeladatok

### 1. Dinamikus fajlbeolvasas ([fileio.c](fileio.c))

`read_file(path, &buffer)`:

1. `fopen` "rb" modban; hiba -> `perror`, `-1`.
2. `buffer_init(16)`.
3. `fgetc` ciklus, bajtonkent `buffer_push`.
4. `ferror` ellenorzes.
5. Ures fajl -> hibauzenet, puffer felszabaditva, `-1`.
6. Lezaro `'\0'` hozzaadasa, majd `buffer_shrink` -> a puffer merete **pontosan** a szoveg hossza + 1.

Minden hibaagon fel van szabaditva a puffer es be van zarva a fajl -> nincs memoriaszivargas.

### 2. Tomorites ([rle.c](rle.c) `tomorit`)

```c
TomoritettAdat *tomorit(const char *nyers_szoveg);
```

- `p` pointerrel vegigmegy a szovegen.
- Ha az utolso blokk karaktere megegyezik a mostanival -> `darabszam++`.
- Kulonben `blokk_hozzaad(adat, *p, 1)`.
- Specialis karakter (szokoz, `\n`, tab) ugyanugy blokk, mint barmi mas -> vesztesegmentes.
- Ha a `darabszam` elerne az `UINT_MAX`-ot, uj blokk indul (tulcsordulas ellen).
- A vegen `tomoritett_zsugorit`.
- Hiba (malloc) -> mindent felszabadit, `NULL`.

### 3. Checksum es fajlkezeles

#### Checksum ([checksum.c](checksum.c))

```c
unsigned long long checksum_szamol(const TomoritettAdat *adat);
```

Indexeles (`[]`) nelkul, `p` es `vege` pointerekkel:

```text
cs = 0
minden blokkra:
    cs = cs * 31
    cs = cs + karakter + darabszam
    cs = cs % 1000000007
```

- `unsigned long long`-ot hasznalunk: `cs` max ~1e9, szorozva 31-gyel ~3.1e10, ami **tulcsordulna** 32 biten.
- A karaktert `unsigned char`-on keresztul konvertaljuk, hogy a negativ `char` (pl. ekezetes UTF-8 bajt) ne adjon hatalmas szamot.

Ellenorzes `AAAAABBBCC`-re:

| blokk | szamitas | cs |
|---|---|---|
| A:5 | (0*31)+65+5 | 70 |
| B:3 | (70*31)+66+3 | 2239 |
| C:2 | (2239*31)+67+2 | 69478 |

A fejlec: `HEADER: 3;CS:69478` (teszteltuk, pontosan ez lesz).

#### Mentes ([archive.c](archive.c) `archive_ment`)

Szoveges formatum:

```text
HEADER: <blokkok_szama>;CS:<checksum>
<karakter_ascii_kodja>;<darabszam>
<karakter_ascii_kodja>;<darabszam>
...
```

- A karakter ASCII kodkent kerul a fajlba (pl. `10;2` = ket sortores), igy a sortores/szokoz nem rontja el a sorokat.
- Fajlnev: `archive_nev()` -> `<eredeti>.archive` (malloc-olt string, hivo szabaditja fel).
- `ferror` es `fclose` visszateres is ellenorizve (lemez tele stb.).

#### Betoltes es validacio (`archive_betolt`)

1. Elso sor: `sscanf("HEADER: %zu;CS:%llu%n")`, majd ellenorzi hogy a sor tenyleg ott er veget.
2. Tovabbi sorok: `sscanf("%u;%u%n")`, kod <= 255, darabszam > 0.
3. A blokkok `blokk_hozzaad`-dal kerulnek a tombbe (a fejlec szamat **nem** hisszuk el foglalashoz -> egy hamis fejlec nem okozhat hatalmas malloc-ot).
4. Vegen: a beolvasott blokkszam **es** az ujraszamolt checksum is egyezzen a fejlecevel.
5. Eltereskor:

```text
KRITIKUS HIBA: <fajl> modositva lett (checksum nem egyezik), kitomorites megtagadva
```

   a memoria felszabadul, a fuggveny `NULL`-t ad vissza.

### 4. Kitomorites ([rle.c](rle.c) `kitomorit`)

```c
char *kitomorit(const TomoritettAdat *adat);
```

1. Elso korben osszeadja a `darabszam`-okat (+1 a `'\0'`-nak) -> pontos hossz.
2. `malloc` a pontos meretre.
3. Masodik korben `*cel++ = p->karakter;` -> **nincs indexeles**, csak pointer leptetes.
4. Lezaro `'\0'`.

A hivo `free()`-zi az eredmenyt.

### 5. Main es statisztika ([main.c](main.c), [stats.c](stats.c))

`main` -> `feldolgoz()` sorrendje:

1. `read_file` (argv[1])
2. `tomorit`
3. `archive_ment` (`<fajl>.archive`)
4. `archive_betolt` (ez ellenoriz checksumot)
5. `kitomorit`
6. `strcmp` az eredetivel (elvaras: egyezik)
7. rata: `tomorites_rata(archive_meret, eredeti_meret)` = `tomoritett / eredeti * 100`

- Az `archive_meret`-et a **fajlbol** olvassuk (`file_size`: `fseek` + `ftell`), nem becsuljuk.
- Eredeti meret: `input.size - 1` (a `'\0'` nem resze a fajlnak).
- Ha a fajl `'\0'` bajtot tartalmaz (binaris), a `strlen` elter a merettol -> hibauzenet, mert a C-string nem tudna kezelni.

#### Memoriakezeles

`feldolgoz()` minden mutatot `NULL`-ra inicializal, a lepesek egymas utan, `NULL` ellenorzessel futnak,
a vegen **egyetlen helyen** szabadul fel minden (`free(NULL)` es `tomoritett_felszabadit(NULL)` biztonsagos).
Igy barmelyik lepesnel megszakad a folyamat, nincs szivargas. A `main` a `Buffer`-t szabaditja.

Ellenorizve macOS `leaks` eszkozzel: `0 leaks for 0 total leaked bytes`.

## Kodolasi stilus

- Nev: minimal-hungarian, ekezet nelkul (`tomorit`, `darabszam`, `blokk_hozzaad`); a mar meglevo `buffer_*`/`read_file` marad.
- Pointer: `type *nev` (pl. `const char *p`).
- Kapcsos zarojel kulon sorban (Allman), `NULL == x` sorrend, `sizeof *ptr`.
- Kommentek roviden, ekezet nelkul.
- Standard fuggvenyek: `malloc`, `realloc`, `free`, `fopen`, `fgetc`, `fgets`, `fprintf`, `sscanf`, `fseek`, `ftell`, `strlen`, `strcpy`, `strcat`, `strcmp`, `perror`.

## Tesztek (kezzel lefuttatva)

| Eset | Eredmeny |
|---|---|
| `AAAAABBBCC` | fejlec `HEADER: 3;CS:69478`, kitomorites egyezik |
| tobb soros szoveg, szokozok, ekezetek | egyezik |
| ures fajl | hibauzenet, kilepesi kod 1 |
| nem letezo fajl | hibauzenet, kilepesi kod 1 |
| ~130 KB szoveg (nagy fajl) | egyezik |
| modositott `darabszam` az `.archive`-ban | KRITIKUS HIBA, elutasitva |
| hamis blokkszam a fejlecben | KRITIKUS HIBA, elutasitva |
| serult fejlec / ures archive | `hibas fejlec`, elutasitva |
| `leaks` | 0 szivargas |

## Ismert korlatok

- A tomoritett fajl szoveges, ezert rovid vagy keveset ismetlodo szovegnel nagyobb, mint az eredeti.
- Binaris (`\0` tartalmu) fajlt nem kezel.
- `darabszam` `unsigned int`; 4 milliard feletti futamnal uj blokk indul.
- A `main` mindig felulirja a meglevo `<fajl>.archive`-ot.

## Tanulasi tippek

1. Kezdd a `tomoritett.h`-val: ez az adatmodell.
2. Utana `rle.c`: a ket pointeres ciklus a lenyeg.
3. `checksum.c` kicsi, kezzel kovesd az `AAAAABBBCC` peldat.
4. `archive.c`-nal nezd meg a `%n` hasznalatat az `sscanf`-ben (hany karaktert olvasott el).
5. Vegul `main.c`: a `feldolgoz()` lepesei a feladat 5. pontjat kovetik.
