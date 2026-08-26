# Vos solutions

Un répertoire par exercice, un fichier par fonction. Les chemins attendus sont
donnés dans [`../SPEC.md`](../SPEC.md) et dans
[`../moulinette/manifest.tsv`](../moulinette/manifest.tsv).

```
solutions/
├── m01/ex00/rev_putchar.c
├── m01/ex01/rev_putstr.c
├── ...
└── m04/ex03/rev_hexdump.c
```

Cette arborescence paraît excessive pour des fonctions de dix lignes. Elle rend
le corpus consultable trois mois plus tard, quand le chapitre 5 demande de
désassembler tout ce qui précède — et c'est à ce moment-là qu'elle se justifie.

N'écrivez pas de `main` dans ces fichiers : la moulinette fournit le sien.
