# Projet TP9 - LIFAPC : Graphe d'une image contenant une forme 2D

Cette application permet de donner une l'image distant à partir d'une image contenant une forme noire sur fond blanc et d'autres fonctionnalités.

## Fonctionnalités

- **Charger une image** : Permet de charger une image au format PGM à partir d'un chemin donné.
- **Sauvegarder une image** : Sauvegarde l'image actuelle dans un nouveau fichier.
- **Calculer une image distante** : Génère une image de distance à partir de la forme de départ.
- **Projeter un pixel sur une forme** : Effectue une projection d'un point donné sur une forme présente dans l'image.
- **Union de deux images** : Combine deux images, calcule leur union, et permet de projetter un pixel sur cette union.
- **Restaurer l'image d'origine** : Revient à l'image originale (inversée).
- **Charger une nouvelle image** : Permet de remplacer l'image actuelle par une autre.
- **Afficher l'image sur la console** : Permet d'avoir l'image distant en couleurs sur la console

Pour avoir l'image de distance en nuance grise vous devez ouvrir le fichier image 
dans un editeur d'image externe.

## Structure du projet

- Dossier src : Contient les fichiers sources et .
- Dossier obj : Contiennent les fichiers objets.
- Dossirt res : Exemple d'image fournie.
- FIchier Makefile
- tp9.out : Le fichier éxecutable

## Compilation et Exécution

1. **Compilation** :

Compilation à partir de la racine du projet :
   ```bash
   make
   ```

2. **Exécution** :

Exécution à partir de la racine du projet :
   ```bash
   ./tp9.out
   ```


## Exemples d'utilisation

Pour charger ou sauvegarder, il faut donner le chemin relatif ou physique du fichier.
Exemple : res/petitCarre.pgm

```txt
==================== MENU ====================
1. Sauvegarder l'image dans un fichier pgm
2. Construction de l'image distant d'une forme
3. Projection d'un pixel d'une image sur une forme
4. Union de deux formes et projection d'un pixel sur cette union
5. Remettre l'image d'origine (Inverse) 
6. Charger une autre image
7. Afficher l'image sur la console (couleur)
0. Fermer le programme
```

Exmple pour l'Union on fait 4 puis apres 1 pour sauvegarder ou 6 pour l'afficher.

## Auteurs

- **SAIBI** Mohamed
- **HAMIDOUNI** El-Kaim
