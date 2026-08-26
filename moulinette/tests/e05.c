#include "librev.h"
#include "verdict.h"
#include <stdlib.h>

int main(void)
{
    static int  v[7];
    t_liste    *liste = NULL;
    t_liste    *m;
    t_liste    *suite;
    int         i;

    if (rev_lstsize(NULL) != 0)
        ECHEC("rev_lstsize(NULL) renvoie %d, attendu 0", rev_lstsize(NULL));

    for (i = 0; i < 7; i++) {
        m = rev_lstnew(&v[i]);
        if (!m) ECHEC("allocation impossible");
        rev_lstadd_back(&liste, m);
        if (rev_lstsize(liste) != i + 1)
            ECHEC("rev_lstsize renvoie %d apres %d ajouts", rev_lstsize(liste), i + 1);
    }

    for (m = liste; m; m = suite) { suite = m->suivant; free(m); }
    REUSSI();
}
