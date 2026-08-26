#include "librev.h"
#include "capture.h"
#include "verdict.h"
#include <string.h>

int main(void)
{
    const char *out;
    int         r;

    cap_begin();
    r = rev_putchar('A');
    out = cap_end();
    if (strcmp(out, "A") != 0)
        ECHEC("rev_putchar('A') a ecrit \"%s\", attendu \"A\"", out);
    if (r != 1)
        ECHEC("rev_putchar('A') renvoie %d, attendu 1 (nombre d'octets ecrits)", r);

    cap_begin();
    rev_putchar('\n');
    rev_putchar('z');
    rev_putchar('0');
    out = cap_end();
    if (strcmp(out, "\nz0") != 0)
        ECHEC("trois appels enchaines ont ecrit \"%s\", attendu \"\\nz0\"", out);

    REUSSI();
}
