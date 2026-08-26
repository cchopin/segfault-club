# segfault-club

Apprendre le C en partant de zéro, en vérifiant chaque notion dans le code
machine qu'elle produit. Objectif final : lire un binaire.

**Le cours se lit ici : [cchopin.github.io/segfault-club](https://cchopin.github.io/segfault-club/)**

Ce dépôt contient les exercices du cours et le correcteur qui les note.

---

## Ce qu'il vous faut

Une machine **Linux x86-64** avec le compilateur et les outils binaires.
Serveur distant, machine virtuelle ou conteneur, peu importe.

```sh
sudo apt install build-essential binutils file
```

Sur macOS ou Windows, voyez [Sans machine Linux](#sans-machine-linux) plus bas.

## Démarrer

```sh
git clone https://github.com/cchopin/segfault-club
cd segfault-club
./moulinette/moulinette.sh
```

Tout s'affiche en `[--]`, c'est normal : vous n'avez encore rien rendu.

---

## Faire son premier exercice

Trois gestes, toujours les mêmes.

### 1. Lire le contrat

Le manifeste donne le prototype exact, ce que vous avez le droit d'appeler, et
où déposer votre fichier.

```sh
$ grep '^a00' moulinette/manifest.tsv
a00  A  rev_putchar  int rev_putchar(char c)  write  solutions/serie-a/ex00/rev_putchar.c  a00.c
```

À lire ainsi : écrire `int rev_putchar(char c)` dans
`solutions/serie-a/ex00/rev_putchar.c`, sans appeler autre chose que `write`.

Les cas limites de chaque fonction sont dans [`SPEC.md`](SPEC.md).

### 2. Écrire la fonction

Rien d'autre. Pas de `main` : le correcteur fournit le sien.

```c
#include <unistd.h>

int rev_putchar(char c)
{
    return (int)write(1, &c, 1);
}
```

### 3. Corriger

`-e` limite la correction à un seul exercice.

```sh
$ ./moulinette/moulinette.sh -e a00

  programmation
  serie A
    [OK]  a00        rev_putchar
```

Sans `-e`, tout est corrigé.

---

## Lire les verdicts

```
[OK]  a00   rev_putchar
[KO]  c00   rev_strlen      appel non autorise : strlen (autorise : -)
[KO]  c02   rev_strcmp      test : rev_strcmp("\xff", "a") a le signe -1, la libc 1
[KO]  a02   rev_putnbr      compilation : rev_putnbr.c:9:5: error: unused variable 'i'
[--]  e00   rev_substr      a rendre : solutions/serie-e/ex00/rev_substr.c
```

Six contrôles, dans cet ordre : le fichier existe, il compile sans le moindre
avertissement sous `-Wall -Wextra -Werror`, sa signature correspond au
contrat, il n'appelle rien d'interdit, aucune fonction ne dépasse 25 lignes
(simple avertissement), et le test unitaire passe sous ASan et UBSan.

Le quatrième surprend souvent. La liste des fonctions autorisées n'est pas
vérifiée en relisant votre code, mais en lisant les **symboles indéfinis du
fichier objet** :

```sh
$ nm -u rev_strlen.o
                 U strlen
```

Un symbole indéfini est un appel vers l'extérieur, et il n'y a pas moyen de le
dissimuler. C'est aussi, accessoirement, la première technique d'analyse que le
cours enseigne.

---

## Les exercices

**Programmation, 35 exercices.** Vous construisez `librev`, votre bibliothèque
personnelle, sur le modèle de *libft* à 42 ou *libmy* à Epitech.

| Série | Sujet | Identifiants |
|---|---|---|
| A | affichage sans `printf`, uniquement avec `write` | `a00` à `a03` |
| B | classification de caractères | `b00` à `b03` |
| C | chaînes et mémoire | `c00` à `c08` |
| D | représentation binaire | `d00` à `d03` |
| E | allocation et listes chaînées | `e00` à `e07` |
| F | XOR, base64, CRC-32 | `f00` à `f04` |
| G | le projet `rev_printf` | `g00` |

**Analyse, 5 exercices.** Le dépôt livre des crackmes compilés dans
`crackmes/`, dont les sources ne sont pas publiées. Vous rendez un mot de passe
trouvé, un générateur de clés, un binaire modifié d'un seul octet, ou un
fichier de données fabriqué. Le correcteur ne détient aucun corrigé : il soumet
votre réponse au binaire, qui répond lui-même.

**Prédiction, 6 exercices.** Vous écrivez ce que vous attendez avant de
compiler, et le correcteur laisse la chaîne d'outils trancher.

```sh
$ echo 12 > solutions/prediction/ex00/reponse.txt
$ ./moulinette/moulinette.sh -e pr00
    [OK]  pr00       Taille en octets de struct { char a; int b; char c; }
```

La bonne réponse n'est jamais affichée, seulement le verdict.

---

## Options utiles

```
-e, --exercice ID     ne corriger qu'un exercice (ex. c06), répétable
-f, --full            balayages exhaustifs au lieu d'échantillons (lent)
    --strict-norme    la limite de 25 lignes devient bloquante
    --no-color        sortie sans couleur
```

`./moulinette/moulinette.sh --help` donne la liste complète.

---

## Sans machine Linux

Avec Docker, depuis n'importe quel système :

```sh
docker run --rm -v "$PWD:/work" ghcr.io/cchopin/segfault-club-moulinette
```

Ou sur GitHub : cliquez sur **Use this template** pour obtenir votre propre
dépôt, écrivez vos solutions, poussez. Un workflow corrige à chaque envoi et
affiche le résultat sur le commit.

Le correcteur refuse de tourner ailleurs que sur Linux x86-64. C'est
volontaire : il lit des symboles ELF, et ailleurs il rendrait des verdicts
faux.

---

Pour reprendre, modifier ou étendre le dépôt, voir
[`MAINTENANCE.md`](MAINTENANCE.md).

Code sous [MIT](LICENSE), contenu pédagogique sous
[CC BY-SA 4.0](LICENSE-CONTENU.md).
