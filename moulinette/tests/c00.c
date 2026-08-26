#include "librev.h"
#include "verdict.h"
#include <string.h>

int main(void)
{
    static const char *cas[] = { "", "a", "ab", "hello", "  espaces  ",
                                 "ligne\navec\tblancs",
                                 "0123456789012345678901234567890123456789" };
    char  grand[4096];
    size_t i;

    for (i = 0; i < sizeof cas / sizeof *cas; i++)
        if (rev_strlen(cas[i]) != strlen(cas[i]))
            ECHEC("rev_strlen(\"%s\") renvoie %zu, attendu %zu",
                  cas[i], rev_strlen(cas[i]), strlen(cas[i]));

    memset(grand, 'x', sizeof grand - 1);
    grand[sizeof grand - 1] = '\0';
    if (rev_strlen(grand) != sizeof grand - 1)
        ECHEC("rev_strlen sur 4095 octets renvoie %zu, attendu %zu",
              rev_strlen(grand), sizeof grand - 1);

    REUSSI();
}
