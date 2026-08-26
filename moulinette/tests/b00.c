#include "librev.h"
#include "verdict.h"
#include <ctype.h>

int main(void)
{
    int c;

    for (c = -1; c < 256; c++)
        if (!rev_isdigit(c) != !isdigit(c))
            ECHEC("rev_isdigit(%d) renvoie %d, la libc renvoie %d "
                  "(seule la nullite compte, pas la valeur)", c, rev_isdigit(c), isdigit(c));
    REUSSI();
}
