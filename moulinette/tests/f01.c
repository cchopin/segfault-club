#include "librev.h"
#include "verdict.h"
#include <string.h>

/* Decalage des lettres seulement, casse conservee, le reste intact.
   n peut etre negatif ou depasser 26. */

static int cas(const char *entree, int n, const char *attendu)
{
    char tampon[64];

    strcpy(tampon, entree);
    rev_rotn(tampon, n);
    if (strcmp(tampon, attendu) != 0)
        return fprintf(stderr, "rev_rotn(\"%s\", %d) donne \"%s\", attendu \"%s\"\n",
                       entree, n, tampon, attendu), 1;
    return 0;
}

int main(void)
{
    char aller[32] = "Bonjour, monde 42 !";

    if (cas("abc", 1, "bcd"))                       return 1;
    if (cas("xyz", 3, "abc"))                       return 1;
    if (cas("XYZ", 3, "ABC"))                       return 1;
    if (cas("abc", -1, "zab"))                      return 1;
    if (cas("abc", 27, "bcd"))                      return 1;
    if (cas("abc", 0, "abc"))                       return 1;
    if (cas("Salut 42 !", 13, "Fnyhg 42 !"))        return 1;
    if (cas("", 5, ""))                             return 1;

    rev_rotn(aller, 13);
    rev_rotn(aller, 13);
    if (strcmp(aller, "Bonjour, monde 42 !") != 0)
        ECHEC("deux rotations de 13 doivent rendre la chaine d'origine, obtenu \"%s\"", aller);

    REUSSI();
}
