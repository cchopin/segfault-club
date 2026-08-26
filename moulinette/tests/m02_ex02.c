#include "librev.h"
#include "verdict.h"
#include <string.h>

static int signe(int n) { return (n > 0) - (n < 0); }

int main(void)
{
    static const char *paires[][2] = {
        { "", "" }, { "", "a" }, { "a", "" }, { "abc", "abc" },
        { "abc", "abd" }, { "abd", "abc" }, { "abc", "abcd" }, { "abcd", "abc" },
        { "A", "a" }, { "\xff", "a" }, { "a", "\xff" }, { "\x80", "\x7f" }
    };
    size_t i;

    for (i = 0; i < sizeof paires / sizeof *paires; i++) {
        int vu = signe(rev_strcmp(paires[i][0], paires[i][1]));
        int at = signe(strcmp(paires[i][0], paires[i][1]));
        if (vu != at)
            ECHEC("rev_strcmp(\"%s\", \"%s\") a le signe %d, la libc %d "
                  " : les octets se comparent en non signe",
                  paires[i][0], paires[i][1], vu, at);
    }

    REUSSI();
}
