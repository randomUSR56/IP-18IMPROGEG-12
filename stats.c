#include "stats.h"

// (tomoritett / eredeti) * 100, 0 eredeti meretnel 0-t ad
double tomorites_rata(size_t tomoritett_meret, size_t eredeti_meret)
{
    if (0 == eredeti_meret)
    {
        return 0.0;
    }

    return (double)tomoritett_meret / (double)eredeti_meret * 100.0;
}
