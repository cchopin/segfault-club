#include "librev.h"
#include "verdict.h"
#include <ctype.h>

int main(void)
{
    int c;

    for (c = -1; c < 256; c++)
        if (!rev_isalpha(c) != !isalpha(c))
            ECHEC("rev_isalpha(%d) renvoie %d, la libc renvoie %d "
                  "(seule la nullite compte, pas la valeur)", c, rev_isalpha(c), isalpha(c));
    REUSSI();
}
