# Contrats de librev

La moulinette applique ces contrats à la lettre. Un prototype qui diffère d'un
`const` ou d'un `size_t` contre `int` est refusé : c'est ce qui rend la
correction automatique possible.

Chaque exercice se rend dans le fichier indiqué, sous `solutions/`.

## Règles communes

- Compilation sans le moindre avertissement sous `-Wall -Wextra -Werror`.
- Une fonction ne dépasse pas 25 lignes (indicatif, `--strict-norme` le rend bloquant).
- Seules les fonctions listées en « autorisé » peuvent être appelées. Le contrôle
  se fait sur les symboles indéfinis du fichier objet, pas sur le texte du source :
  `nm -u` révèle tout appel externe, y compris ceux qu'on croyait discrets.
- `librev` en « autorisé » signifie que les autres fonctions `rev_*` sont permises.

---

## Série A : affichage sans printf

| Exercice | Fichier | Autorisé |
|---|---|---|
| ex00 | `solutions/m01/ex00/rev_putchar.c` | `write` |
| ex01 | `solutions/m01/ex01/rev_putstr.c` | `write`, librev |
| ex02 | `solutions/m01/ex02/rev_putnbr.c` | `write`, librev |
| ex03 | `solutions/m01/ex03/rev_puthex.c` | `write`, librev |

```c
int  rev_putchar(char c);
```
Écrit `c` sur la sortie standard. Renvoie le nombre d'octets écrits, donc `1`.

```c
int  rev_putstr(const char *s);
```
Écrit `s` **sans** son octet nul. Renvoie le nombre d'octets écrits.

```c
void rev_putnbr(int n);
```
Écrit `n` en base 10, signe compris, sans retour à la ligne. Le résultat doit
être identique à `printf("%d", n)` pour toute valeur, `INT_MIN` compris.

`INT_MIN` est le seul cas qui compte : `-INT_MIN` n'est pas représentable, et le
nier fait déborder. UBSan est actif pendant les tests, un débordement signé
échoue donc explicitement au lieu de passer inaperçu.

```c
void rev_puthex(unsigned int n);
```
Écrit `n` en base 16, **minuscules**, sans préfixe `0x`, sans zéros de tête.
Identique à `printf("%x", n)`.

---

## Série B : classification de caractères

| Exercice | Fichier | Autorisé |
|---|---|---|
| ex00 | `solutions/m01b/ex00/rev_isdigit.c` | aucun |
| ex01 | `solutions/m01b/ex01/rev_isalpha.c` | aucun |
| ex02 | `solutions/m01b/ex02/rev_toupper.c` | aucun |
| ex03 | `solutions/m01b/ex03/rev_abs.c` | aucun |

```c
int rev_isdigit(int c);
int rev_isalpha(int c);
```
Renvoient une valeur non nulle si la condition est remplie, `0` sinon. Seule la
nullité est comparée à celle de la libc, pas la valeur exacte : la libc n'est pas
tenue de renvoyer `1`, et le test en tient compte.

```c
int rev_toupper(int c);
```
Renvoie la majuscule correspondante, ou `c` inchangé. Comparé à `toupper` sur
`-1` à `255`.

```c
int rev_abs(int n);
```
Valeur absolue. `INT_MIN` n'a pas de résultat représentable : le comportement
est laissé à votre choix, à documenter en commentaire, et n'est pas testé.

---

## Série C : chaînes et mémoire

| Exercice | Fichier | Autorisé |
|---|---|---|
| ex00 | `solutions/m02/ex00/rev_strlen.c` | aucun |
| ex01 | `solutions/m02/ex01/rev_strcpy.c` | aucun |
| ex02 | `solutions/m02/ex02/rev_strcmp.c` | aucun |
| ex03 | `solutions/m02/ex03/rev_strchr.c` | aucun |
| ex04 | `solutions/m02/ex04/rev_memset.c` | aucun |
| ex05 | `solutions/m02/ex05/rev_memcpy.c` | aucun |
| ex06 | `solutions/m02/ex06/rev_memmove.c` | aucun |
| ex07 | `solutions/m02/ex07/rev_strdup.c` | `malloc`, librev |
| ex08 | `solutions/m02/ex08/rev_atoi.c` | aucun |

