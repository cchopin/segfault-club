int rev_strcmp(const char *a, const char *b)
{
    while (*a && *a == *b) {
        a++;
        b++;
    }
    return *a - *b;          /* char signe : "\xff" passe pour negatif */
}
