#include "librev.h"
#include "verdict.h"
#include <string.h>

/* Cle repetee cycliquement. Applique deux fois, l'operation rend l'entree :
   c'est la propriete qui rend le XOR inutile comme protection. */

int main(void)
{
    unsigned char buf[64];
    unsigned char copie[64];
    const char   *cle = "cle";
    size_t        i;

    for (i = 0; i < sizeof buf; i++)
        buf[i] = copie[i] = (unsigned char)(i * 11 + 3);

    rev_xor_buf(buf, sizeof buf, cle, 3);
    if (memcmp(buf, copie, sizeof buf) == 0)
        ECHEC("rev_xor_buf n'a rien modifie");
    for (i = 0; i < sizeof buf; i++)
        if (buf[i] != (copie[i] ^ (unsigned char)cle[i % 3]))
            ECHEC("octet %zu : 0x%02x, attendu 0x%02x (la cle doit se repeter)",
                  i, buf[i], copie[i] ^ (unsigned char)cle[i % 3]);

    rev_xor_buf(buf, sizeof buf, cle, 3);
    if (memcmp(buf, copie, sizeof buf) != 0)
        ECHEC("appliquee deux fois, rev_xor_buf doit rendre le tampon d'origine");

    rev_xor_buf(buf, 0, cle, 3);   /* n nul : sans effet, sans debordement */
    REUSSI();
}
