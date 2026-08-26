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
| ex00 | `solutions/serie-a/ex00/rev_putchar.c` | `write` |
| ex01 | `solutions/serie-a/ex01/rev_putstr.c` | `write`, librev |
| ex02 | `solutions/serie-a/ex02/rev_putnbr.c` | `write`, librev |
| ex03 | `solutions/serie-a/ex03/rev_puthex.c` | `write`, librev |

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
| ex00 | `solutions/serie-b/ex00/rev_isdigit.c` | aucun |
| ex01 | `solutions/serie-b/ex01/rev_isalpha.c` | aucun |
| ex02 | `solutions/serie-b/ex02/rev_toupper.c` | aucun |
| ex03 | `solutions/serie-b/ex03/rev_abs.c` | aucun |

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
| ex00 | `solutions/serie-c/ex00/rev_strlen.c` | aucun |
| ex01 | `solutions/serie-c/ex01/rev_strcpy.c` | aucun |
| ex02 | `solutions/serie-c/ex02/rev_strcmp.c` | aucun |
| ex03 | `solutions/serie-c/ex03/rev_strchr.c` | aucun |
| ex04 | `solutions/serie-c/ex04/rev_memset.c` | aucun |
| ex05 | `solutions/serie-c/ex05/rev_memcpy.c` | aucun |
| ex06 | `solutions/serie-c/ex06/rev_memmove.c` | aucun |
| ex07 | `solutions/serie-c/ex07/rev_strdup.c` | `malloc`, librev |
| ex08 | `solutions/serie-c/ex08/rev_atoi.c` | aucun |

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
| ex00 | `solutions/serie-d/ex00/rev_putbits.c` | `write`, librev |
| ex01 | `solutions/serie-d/ex01/rev_swap_bytes.c` | aucun |
| ex02 | `solutions/serie-d/ex02/rev_popcount.c` | aucun |
| ex03 | `solutions/serie-d/ex03/rev_hexdump.c` | `write`, librev |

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

---

## Série E : allocation et structures chaînées

| Exercice | Fichier | Autorisé |
|---|---|---|
| e00 | `solutions/serie-e/ex00/rev_substr.c` | `malloc`, librev |
| e01 | `solutions/serie-e/ex01/rev_strjoin.c` | `malloc`, librev |
| e02 | `solutions/serie-e/ex02/rev_split.c` | `malloc`, `free`, librev |
| e03 | `solutions/serie-e/ex03/rev_lstnew.c` | `malloc` |
| e04 | `solutions/serie-e/ex04/rev_lstadd_back.c` | aucun |
| e05 | `solutions/serie-e/ex05/rev_lstsize.c` | aucun |
| e06 | `solutions/serie-e/ex06/rev_lstclear.c` | `free`, librev |
| e07 | `solutions/serie-e/ex07/rev_lstmap.c` | `malloc`, `free`, librev |

```c
typedef struct s_liste {
    void            *contenu;
    struct s_liste  *suivant;
}   t_liste;

char    *rev_substr(const char *s, unsigned int debut, size_t len);
char    *rev_strjoin(const char *a, const char *b);
char   **rev_split(const char *s, char sep);
t_liste *rev_lstnew(void *contenu);
void     rev_lstadd_back(t_liste **liste, t_liste *nouveau);
int      rev_lstsize(t_liste *liste);
void     rev_lstclear(t_liste **liste, void (*liberer)(void *));
t_liste *rev_lstmap(t_liste *liste, void *(*f)(void *), void (*liberer)(void *));
```

- **`rev_substr`** copie au plus `len` octets à partir de `debut`. Si `debut`
  dépasse la fin, elle renvoie une chaîne vide, pas `NULL`.
- **`rev_split`** renvoie un tableau terminé par `NULL`, sans jeton vide : les
  séparateurs consécutifs, en tête ou en fin, ne produisent rien. Pour une
  chaîne vide, un tableau qui ne contient que le `NULL`.
- **`rev_lstnew`** range le pointeur tel quel, sans copier le contenu, et met
  `suivant` à `NULL`.
- **`rev_lstadd_back`** ne fait rien si le maillon fourni est `NULL`.
- **`rev_lstclear`** applique `liberer` à chaque contenu, libère les maillons,
  et remet le pointeur de tête à `NULL`. ASan vérifie qu'il ne reste rien.
- **`rev_lstmap`** construit une liste neuve sans toucher à la source. Si une
  allocation échoue en cours de route, elle libère ce qu'elle a déjà construit
  et renvoie `NULL`.

---

## Série F : outillage d'analyste

| Exercice | Fichier | Autorisé |
|---|---|---|
| f00 | `solutions/serie-f/ex00/rev_xor_buf.c` | aucun |
| f01 | `solutions/serie-f/ex01/rev_rotn.c` | librev |
| f02 | `solutions/serie-f/ex02/rev_base64_encode.c` | aucun |
| f03 | `solutions/serie-f/ex03/rev_base64_decode.c` | aucun |
| f04 | `solutions/serie-f/ex04/rev_crc32.c` | aucun |

