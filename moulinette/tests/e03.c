#include "librev.h"
#include "verdict.h"
#include <stdlib.h>

int main(void)
{
    int      valeur = 42;
    t_liste *n = rev_lstnew(&valeur);

    if (!n)                      ECHEC("rev_lstnew renvoie NULL");
    if (n->contenu != &valeur)   ECHEC("rev_lstnew doit stocker le pointeur tel quel, sans copier");
    if (n->suivant != NULL)      ECHEC("rev_lstnew doit initialiser suivant a NULL");
    free(n);

    n = rev_lstnew(NULL);
    if (!n)                      ECHEC("rev_lstnew(NULL) doit allouer un maillon, pas renvoyer NULL");
    if (n->contenu != NULL)      ECHEC("rev_lstnew(NULL) : contenu doit valoir NULL");
    free(n);

    REUSSI();
}
