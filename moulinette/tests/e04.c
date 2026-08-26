#include "librev.h"
#include "verdict.h"
#include <stdlib.h>

int main(void)
{
    static int  v[5] = { 0, 1, 2, 3, 4 };
    t_liste    *liste = NULL;
    t_liste    *m;
    t_liste    *suite;
    int         i;

    rev_lstadd_back(&liste, NULL);
    if (liste != NULL)
        ECHEC("rev_lstadd_back avec un maillon NULL ne doit rien modifier");

    for (i = 0; i < 5; i++) {
        m = rev_lstnew(&v[i]);
        if (!m) ECHEC("allocation impossible");
        rev_lstadd_back(&liste, m);
    }

    m = liste;
    for (i = 0; i < 5; i++) {
        if (!m)                     ECHEC("la liste s'arrete apres %d maillons, attendu 5", i);
        if (m->contenu != &v[i])    ECHEC("maillon %d : ajout en queue non respecte", i);
        m = m->suivant;
    }
    if (m != NULL)                  ECHEC("la liste depasse 5 maillons");

    for (m = liste; m; m = suite) { suite = m->suivant; free(m); }
    REUSSI();
}
