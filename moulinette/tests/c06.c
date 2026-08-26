#include "librev.h"
#include "verdict.h"
#include <string.h>

/* Le cas decisif est le chevauchement : c'est la seule chose qui distingue
 * memmove de memcpy, et un test qui l'omet ne prouve rien. */

int main(void)
{
    unsigned char vu[32];
    unsigned char at[32];
    void         *r;
    size_t        i;
    long          d;
    size_t        n;

    for (d = -8; d <= 8; d++) {
        for (n = 0; n <= 12; n++) {
            for (i = 0; i < sizeof vu; i++)
                vu[i] = at[i] = (unsigned char)('0' + i % 10);

            r = rev_memmove(vu + 12 + d, vu + 12, n);
            memmove(at + 12 + d, at + 12, n);

            if (r != vu + 12 + d)
                ECHEC("rev_memmove doit renvoyer dst (decalage %ld, n=%zu)", d, n);
            if (memcmp(vu, at, sizeof vu) != 0)
                ECHEC("rev_memmove avec chevauchement (decalage %ld, n=%zu) : "
                      "resultat different de la libc", d, n);
        }
    }

    REUSSI();
}
