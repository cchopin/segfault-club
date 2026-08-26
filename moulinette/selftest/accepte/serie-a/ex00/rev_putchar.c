#include <unistd.h>

int rev_putchar(char c)
{
    return (int)write(1, &c, 1);
}
