#include "librev.h"
#include "verdict.h"
#include <stdlib.h>

/* ASan signale toute fuite : c'est lui qui verifie que les maillons et leurs
   contenus sont bien liberes. */

int main(void)
{
    t_liste *liste = NULL;
    t_liste *m;
    int      i;

    for (i = 0; i < 6; i++) {
        int *c = malloc(sizeof *c);
        if (!c) ECHEC("allocation impossible");
        *c = i;
        m = rev_lstnew(c);
        if (!m) { free(c); ECHEC("allocation impossible"); }
        rev_lstadd_back(&liste, m);
    }

    rev_lstclear(&liste, free);
    if (liste != NULL)
        ECHEC("rev_lstclear doit remettre le pointeur de tete a NULL");

    rev_lstclear(&liste, free);   /* sur une liste deja vide : sans effet */
    REUSSI();
}