```c
size_t rev_strlen(const char *s);
char  *rev_strcpy(char *dst, const char *src);
int    rev_strcmp(const char *a, const char *b);
char  *rev_strchr(const char *s, int c);
void  *rev_memset(void *b, int c, size_t n);
void  *rev_memcpy(void *dst, const void *src, size_t n);
void  *rev_memmove(void *dst, const void *src, size_t n);
char  *rev_strdup(const char *s);
int    rev_atoi(const char *s);
```

Comportements identiques à ceux de la libc. Les points sur lesquels les
premières versions échouent habituellement :

- **`rev_strcpy`** renvoie `dst`, et n'écrit rien au-delà de l'octet nul.
- **`rev_strcmp`** compare les octets **en non signé**. `"\xff"` est supérieur à
  `"a"`, pas inférieur. Seul le signe du retour est comparé à celui de la libc.
- **`rev_strchr(s, 0)`** renvoie un pointeur sur l'octet nul final, pas `NULL`.
  Et `c` est converti en `char` : `rev_strchr(s, 'a' + 256)` cherche bien `'a'`.
- **`rev_memset`** et **`rev_memcpy`** renvoient leur premier argument et ne
  touchent rien quand `n` vaut 0.
- **`rev_memmove`** est correcte quand les zones se chevauchent, dans les deux
  sens. C'est la seule chose qui la distingue de `rev_memcpy`, et le test la
  vérifie sur tous les décalages de -8 à +8.
- **`rev_strdup`** alloue, copie, et renvoie une zone modifiable et libérable.
  ASan signale la fuite si le test ne peut pas la libérer.
- **`rev_atoi`** ignore les blancs initiaux (`" \t\n\v\f\r"`), accepte un signe
  optionnel, s'arrête au premier caractère non numérique.

---

## Série D : représentation binaire

| Exercice | Fichier | Autorisé |
|---|---|---|
| ex00 | `solutions/m04/ex00/rev_putbits.c` | `write`, librev |
| ex01 | `solutions/m04/ex01/rev_swap_bytes.c` | aucun |
| ex02 | `solutions/m04/ex02/rev_popcount.c` | aucun |
| ex03 | `solutions/m04/ex03/rev_hexdump.c` | `write`, librev |

```c
void rev_putbits(unsigned int n);
```
Écrit exactement 32 caractères `0` ou `1`, poids fort en premier, sans
séparateur ni retour à la ligne.

```c
unsigned int rev_swap_bytes(unsigned int n);
```
Inverse l'ordre des quatre octets. `0x41424344` donne `0x44434241`. Le test
s'appuie sur l'involution : appliquée deux fois, la fonction rend son entrée.
La propriété est vérifiable sans connaître le résultat intermédiaire.

```c
int rev_popcount(unsigned int n);
```
Nombre de bits à 1. Comparé à `__builtin_popcount`.

```c
void rev_hexdump(const void *p, size_t n);
```
Format de `hexdump -C`, sans compression des lignes répétées ni ligne d'offset
final. Pour `n == 0`, aucune sortie.

Chaque ligne couvre 16 octets :

```
00000000  01 06 0b 10 15 1a 1f 24  29 2e 33 38 3d 42 47 4c  |...$).38=BGL|
```

- décalage sur 8 chiffres hexadécimaux, puis **deux** espaces ;
- 16 octets en `%02x` suivis d'un espace chacun, avec **un espace
  supplémentaire** après le huitième ;
- **deux** espaces avant le `|` : le premier est celui qui suit le seizième
  octet, le second est le séparateur ;
- 16 caractères entre barres verticales, les octets hors de `[0x20, 0x7e]`
  remplacés par un point ;
- retour à la ligne.

Sur une dernière ligne incomplète, chaque octet manquant occupe trois espaces
dans la zone hexadécimale, et la zone de caractères s'arrête aux octets présents.

La façon la plus simple de vérifier : comparer votre sortie à celle de
`hexdump -C` sur le même fichier.
