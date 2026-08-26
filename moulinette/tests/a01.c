#include "librev.h"
#include "capture.h"
#include "verdict.h"
#include <string.h>

int main(void)
{
    const char *out;
    int         r;

    cap_begin();
    r = rev_putstr("hello");
    out = cap_end();
    if (strcmp(out, "hello") != 0)
        ECHEC("rev_putstr(\"hello\") a ecrit \"%s\"", out);
    if (r != 5)
        ECHEC("rev_putstr(\"hello\") renvoie %d, attendu 5", r);

    cap_begin();
    r = rev_putstr("");
    out = cap_end();
    if (out[0] != '\0')
        ECHEC("rev_putstr(\"\") a ecrit \"%s\", attendu rien", out);
    if (r != 0)
        ECHEC("rev_putstr(\"\") renvoie %d, attendu 0", r);

    {
        static const char phrase[] = "l'octet nul ne doit pas etre ecrit";

        cap_begin();
        rev_putstr(phrase);
        out = cap_end();
        if (strlen(out) != sizeof phrase - 1)
            ECHEC("longueur ecrite %zu, attendu %zu : l'octet nul est-il ecrit ?",
                  strlen(out), sizeof phrase - 1);
    }

    REUSSI();
}
