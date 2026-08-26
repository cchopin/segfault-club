#include <stddef.h>

size_t rev_strlen(const char *s)
{
    int inutilisee;          /* -Wunused-variable, donc -Werror */
    size_t n = 0;

    while (s[n])
        n++;
    return n;
}