```c
void         rev_xor_buf(void *buf, size_t n, const void *cle, size_t taille_cle);
void         rev_rotn(char *s, int n);
size_t       rev_base64_encode(const void *src, size_t n, char *dst, size_t max);
size_t       rev_base64_decode(const char *src, void *dst, size_t max);
unsigned int rev_crc32(const void *buf, size_t n);
```

- **`rev_xor_buf`** applique la clé en la répétant cycliquement, sur place. Une
  clé de taille nulle ne fait rien.
- **`rev_rotn`** décale les lettres seulement, casse conservée, le reste
  intact. `n` peut être négatif ou dépasser 26.
- **`rev_base64_encode`** produit du base64 standard avec remplissage, termine
  par un octet nul, et renvoie la longueur écrite sans compter ce nul. Si `max`
  ne suffit pas, elle renvoie 0 sans rien écrire.
- **`rev_base64_decode`** renvoie le nombre d'octets écrits, et 0 si l'entrée
  est invalide : longueur non multiple de quatre, caractère hors alphabet, ou
  remplissage mal placé.
- **`rev_crc32`** est le CRC-32 dit IEEE, celui de zlib, gzip et PNG :
  polynôme réfléchi `0xEDB88320`, initialisation et xor final à `0xFFFFFFFF`.
  Repère : `crc32("123456789") == 0xCBF43926`.

---

## Série G : le projet rev_printf

| Exercice | Fichier | Autorisé |
|---|---|---|
| g00 | `solutions/serie-g/ex00/rev_printf.c` | `write`, `malloc`, `free`, librev |

```c
int rev_printf(const char *format, ...);
```

Gère `%c`, `%s`, `%d`, `%i`, `%u`, `%x`, `%X` et `%%`, et rien d'autre : ni
drapeau, ni largeur, ni précision. `%s` avec `NULL` affiche `(null)`, comme la
glibc. La valeur de retour est le nombre de caractères écrits.

Les arguments variables passent par `stdarg.h` : `va_list`, `va_start`,
`va_arg`, `va_end`. Ce sont des macros du compilateur, elles ne comptent pas
comme des appels externes.

Le test confronte chaque conversion à la vraie `printf`, sortie **et** valeur
de retour comprises, sur les valeurs limites `INT_MIN`, `INT_MAX` et
`UINT_MAX`.

---

## Analyse : an00 à an04

Ces exercices ne se rendent pas en C. Le dépôt livre des crackmes compilés,
dont les sources ne sont volontairement pas publiées. La moulinette ne détient
aucun corrigé : **c'est le binaire qui accepte ou refuse ce que vous
proposez**.

| Exercice | Binaire | À rendre | Ce qui est vérifié |
|---|---|---|---|
| an00 | `crackmes/cm00` | `solutions/analyse/ex00/reponse.txt` | le crackme accepte le mot de passe écrit sur la première ligne |
| an01 | `crackmes/cm01` | `solutions/analyse/ex01/reponse.txt` | idem, protection par XOR |
| an02 | `crackmes/cm02` | `solutions/analyse/ex02/keygen.c` | 200 clés générées, toutes acceptées, au moins 50 distinctes |
| an03 | `crackmes/cm03` | `solutions/analyse/ex03/patch` | taille inchangée, **un seul octet** modifié, trois saisies au hasard acceptées |
| an04 | `crackmes/cm04` | `solutions/analyse/ex04/entete.bin` | le crackme accepte le fichier fabriqué |

Le générateur de clés reçoit un index en argument et affiche un mot de passe
valide sur sa sortie standard. L'exigence de clés distinctes est là pour
distinguer « j'ai trouvé une clé » de « j'ai compris l'équation ».

---

## Prédiction : pr00 à pr05

Écrivez ce que vous attendez **avant** de compiler. La moulinette dérive la
vérité de la chaîne d'outils elle-même, et ne l'affiche jamais : elle dit
seulement si votre réponse est juste.

| Exercice | Question | À rendre |
|---|---|---|
| pr00 | Taille de `struct { char a; int b; char c; }` | `solutions/prediction/ex00/reponse.txt` |
| pr01 | Nombre d'instructions `call` restant en `-O2` dans `p01.c` | `solutions/prediction/ex01/reponse.txt` |
| pr02 | Registre 32 bits portant le troisième argument entier | `solutions/prediction/ex02/reponse.txt` |
| pr03 | Valeur de `-8 >> 1` sur un `int` | `solutions/prediction/ex03/reponse.txt` |
| pr04 | Les quatre octets de `0x41424344` en mémoire | `solutions/prediction/ex04/reponse.txt` |
| pr05 | La boucle somme 1 à 100 subsiste-t-elle en `-O2` ? | `solutions/prediction/ex05/reponse.txt` |

Une réponse tient sur une ligne. La comparaison ignore la casse et les espaces
superflus. Les fichiers source examinés sont dans
`moulinette/prediction/fixtures/`, et le script qui calcule la vérité est à
côté : rien n'est caché, mais le lire avant d'avoir prédit vous prive de
l'exercice.
