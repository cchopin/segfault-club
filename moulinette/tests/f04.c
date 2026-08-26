#include "librev.h"
#include "verdict.h"
#include <string.h>

/* CRC-32 dit IEEE : polynome reflechi 0xEDB88320, initialisation et xor final
   a 0xFFFFFFFF. C'est celui de zlib, de gzip et de PNG. */

int main(void)
{
    static const struct { const char *s; unsigned int crc; } cas[] = {
        { "",           0x00000000u },
        { "a",          0xE8B7BE43u },
        { "abc",        0x352441C2u },
        { "123456789",  0xCBF43926u },
        { "The quick brown fox jumps over the lazy dog", 0x414FA339u },
    };
    unsigned char zeros[32];
    size_t i;

    for (i = 0; i < sizeof cas / sizeof *cas; i++)
        if (rev_crc32(cas[i].s, strlen(cas[i].s)) != cas[i].crc)
            ECHEC("rev_crc32(\"%s\") renvoie 0x%08X, attendu 0x%08X",
                  cas[i].s, rev_crc32(cas[i].s, strlen(cas[i].s)), cas[i].crc);

    memset(zeros, 0, sizeof zeros);
    if (rev_crc32(zeros, 32) != 0x190A55ADu)
        ECHEC("rev_crc32 sur 32 octets nuls renvoie 0x%08X, attendu 0x190A55AD",
              rev_crc32(zeros, 32));

    REUSSI();
}
