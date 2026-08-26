# segfault-club

Apprendre le C en partant de zéro, en vérifiant chaque notion dans le code
machine qu'elle produit. Objectif final : lire un binaire.

**Le programme : [cchopin.github.io/segfault-club](https://cchopin.github.io/segfault-club/)**

7 chapitres, 33 leçons, environ trois mois à raison de trois séances par
semaine. Linux x86-64 uniquement — une seule architecture, un seul format de
binaire, un seul débogueur.

---

## Le principe

La plupart des cours de C enseignent le langage. Celui-ci enseigne le langage
**et** ce que le compilateur en fait, dans le même mouvement. Chaque notion est
suivie d'un aller-retour vers l'assembleur produit :

1. écrire une fonction courte, au prototype imposé ;
2. **prédire** par écrit ce que la machine va faire ;
3. exécuter le programme et son test ;
4. laisser un `diff` trancher.

La quatrième étape est la raison d'être du dépôt. Une question sans moyen de
vérification laisse une croyance fausse en place, et on ne le saura jamais. Ici,
chaque exercice indique la commande, le test ou l'avertissement du compilateur
qui donne la réponse.

## librev

Comme *libft* à 42 ou *libmy* à Epitech, le programme construit une
bibliothèque personnelle, fonction par fonction : 21 fonctions, du `putchar`
écrit sur `write` jusqu'au vidage hexadécimal.

La différence tient à ce qu'on en fait. **Chaque fonction est ensuite mise en
regard de son équivalent libc dans le désassembleur.** À l'arrivée, une
trentaine de fonctions standard sont reconnaissables à leur forme compilée —
c'est exactement la compétence qui permet de s'orienter dans un binaire
dépouillé, où plus aucun nom ne subsiste.

Les contrats sont dans [`SPEC.md`](SPEC.md).

---

## La moulinette

Six contrôles par exercice :

| Contrôle | Ce qu'il vérifie |
|---|---|
| `existe` | le fichier attendu est présent |
| `compile` | `-Wall -Wextra -Werror` ne produit ni erreur ni avertissement |
| `proto` | la signature correspond exactement au contrat |
| `symboles` | aucun appel externe non autorisé |
| `norme` | aucune fonction ne dépasse 25 lignes (indicatif) |
| `test` | le test unitaire passe, sous ASan et UBSan |

Le contrôle `symboles` mérite un mot. La contrainte « fonctions autorisées »,
héritée des piscines de 42, se vérifie ici en lisant les **symboles indéfinis
du fichier objet** :

```sh
nm -u rev_strlen.o
```

Un symbole indéfini est un appel vers l'extérieur. Si la série n'autorise que
`write` et que `strlen` apparaît, la contrainte est violée — et le constat est
mécanique, pas déclaratif. Autrement dit, **la moulinette applique la règle en
analysant le binaire produit**, ce qui est précisément la compétence que le
programme enseigne. L'outil de correction est lui-même un exercice.

### Trois façons de la lancer

**Sur une machine Linux x86-64**

```sh
git clone https://github.com/cchopin/segfault-club
cd segfault-club
./moulinette/moulinette.sh
```

Ailleurs, elle refuse de s'exécuter plutôt que de rendre des verdicts faux : un
mauvais rouge décourage plus qu'une absence de verdict.

**Avec Docker, depuis n'importe quel système**

```sh
docker run --rm -v "$PWD:/work" ghcr.io/cchopin/segfault-club-moulinette
```

**Sur GitHub, à chaque push**

Cliquez sur **Use this template** pour obtenir votre propre dépôt, écrivez vos
solutions dans `solutions/`, poussez. Le workflow lance la moulinette et affiche
une coche verte ou une croix rouge sur le commit.

### Options

```
-s, --solutions DIR   répertoire des solutions (défaut : ./solutions)
-e, --exercice ID     ne corriger qu'un exercice (ex. m02-ex06), répétable
-f, --full            balayages exhaustifs au lieu d'échantillons (lent)
    --strict-norme    la norme devient bloquante
    --exiger-tout     un exercice non rendu compte comme un échec
    --no-color        sortie sans couleur
```

Par défaut, les tests balayables échantillonnent leur domaine. `--full` les
passe en exhaustif : les 4 294 967 296 valeurs d'un `unsigned int` pour
`rev_popcount`, ce qui prend plusieurs minutes mais ne laisse aucun cas de côté.

### Auto-test

Une moulinette qui dit toujours « OK » est pire qu'aucune moulinette.
`./moulinette/selftest.sh` lui soumet cinq fautes délibérées — avertissement de
compilation, prototype non conforme, appel interdit, test qui échoue, exercice
non rendu — et échoue si l'une d'elles passe. Le workflow le lance avant chaque
correction.

---

## Structure

```
docs/                  le programme, publié par GitHub Pages
include/librev.h       les 21 prototypes — le contrat
SPEC.md                les contrats détaillés, cas limites compris
solutions/             vos fichiers
moulinette/
  moulinette.sh        le correcteur
  manifest.tsv         un exercice par ligne : prototype, appels autorisés, test
  tests/               un test unitaire par fonction
  selftest/            fautes délibérées, pour vérifier le correcteur
  lib/norme.awk        compteur de lignes par fonction
Dockerfile             image de correction reproductible
```

Le manifeste est le contrat central : ajouter un exercice, c'est ajouter une
ligne et un fichier de test.

## Mise en service

Deux réglages, une fois pour toutes, dans les paramètres du dépôt :

- **Settings → Pages → Source : GitHub Actions**, pour publier `docs/`.
- **Settings → General → Template repository**, pour que d'autres puissent
  partir de ce squelette.

## Licences

Le code — moulinette, tests, configuration — est sous [MIT](LICENSE).
Le contenu pédagogique — `docs/`, `SPEC.md`, les énoncés — est sous
[CC BY-SA 4.0](LICENSE-CONTENU.md).

## Références

Le programme s'appuie sur des ressources extérieures, toutes gratuites :
[pwn.college](https://pwn.college),
*Reverse Engineering for Beginners* de Dennis Yurichev,
[Compiler Explorer](https://godbolt.org),
[picoCTF](https://picoctf.org),
[crackmes.one](https://crackmes.one) et
[microcorruption](https://microcorruption.com).
