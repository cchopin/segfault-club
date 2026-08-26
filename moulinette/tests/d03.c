#include "librev.h"
#include "capture.h"
#include "verdict.h"
#include <stdio.h>
#include <string.h>

/* Reference : le format de hexdump -C, sans compression des lignes repetees
   ni ligne d'offset final. Le contrat complet est dans SPEC.md. */

static void ref_hexdump(const unsigned char *p, size_t n, char *out, size_t max)
{
    size_t i;
    size_t j;
    size_t len = 0;

    for (i = 0; i < n; i += 16) {
        len += (size_t)snprintf(out + len, max - len, "%08zx  ", i);
        for (j = 0; j < 16; j++) {
            if (i + j < n)
                len += (size_t)snprintf(out + len, max - len, "%02x ", p[i + j]);
            else
                len += (size_t)snprintf(out + len, max - len, "   ");
            if (j == 7)
                len += (size_t)snprintf(out + len, max - len, " ");
        }
        len += (size_t)snprintf(out + len, max - len, " |");
        for (j = 0; j < 16 && i + j < n; j++) {
            unsigned char c = p[i + j];
            len += (size_t)snprintf(out + len, max - len, "%c",
                                    (c >= 32 && c < 127) ? c : '.');
        }
        len += (size_t)snprintf(out + len, max - len, "|\n");
    }
    out[len] = '\0';
}

int main(void)
{
    static const size_t tailles[] = { 0, 1, 7, 8, 9, 15, 16, 17, 33, 64 };
    unsigned char       buf[64];
    char                attendu[4096];
    char                vu[4096];
    const char         *out;
    size_t              i;

    for (i = 0; i < sizeof buf; i++)
        buf[i] = (unsigned char)(i * 5 + 1);   /* imprimables et non imprimables */

    for (i = 0; i < sizeof tailles / sizeof *tailles; i++) {
        ref_hexdump(buf, tailles[i], attendu, sizeof attendu);

        cap_begin();
        rev_hexdump(buf, tailles[i]);
        out = cap_end();
        snprintf(vu, sizeof vu, "%s", out);

        if (strcmp(vu, attendu) != 0)
            ECHEC("rev_hexdump(p, %zu) a ecrit\n---\n%s---\nattendu\n---\n%s---",
                  tailles[i], vu, attendu);
    }

    REUSSI();
}
