#include "librev.h"
#include "verdict.h"
#include <stdlib.h>

int main(void)
{
    static const char *cas[] = {
        "0", "1", "42", "-42", "+7", "  12", "\t\n\v\f\r 34", "007",
        "12ab", "ab12", "", "-", "+", "2147483647", "-2147483648",
        "  -0", "9x9"
    };
    size_t i;

    for (i = 0; i < sizeof cas / sizeof *cas; i++)
        if (rev_atoi(cas[i]) != atoi(cas[i]))
            ECHEC("rev_atoi(\"%s\") renvoie %d, la libc renvoie %d",
                  cas[i], rev_atoi(cas[i]), atoi(cas[i]));

    REUSSI();
}
