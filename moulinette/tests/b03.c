#include "librev.h"
#include "verdict.h"
#include <limits.h>

/* INT_MIN n'a pas de valeur absolue representable : le comportement est laisse
 * au choix de l'auteur et n'est donc pas verifie ici. Tout le reste l'est. */

int main(void)
{
    long i;
    long pas;
    long attendu;

    pas = mouli_full() ? 1 : 4099;
    for (i = (long)INT_MIN + 1; i <= INT_MAX; i += pas) {
        attendu = i < 0 ? -i : i;
        if (rev_abs((int)i) != (int)attendu)
            ECHEC("rev_abs(%ld) renvoie %d, attendu %ld", i, rev_abs((int)i), attendu);
    }
    if (rev_abs(0) != 0)
        ECHEC("rev_abs(0) renvoie %d, attendu 0", rev_abs(0));
    if (rev_abs(INT_MAX) != INT_MAX)
        ECHEC("rev_abs(INT_MAX) renvoie %d", rev_abs(INT_MAX));

    REUSSI();
}
