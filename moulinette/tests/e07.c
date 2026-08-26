#include "librev.h"
#include "verdict.h"
#include <stdlib.h>

static void *double_entier(void *p)
{
    int *n = malloc(sizeof *n);
    if (!n) return NULL;
    *n = *(int *)p * 2;
    return n;
}

int main(void)
{
    t_liste *source = NULL;
    t_liste *image;
    t_liste *m;
    int      i;

    for (i = 1; i <= 5; i++) {
        int *c = malloc(sizeof *c);
        if (!c) ECHEC("allocation impossible");
        *c = i;
        rev_lstadd_back(&source, rev_lstnew(c));
    }

    image = rev_lstmap(source, double_entier, free);
    if (!image)
        ECHEC("rev_lstmap renvoie NULL");
    if (rev_lstsize(image) != 5)
        ECHEC("la liste image compte %d maillons, attendu 5", rev_lstsize(image));

    m = image;
    for (i = 1; i <= 5; i++) {
        if (*(int *)m->contenu != i * 2)
            ECHEC("maillon %d : contenu %d, attendu %d", i, *(int *)m->contenu, i * 2);
        m = m->suivant;
    }
    if (*(int *)source->contenu != 1)
        ECHEC("rev_lstmap ne doit pas modifier la liste source");

    rev_lstclear(&image, free);
    rev_lstclear(&source, free);
    REUSSI();
}
