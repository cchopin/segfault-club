#include "librev.h"
#include "capture.h"
#include "verdict.h"
#include <limits.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    static const unsigned int cas[] = { 0u, 1u, 2u, 255u, 256u, 0x80000000u,
                                        0xdeadbeefu, UINT_MAX };
    char        attendu[33];
    char        vu[64];
    const char *out;
    size_t      i;
    int         b;

    for (i = 0; i < sizeof cas / sizeof *cas; i++) {
        for (b = 31; b >= 0; b--)
            attendu[31 - b] = (cas[i] >> b) & 1u ? '1' : '0';
        attendu[32] = '\0';

        cap_begin();
        rev_putbits(cas[i]);
        out = cap_end();
        snprintf(vu, sizeof vu, "%s", out);

        if (strcmp(vu, attendu) != 0)
            ECHEC("rev_putbits(%u) a ecrit\n    \"%s\"\n  attendu\n    \"%s\"\n"
                  "  (32 caracteres, poids fort en premier, sans separateur ni retour ligne)",
                  cas[i], vu, attendu);
    }

    REUSSI();
}
