#include "librev.h"
#include "verdict.h"
#include <stdlib.h>
#include <string.h>

int main(void)
{
    static const char *cas[] = { "", "a", "bonjour", "avec des espaces et 0123456789" };
    size_t i;

    for (i = 0; i < sizeof cas / sizeof *cas; i++) {
        char *d = rev_strdup(cas[i]);
        if (d == NULL)
            ECHEC("rev_strdup(\"%s\") renvoie NULL", cas[i]);
        if (d == cas[i])
            ECHEC("rev_strdup doit allouer une copie, pas renvoyer son argument");
        if (strcmp(d, cas[i]) != 0)
            ECHEC("rev_strdup(\"%s\") a copie \"%s\"", cas[i], d);
        d[0] = 'X';              /* la copie doit etre modifiable */
        free(d);
    }

    REUSSI();
}
