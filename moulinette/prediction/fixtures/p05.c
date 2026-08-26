/* La boucle subsiste-t-elle en -O2, ou le compilateur calcule-t-il 5050 ? */

int somme(void)
{
    int s = 0;
    int i;

    for (i = 1; i <= 100; i++)
        s += i;
    return s;
}
