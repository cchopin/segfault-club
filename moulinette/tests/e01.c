#include "librev.h"
#include "verdict.h"
#include <stdlib.h>
#include <string.h>

static int cas(const char *a, const char *b, const char *attendu)
{
    char *r = rev_strjoin(a, b);
    int   ko;

    if (!r)
        return fprintf(stderr, "rev_strjoin(\"%s\", \"%s\") renvoie NULL\n", a, b), 1;
    ko = strcmp(r, attendu) != 0;
    if (ko)
        fprintf(stderr, "rev_strjoin(\"%s\", \"%s\") donne \"%s\", attendu \"%s\"\n",
                a, b, r, attendu);
    free(r);
    return ko;
}

int main(void)
{
    if (cas("bon", "jour", "bonjour")) return 1;
    if (cas("", "jour", "jour"))       return 1;
    if (cas("bon", "", "bon"))         return 1;
    if (cas("", "", ""))               return 1;
    REUSSI();
}
