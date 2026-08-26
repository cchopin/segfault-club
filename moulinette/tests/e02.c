#include "librev.h"
#include "verdict.h"
#include <stdlib.h>
#include <string.h>

/* rev_split : tableau termine par NULL, sans jeton vide. Les separateurs
   consecutifs, en tete ou en fin, ne produisent rien. */

static void libere(char **t)
{
    size_t i = 0;
    if (!t) return;
    while (t[i]) free(t[i++]);
    free(t);
}

static int cas(const char *s, char sep, const char *attendus[], size_t n)
{
    char **t = rev_split(s, sep);
    size_t i;

    if (!t)
        return fprintf(stderr, "rev_split(\"%s\", '%c') renvoie NULL\n", s, sep), 1;
    for (i = 0; i < n; i++) {
        if (!t[i]) {
            fprintf(stderr, "rev_split(\"%s\", '%c') : %zu jetons, attendu %zu\n", s, sep, i, n);
            libere(t); return 1;
        }
        if (strcmp(t[i], attendus[i]) != 0) {
            fprintf(stderr, "rev_split(\"%s\", '%c') jeton %zu = \"%s\", attendu \"%s\"\n",
                    s, sep, i, t[i], attendus[i]);
            libere(t); return 1;
        }
    }
    if (t[n]) {
        fprintf(stderr, "rev_split(\"%s\", '%c') : plus de %zu jetons, ou tableau "
                        "non termine par NULL\n", s, sep, n);
        libere(t); return 1;
    }
    libere(t);
    return 0;
}

int main(void)
{
    static const char *abc[] = { "a", "b", "c" };
    static const char *un[]  = { "abc" };
    static const char *deux[] = { "deux", "mots" };

    if (cas("a,b,c", ',', abc, 3))      return 1;
    if (cas("abc", ',', un, 1))         return 1;
    if (cas(",,a,,b,,", ',', abc, 2))  return 1;
    if (cas("", ',', un, 0))            return 1;
    if (cas(",,,", ',', un, 0))         return 1;
    if (cas("  deux  mots ", ' ', deux, 2)) return 1;
    REUSSI();
}
