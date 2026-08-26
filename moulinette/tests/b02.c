#include "librev.h"
#include "verdict.h"
#include <ctype.h>

int main(void)
{
    int c;

    for (c = -1; c < 256; c++)
        if (rev_toupper(c) != toupper(c))
            ECHEC("rev_toupper(%d) renvoie %d, la libc renvoie %d",
                  c, rev_toupper(c), toupper(c));
    REUSSI();
}
