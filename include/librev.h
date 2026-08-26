/* librev.h : bibliotheque personnelle du programme « Le C par le desassemblage ».
 *
 * Chaque prototype est un contrat : la moulinette verifie que votre definition
 * correspond exactement a la declaration ci-dessous. Ne modifiez pas ce fichier.
 */

#ifndef LIBREV_H
# define LIBREV_H

# include <stddef.h>

/* --- serie A : affichage, sans printf, sur le seul appel systeme write --- */

int             rev_putchar(char c);
int             rev_putstr(const char *s);
void            rev_putnbr(int n);
void            rev_puthex(unsigned int n);

/* --- serie B : classification de caracteres --- */

int             rev_isdigit(int c);
int             rev_isalpha(int c);
int             rev_toupper(int c);
int             rev_abs(int n);

/* --- serie C : chaines et memoire --- */

size_t          rev_strlen(const char *s);
char           *rev_strcpy(char *dst, const char *src);
int             rev_strcmp(const char *a, const char *b);
char           *rev_strchr(const char *s, int c);
void           *rev_memset(void *b, int c, size_t n);
void           *rev_memcpy(void *dst, const void *src, size_t n);
void           *rev_memmove(void *dst, const void *src, size_t n);
char           *rev_strdup(const char *s);
int             rev_atoi(const char *s);

/* --- serie D : representation binaire --- */

void            rev_putbits(unsigned int n);
unsigned int    rev_swap_bytes(unsigned int n);
int             rev_popcount(unsigned int n);
void            rev_hexdump(const void *p, size_t n);

/* --- serie E : allocation, decoupage, liste chainee --- */

typedef struct s_liste {
    void            *contenu;
    struct s_liste  *suivant;
}   t_liste;

char           *rev_substr(const char *s, unsigned int debut, size_t len);
char           *rev_strjoin(const char *a, const char *b);
char          **rev_split(const char *s, char sep);

t_liste        *rev_lstnew(void *contenu);
void            rev_lstadd_back(t_liste **liste, t_liste *nouveau);
int             rev_lstsize(t_liste *liste);
void            rev_lstclear(t_liste **liste, void (*liberer)(void *));
t_liste        *rev_lstmap(t_liste *liste, void *(*f)(void *), void (*liberer)(void *));

/* --- serie F : outillage d'analyste --- */

void            rev_xor_buf(void *buf, size_t n, const void *cle, size_t taille_cle);
void            rev_rotn(char *s, int n);
size_t          rev_base64_encode(const void *src, size_t n, char *dst, size_t max);
size_t          rev_base64_decode(const char *src, void *dst, size_t max);
unsigned int    rev_crc32(const void *buf, size_t n);

/* --- projet : la sortie formatee, ecrite a la main --- */

int             rev_printf(const char *format, ...);

#endif
