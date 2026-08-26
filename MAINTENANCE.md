# Maintenance

Ce fichier s'adresse à qui reprend ou étend le dépôt. Pour l'utiliser comme
apprenant, le [README](README.md) suffit.

## Structure

```
docs/                     le cours, publié par GitHub Pages
include/librev.h          les 35 prototypes, c'est-à-dire le contrat
SPEC.md                   les contrats détaillés, cas limites compris
crackmes/                 les binaires à analyser
solutions/                les fichiers rendus par l'apprenant
moulinette/
  moulinette.sh             le correcteur
  manifest.tsv              programmation : prototype, appels autorisés, test
  manifest-analyse.tsv      analyse : binaire, mode de vérification
  manifest-prediction.tsv   prédiction : question, script de vérité
  tests/                    un test unitaire par fonction
  prediction/               fixtures et scripts qui calculent la vérité
  selftest/                 fautes délibérées, pour vérifier le correcteur
  lib/norme.awk             compteur de lignes par fonction
Dockerfile                image de correction reproductible
```

Les trois manifestes sont le contrat central. Ajouter un exercice se résume à
ajouter une ligne et un fichier de test.

## Ajouter un exercice de programmation

1. Déclarer le prototype dans `include/librev.h`.
2. Ajouter une ligne à `moulinette/manifest.tsv`, colonnes séparées par des
   tabulations : `id`, `serie`, `fonction`, `prototype`, `autorise`, `source`,
   `test`. Dans `autorise`, `-` signifie aucun appel externe, et `librev`
   autorise les autres fonctions `rev_*`.
3. Écrire le test dans `moulinette/tests/<id>.c`. Il inclut `librev.h`,
   `verdict.h`, et `capture.h` s'il doit lire la sortie standard. Il renvoie 0
   s'il passe, et décrit l'écart sur la sortie d'erreur via la macro `ECHEC`.
4. Créer le répertoire vide correspondant sous `solutions/`.
5. Documenter les cas limites dans `SPEC.md`.

Un test dont le domaine tient dans une boucle doit l'énumérer plutôt que
d'échantillonner. Quand c'est trop long, échantillonner par défaut et passer en
exhaustif sous `mouli_full()`, comme le font `d02` et `c00`.

## Ajouter un exercice d'analyse

Les sources des crackmes ne sont **pas** dans ce dépôt : les publier viderait
l'exercice de son sens. Elles sont conservées à part, et seuls les binaires
compilés sont versionnés.

Un crackme affiche `acces autorise` et renvoie 0 en cas de succès, autre chose
sinon. C'est tout le protocole. Compilez-le en x86-64, puis `strip`.

Quatre modes de vérification, déclarés dans `manifest-analyse.tsv` :

| Mode | À rendre | Vérification |
|---|---|---|
| `reponse` | un fichier texte | la première ligne est passée en argument au binaire |
| `keygen` | un `.c` | compilé, lancé `param` fois avec un index, chaque clé soumise |
| `patch` | un binaire | même taille, au plus `param` octets modifiés, trois saisies acceptées |
| `fichier` | des données | le chemin est passé en argument au binaire |

## Ajouter un exercice de prédiction

Ajouter une ligne à `manifest-prediction.tsv`, une fixture dans
`moulinette/prediction/fixtures/`, et un script `moulinette/prediction/<id>.sh`
qui **calcule** la bonne réponse depuis la chaîne d'outils et l'affiche sur une
ligne. Ne jamais coder la réponse en dur : elle doit rester vraie si la version
de gcc change.

La comparaison ignore la casse et les espaces superflus. Le correcteur
n'affiche jamais la valeur attendue, seulement le verdict.

## Vérifier le correcteur

```sh
./moulinette/selftest.sh
```

Huit fautes délibérées, une par classe de contrôle, couvrant les trois familles
d'exercices. Une moulinette qui dit toujours « OK » est pire qu'aucune
moulinette. Le workflow lance l'auto-test avant chaque correction.

## Publication

Trois workflows, dans `.github/workflows/` :

- `moulinette.yml` corrige à chaque envoi et à chaque pull request. Le
  déclencheur est `pull_request` et non `pull_request_target` : le code soumis
  par un tiers est compilé et exécuté, il ne doit jamais avoir accès aux
  secrets du dépôt.
- `pages.yml` publie `docs/` sur GitHub Pages.
- `image.yml` construit et pousse l'image de correction sur GHCR.

Deux réglages, une fois pour toutes, dans les paramètres du dépôt :

- **Settings → Pages → Source : GitHub Actions**, sans quoi `pages.yml` échoue.
- **Settings → General → Template repository**, pour que le bouton
  « Use this template » apparaisse.

## Le cours

`docs/index.html` est la **source de vérité** du cours. La page est autonome :
squelette HTML complet, réinitialisation CSS, aucune dépendance en dehors de
Google Fonts. Le menu latéral et l'affichage d'un chapitre à la fois sont
gérés par le script en fin de fichier, à partir des attributs `data-title` et
`data-nn` de chaque `section.chapter`.

La progression de l'apprenant est conservée dans le `localStorage` de son
navigateur, sous la clé `c-desass-progress-v1`.

## Conventions

- Pas de tiret long dans le contenu du dépôt, y compris les messages de
  commit : deux-points quand il introduit une explication, virgule quand il
  marque une incise.
- Le correcteur refuse de s'exécuter ailleurs que sur Linux x86-64. Ne pas
  assouplir ce garde-fou : il lit des symboles ELF, et rendrait des verdicts
  faux sur un autre format.
