#include <stdio.h>

int main(void)
{
    unsigned int         v = 0x41424344u;
    const unsigned char *p = (const unsigned char *)&v;
    int                  i;

    for (i = 0; i < 4; i++)
        printf("%02x%s", p[i], i == 3 ? "\n" : " ");
    return 0;
}
