#include "librev.h"
#include "verdict.h"
#include <string.h>

int main(void)
{
    static const char *codes[]   = { "", "Zg==", "Zm8=", "Zm9v", "Zm9vYg==", "Zm9vYmE=", "Zm9vYmFy" };
    static const char *attendus[] = { "", "f", "fo", "foo", "foob", "fooba", "foobar" };
    unsigned char dst[64];
    unsigned char aller[96];
    unsigned char retour[64];
    char          code[128];
    size_t        i;
    size_t        n;

    for (i = 0; i < sizeof codes / sizeof *codes; i++) {
        memset(dst, '@', sizeof dst);
        n = rev_base64_decode(codes[i], dst, sizeof dst);
        if (n != strlen(attendus[i]))
            ECHEC("rev_base64_decode(\"%s\") renvoie %zu, attendu %zu",
                  codes[i], n, strlen(attendus[i]));
        if (memcmp(dst, attendus[i], n) != 0)
            ECHEC("rev_base64_decode(\"%s\") : contenu incorrect", codes[i]);
    }

    /* Aller-retour sur des octets quelconques, y compris non imprimables. */
    for (i = 0; i < sizeof retour; i++)
        retour[i] = (unsigned char)(i * 7 + 1);
    for (i = 1; i <= sizeof retour; i++) {
        n = rev_base64_encode(retour, i, code, sizeof code);
        if (n == 0)
            ECHEC("rev_base64_encode echoue sur %zu octets", i);
        if (rev_base64_decode(code, aller, sizeof aller) != i)
            ECHEC("aller-retour sur %zu octets : longueur decodee incorrecte", i);
        if (memcmp(aller, retour, i) != 0)
            ECHEC("aller-retour sur %zu octets : contenu different", i);
    }

    if (rev_base64_decode("Zm9v!!", dst, sizeof dst) != 0)
        ECHEC("un caractere invalide doit faire renvoyer 0");

    REUSSI();
}
