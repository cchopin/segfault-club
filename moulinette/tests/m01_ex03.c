#include "librev.h"
#include "capture.h"
#include "verdict.h"
#include <limits.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    static const unsigned int cas[] = { 0u, 1u, 9u, 10u, 15u, 16u, 255u,
                                        4096u, 0xdeadbeefu, UINT_MAX };
    char        attendu[32];
    char        vu[32];
    const char *out;
    long        i;
    long        pas;

    for (i = 0; i < (long)(sizeof cas / sizeof *cas); i++) {
        snprintf(attendu, sizeof attendu, "%x", cas[i]);
        cap_begin();
        rev_puthex(cas[i]);
        out = cap_end();
        snprintf(vu, sizeof vu, "%s", out);
        if (strcmp(vu, attendu) != 0)
            ECHEC("rev_puthex(%u) a ecrit \"%s\", attendu \"%s\" (minuscules, sans prefixe)",
                  cas[i], vu, attendu);
    }

    pas = mouli_full() ? 1 : 40009;
    for (i = 0; i <= UINT_MAX; i += pas) {
        snprintf(attendu, sizeof attendu, "%x", (unsigned int)i);
        cap_begin();
        rev_puthex((unsigned int)i);
        out = cap_end();
        snprintf(vu, sizeof vu, "%s", out);
        if (strcmp(vu, attendu) != 0)
            ECHEC("rev_puthex(%lu) a ecrit \"%s\", attendu \"%s\"", i, vu, attendu);
    }

    REUSSI();
}
