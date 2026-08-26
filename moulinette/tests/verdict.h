/* verdict.h — protocole des tests.
 *
 * Un test renvoie 0 s'il passe, 1 s'il echoue, et decrit l'ecart sur la sortie
 * d'erreur. La moulinette ne lit que le code de retour et la premiere ligne
 * d'explication ; c'est tout le contrat.
 */

#ifndef VERDICT_H
# define VERDICT_H

# include <stdio.h>
# include <stdlib.h>

# define ECHEC(...)  do { fprintf(stderr, __VA_ARGS__); fputc('\n', stderr); return 1; } while (0)
# define REUSSI()    return 0

/* MOULI_FULL=1 fait passer les tests balayables en mode exhaustif (plus long).
 * Par defaut ils echantillonnent : bornes explicites plus un pas premier. */
static inline int mouli_full(void) { return getenv("MOULI_FULL") != NULL; }

#endif
