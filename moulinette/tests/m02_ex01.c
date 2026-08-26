#include "librev.h"
#include "verdict.h"
#include <string.h>

int main(void)
{
    static const char *cas[] = { "", "a", "hello", "avec\0apres", "0123456789" };
    char   dst[64];
    char  *r;
    size_t i;

    for (i = 0; i < sizeof cas / sizeof *cas; i++) {
        memset(dst, '@', sizeof dst);
        r = rev_strcpy(dst, cas[i]);
        if (r != dst)
            ECHEC("rev_strcpy doit renvoyer dst (cas \"%s\")", cas[i]);
        if (memcmp(dst, cas[i], strlen(cas[i]) + 1) != 0)
            ECHEC("rev_strcpy(dst, \"%s\") : contenu ou octet nul incorrect", cas[i]);
        if (dst[strlen(cas[i]) + 1] != '@')
            ECHEC("rev_strcpy(dst, \"%s\") ecrit au-dela de l'octet nul", cas[i]);
    }

    REUSSI();
}
