#include "librev.h"
#include "verdict.h"
#include <limits.h>

int main(void)
{
    long i;
    long pas;

    /* Le balayage complet des 4 294 967 296 valeurs prend plusieurs minutes :
       il n'est fait que sous MOULI_FULL=1. */
    pas = mouli_full() ? 1 : 1021;
    for (i = 0; i <= UINT_MAX; i += pas) {
        unsigned int x = (unsigned int)i;
        if (rev_popcount(x) != __builtin_popcount(x))
            ECHEC("rev_popcount(0x%08x) renvoie %d, attendu %d",
                  x, rev_popcount(x), __builtin_popcount(x));
    }
    if (rev_popcount(0u) != 0)
        ECHEC("rev_popcount(0) renvoie %d, attendu 0", rev_popcount(0u));
    if (rev_popcount(UINT_MAX) != 32)
        ECHEC("rev_popcount(UINT_MAX) renvoie %d, attendu 32", rev_popcount(UINT_MAX));

    REUSSI();
}
