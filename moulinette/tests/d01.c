#include "librev.h"
#include "verdict.h"
#include <limits.h>

int main(void)
{
    long i;
    long pas;

    if (rev_swap_bytes(0x41424344u) != 0x44434241u)
        ECHEC("rev_swap_bytes(0x41424344) renvoie 0x%08x, attendu 0x44434241",
              rev_swap_bytes(0x41424344u));

    /* Propriete d'involution : appliquee deux fois, la fonction rend l'entree.
       Elle se verifie sans connaitre le resultat intermediaire. */
    pas = mouli_full() ? 1 : 4099;
    for (i = 0; i <= UINT_MAX; i += pas) {
        unsigned int x = (unsigned int)i;
        if (rev_swap_bytes(rev_swap_bytes(x)) != x)
            ECHEC("rev_swap_bytes appliquee deux fois a 0x%08x donne 0x%08x",
                  x, rev_swap_bytes(rev_swap_bytes(x)));
    }

    REUSSI();
}
