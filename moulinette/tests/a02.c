#include "librev.h"
#include "capture.h"
#include "verdict.h"
#include <limits.h>
#include <stdio.h>
#include <string.h>

static int ecart(int n, char *vu, char *attendu)
{
    const char *out;

    snprintf(attendu, 32, "%d", n);
    cap_begin();
    rev_putnbr(n);
    out = cap_end();
    snprintf(vu, 32, "%s", out);
    return strcmp(vu, attendu) != 0;
}

int main(void)
{
    static const int cas[] = { 0, 1, -1, 9, 10, -10, 42, -42, 100000,
                               INT_MAX, INT_MIN, INT_MIN + 1 };
    char  vu[32];
    char  attendu[32];
    long  i;
    long  pas;

    for (i = 0; i < (long)(sizeof cas / sizeof *cas); i++)
        if (ecart(cas[i], vu, attendu))
            ECHEC("rev_putnbr(%d) a ecrit \"%s\", attendu \"%s\"", cas[i], vu, attendu);

    pas = mouli_full() ? 1 : 40009;
    for (i = INT_MIN; i <= INT_MAX; i += pas)
        if (ecart((int)i, vu, attendu))
            ECHEC("rev_putnbr(%ld) a ecrit \"%s\", attendu \"%s\"", i, vu, attendu);

    REUSSI();
}
