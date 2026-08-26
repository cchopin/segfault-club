#include "librev.h"
#include "verdict.h"
#include <string.h>

int main(void)
{
    static const char  s[] = "bonjour le monde";
    static const int   cs[] = { 'b', 'o', 'e', ' ', 'z', 0, 'a' + 256 };
    size_t i;

    for (i = 0; i < sizeof cs / sizeof *cs; i++) {
        char *vu = rev_strchr(s, cs[i]);
        char *at = strchr(s, cs[i]);
        if (vu != at)
            ECHEC("rev_strchr(s, %d) renvoie %s, la libc %s (decalage %ld attendu)",
                  cs[i], vu ? "un pointeur" : "NULL", at ? "un pointeur" : "NULL",
                  at ? (long)(at - s) : -1L);
    }

    if (rev_strchr(s, 0) != s + strlen(s))
        ECHEC("rev_strchr(s, 0) doit pointer sur l'octet nul final, pas renvoyer NULL");

    REUSSI();
}
