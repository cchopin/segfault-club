#include "librev.h"
#include "verdict.h"
#include <string.h>

int main(void)
{
    unsigned char vu[64];
    unsigned char at[64];
    void         *r;
    size_t        n;

    for (n = 0; n <= 32; n++) {
        memset(vu, '@', sizeof vu);
        memset(at, '@', sizeof at);
        r = rev_memset(vu + 8, 0xAA, n);
        memset(at + 8, 0xAA, n);
        if (r != vu + 8)
            ECHEC("rev_memset doit renvoyer son premier argument (n=%zu)", n);
        if (memcmp(vu, at, sizeof vu) != 0)
            ECHEC("rev_memset(b, 0xAA, %zu) : contenu different de la libc "
                  "(debordement ou remplissage incomplet)", n);
    }

    REUSSI();
}
