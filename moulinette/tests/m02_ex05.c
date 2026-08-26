#include "librev.h"
#include "verdict.h"
#include <string.h>

int main(void)
{
    unsigned char src[64];
    unsigned char vu[64];
    unsigned char at[64];
    void         *r;
    size_t        i;
    size_t        n;

    for (i = 0; i < sizeof src; i++)
        src[i] = (unsigned char)(i * 7 + 1);

    for (n = 0; n <= 32; n++) {
        memset(vu, '@', sizeof vu);
        memset(at, '@', sizeof at);
        r = rev_memcpy(vu + 8, src, n);
        memcpy(at + 8, src, n);
        if (r != vu + 8)
            ECHEC("rev_memcpy doit renvoyer dst (n=%zu)", n);
        if (memcmp(vu, at, sizeof vu) != 0)
            ECHEC("rev_memcpy(dst, src, %zu) : contenu different de la libc", n);
    }

    REUSSI();
}
