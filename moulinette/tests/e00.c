#include "librev.h"
#include "verdict.h"
#include <stdlib.h>
#include <string.h>

/* rev_substr(s, debut, len) : copie allouee d'au plus len octets a partir de
   debut. Si debut depasse la fin, la chaine vide. Jamais NULL sauf echec
   d'allocation. */

static int cas(const char *s, unsigned int d, size_t l, const char *attendu)
{
    char *r = rev_substr(s, d, l);
    int   ko;

    if (!r)
        return fprintf(stderr, "rev_substr(\"%s\", %u, %zu) renvoie NULL\n", s, d, l), 1;
    ko = strcmp(r, attendu) != 0;
    if (ko)
        fprintf(stderr, "rev_substr(\"%s\", %u, %zu) donne \"%s\", attendu \"%s\"\n",
                s, d, l, r, attendu);
    free(r);
    return ko;
}

int main(void)
{
    if (cas("bonjour", 0, 7, "bonjour")) return 1;
    if (cas("bonjour", 0, 3, "bon"))     return 1;
    if (cas("bonjour", 3, 4, "jour"))    return 1;
    if (cas("bonjour", 3, 99, "jour"))   return 1;
    if (cas("bonjour", 7, 4, ""))        return 1;
    if (cas("bonjour", 42, 4, ""))       return 1;
    if (cas("bonjour", 2, 0, ""))        return 1;
    if (cas("", 0, 5, ""))               return 1;
    REUSSI();
}
