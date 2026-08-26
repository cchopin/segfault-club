#include "librev.h"
#include "capture.h"
#include "verdict.h"
#include <limits.h>
#include <stdio.h>
#include <string.h>

/* rev_printf gere %c %s %d %i %u %x %X %% et rien d'autre : ni drapeau, ni
   largeur, ni precision. %s avec NULL affiche "(null)", comme la glibc.
   La valeur de retour est le nombre de caracteres ecrits.
   Chaque cas est confronte a snprintf, sortie et retour compris. */

#define VERIF(...)                                                            \
    do {                                                                      \
        char        attendu[512];                                             \
        const char *vu;                                                       \
        int         ra;                                                       \
        int         rv;                                                       \
                                                                              \
        ra = snprintf(attendu, sizeof attendu, __VA_ARGS__);                  \
        cap_begin();                                                          \
        rv = rev_printf(__VA_ARGS__);                                         \
        vu = cap_end();                                                       \
        if (strcmp(vu, attendu) != 0)                                         \
            ECHEC("sortie \"%s\", attendu \"%s\"", vu, attendu);              \
        if (rv != ra)                                                         \
            ECHEC("retour %d, attendu %d (sortie \"%s\")", rv, ra, attendu);  \
    } while (0)

int main(void)
{
    VERIF("aucune conversion");
    VERIF("");
    VERIF("cent pour cent %%");
    VERIF("%%%%");

    VERIF("[%c]", 'A');
    VERIF("[%c]", '0');
    VERIF("[%c]", ' ');

    VERIF("[%s]", "texte");
    VERIF("[%s]", "");
    VERIF("[%s]", (char *)NULL);

    VERIF("[%d]", 0);
    VERIF("[%d]", 42);
    VERIF("[%d]", -42);
    VERIF("[%d]", INT_MAX);
    VERIF("[%d]", INT_MIN);
    VERIF("[%i]", -7);

    VERIF("[%u]", 0u);
    VERIF("[%u]", 4294967295u);
    VERIF("[%u]", 42u);

    VERIF("[%x]", 0u);
    VERIF("[%x]", 255u);
    VERIF("[%x]", 0xdeadbeefu);
    VERIF("[%X]", 0xdeadbeefu);
    VERIF("[%X]", 0u);

    VERIF("%s a %d ans (%c), %x en hexa, %u sans signe%%\n",
          "Ada", 36, 'L', 3735928559u, 4294967295u);
    VERIF("%d%d%d%d%d", 1, 2, 3, 4, 5);
    VERIF("%s%s%s", "un", "deux", "trois");
    VERIF("%c%c%c%c", 'a', 'b', 'c', 'd');

    REUSSI();
}
