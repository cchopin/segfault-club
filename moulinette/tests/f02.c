#include "librev.h"
#include "verdict.h"
#include <string.h>

/* Vecteurs de la RFC 4648. Base64 standard, avec remplissage. */

int main(void)
{
    static const char *entrees[]  = { "", "f", "fo", "foo", "foob", "fooba", "foobar" };
    static const char *attendus[] = { "", "Zg==", "Zm8=", "Zm9v", "Zm9vYg==", "Zm9vYmE=", "Zm9vYmFy" };
    char   dst[64];
    size_t i;
    size_t n;

    for (i = 0; i < sizeof entrees / sizeof *entrees; i++) {
        memset(dst, '@', sizeof dst);
        n = rev_base64_encode(entrees[i], strlen(entrees[i]), dst, sizeof dst);
        if (n != strlen(attendus[i]))
            ECHEC("rev_base64_encode(\"%s\") renvoie %zu, attendu %zu",
                  entrees[i], n, strlen(attendus[i]));
        if (strcmp(dst, attendus[i]) != 0)
            ECHEC("rev_base64_encode(\"%s\") donne \"%s\", attendu \"%s\"",
                  entrees[i], dst, attendus[i]);
    }

    /* Tampon trop court : renvoie 0 et n'ecrit pas au-dela. */
    memset(dst, '@', sizeof dst);
    if (rev_base64_encode("foobar", 6, dst, 4) != 0)
        ECHEC("avec un tampon trop court, rev_base64_encode doit renvoyer 0");

    REUSSI();
}
