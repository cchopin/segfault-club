/* Combien d'instructions call subsistent une fois le fichier compile en -O2 ? */

static int carre(int x) { return x * x; }

int somme_carres(int n)
{
    int s = 0;
    int i;

    for (i = 0; i < n; i++)
        s += carre(i);
    return s;
}
