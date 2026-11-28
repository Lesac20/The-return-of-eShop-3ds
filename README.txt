# The Return of eShop - prototype 0.2

## Contenu
- `source/main.c` : interface double ecran, navigation a la croix directionnelle et selection tactile.
- `data/catalog.json` : structure vide de catalogue pour les prochaines versions.

## Installation dans le depot GitHub
1. Remplacer `source/main.c` par celui de cette archive.
2. Ajouter `data/catalog.json` a la racine du depot.
3. Conserver le `Makefile` et `.github/workflows/build.yml` qui ont deja produit un build reussi.

## Commandes sur la 3DS
- Haut/Bas : changer de rubrique.
- A : afficher/masquer le panneau d'information.
- B : fermer le panneau d'information.
- Toucher une rubrique sur l'ecran inferieur : la selectionner.
- START : quitter.

## Limites de cette version
C'est une interface prototype. Elle n'interroge pas encore de serveur, ne charge pas de jaquettes et ne telecharge aucun jeu.
Le catalogue pourra ensuite afficher des metadonnees et des liens vers des sources autorisees.
