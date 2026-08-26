#include <stdio.h>

struct s { char a; int b; char c; };

int main(void) { printf("%zu\n", sizeof(struct s)); return 0; }
