/* capture.h : redirige le descripteur 1 vers un tuyau, pour verifier la sortie
 * des fonctions d'affichage. Fonctionne aussi bien pour write(1, ...) que pour
 * printf, puisque la redirection porte sur le descripteur lui-meme.
 *
 * Limite : le tampon d'un tuyau vaut 64 Kio sous Linux. Une fonction qui ecrit
 * davantage avant cap_end() bloquerait. Les tests restent tres en deca.
 */

#ifndef CAPTURE_H
# define CAPTURE_H

# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>

static int  cap_fd = -1;
static int  cap_saved = -1;
static char cap_buf[65536];

static inline void cap_begin(void)
{
    int p[2];

    fflush(stdout);
    cap_saved = dup(1);
    if (cap_saved < 0 || pipe(p) != 0)
        exit(99);
    if (dup2(p[1], 1) < 0)
        exit(99);
    close(p[1]);
    cap_fd = p[0];
}

static inline const char *cap_end(void)
{
    ssize_t n;

    fflush(stdout);
    dup2(cap_saved, 1);
    close(cap_saved);
    n = read(cap_fd, cap_buf, sizeof cap_buf - 1);
    if (n < 0)
        n = 0;
    cap_buf[n] = '\0';
    close(cap_fd);
    return cap_buf;
}

#endif
