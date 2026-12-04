# C
C project template with codespace container to start coding.
# Brasier : le jeu de la vie n'est pas amusant

Projet de groupe, remise le vendredi 27 novembre 2026.

**Auteurs :** Maéva Gendreau Charline Brayer Clémence Pereira Noah Bouthelja

## 1. Présentation

*Brasier* est un jeu **solitaire en tour par tour** basé sur le jeu de la vie de John Conway.

Vous êtes **pompier**. Un feu se propage dans une forêt selon les règles de Conway, et trois maisons sont en danger. À chaque tour, vous agissez pour contenir le feu, puis la grille évolue d'une itération.

Le thème s'accorde avec les règles de Conway :

| Règle de Conway | Interprétation « feu » |
|---|---|
| Naissance (cellule morte avec exactement 3 voisines vivantes) | Le feu se propage |
| Survie (2 ou 3 voisines vivantes) | La flamme continue de brûler |
| Mort par isolement (moins de 2 voisines) | La flamme s'éteint faute de chaleur |
| Mort par surpopulation (plus de 3 voisines) | Le combustible est épuisé |

## 2. Choix de la grille

- **Dimensions :** 15 lignes × 30 colonnes (constantes `NB_LIGNES` et `NB_COLONNES` dans le code).
- **Grille non torique :** les bords ne sont pas reliés entre eux. Une forêt a des limites, et un feu qui atteint le bord ne réapparaît pas de l'autre côté. Les cases situées hors de la grille sont considérées comme **mortes** lors du calcul des voisines.
- **Voisinage :** les 8 cases autour d'une case (horizontales, verticales et diagonales).

### États d'une case

| Valeur | Symbole | Signification |
|---|---|---|
| 0 | `.` | Case vide (morte) |
| 1 | `*` | Flamme (cellule vivante) |
| 2 | `#` | Coupe-feu |
| 3 | `M` | Maison intacte |
| 4 | `X` | Maison brûlée |

Seule la **flamme** est une cellule vivante au sens de Conway. Toutes les autres cases sont mortes pour le calcul des voisines.

## 3. Règles du jeu

### Mise en place

- La grille contient une configuration initiale de flammes, fixée dans le code : [À COMPLÉTER : décrire le motif de départ].
- **3 maisons** sont placées sur la grille.
- Le joueur dispose de **2 Canadairs** pour toute la partie.

### Déroulement d'un tour

1. **Phase du joueur :** il dispose de **2 points d'action (PA)** à répartir librement parmi les actions ci-dessous. Il peut dépenser moins de 2 PA ou répéter une même action.
2. **Phase d'évolution :** la grille évolue d'**une itération** de Conway (règles de la section 4).
3. **Vérification :** on teste les conditions de victoire et de défaite.

### Actions possibles

| Action | Coût | Effet |
|---|---|---|
| **Éteindre** | 1 PA | Une flamme choisie est éteinte (la case devient vide). |
| **Coupe-feu** | 1 PA | Une case **vide** devient un coupe-feu : aucune flamme ne pourra y naître. |
| **Canadair** | 2 PA | Toutes les flammes du carré 3×3 centré sur la case choisie sont éteintes. Utilisable **2 fois par partie**. |

Une action est refusée si elle est invalide (case hors grille, case non éligible, PA insuffisants, plus de Canadair). Le joueur doit alors en choisir une autre, sans perdre de PA.

### Conditions de fin de partie

- **Victoire :** il n'y a plus aucune flamme sur la grille.
- **Défaite :** 2 maisons sur 3 ont brûlé, **ou** la limite de 30 tours est atteinte alors que le feu n'est pas éteint.

### Score

Le score est le **nombre de tours** nécessaires pour éteindre le feu : moins il y en a, meilleure est la partie. Il n'est affiché qu'en cas de victoire.

## 4. Respect des règles de Conway

Sans intervention du joueur, l'évolution de la grille suit **exactement** les règles de Conway. À chaque itération, toutes les cellules sont mises à jour **simultanément** :

1. **Naissance :** une case morte entourée d'exactement 3 flammes devient une flamme.
2. **Mort :** une flamme qui n'a pas 2 ou 3 voisines en feu s'éteint.
3. **Survie :** une flamme avec 2 ou 3 voisines en feu reste en feu.

### Règles spéciales (ajoutées à Conway)

- **Coupe-feu :** c'est une case morte où la naissance est impossible, même avec 3 voisines en feu. Elle ne compte pas comme une flamme dans le voisinage.
- **Maison :** c'est une case morte. Si les conditions de naissance sont réunies sur une maison, celle-ci **brûle** : elle devient une maison brûlée (`X`). Une maison brûlée est définitive, ne redevient jamais une flamme et ne compte pas comme une flamme dans le voisinage.
- **Actions du joueur :** elles modifient la grille **avant** l'itération de Conway, jamais pendant.

## 5. Lancer le jeu

```bash
gcc program.c -o brasier
./brasier
```

**Saisie :** à chaque tour, le programme affiche la grille et le menu des actions. Le joueur tape le **numéro de l'action** puis valide avec Entrée :

| Numéro | Action |
|---|---|
| 1 | Éteindre une flamme (1 PA) |
| 2 | Poser un coupe-feu (1 PA) |
| 3 | Lancer un Canadair (2 PA) |
| 4 | Terminer le tour |

Pour les actions 1, 2 et 3, le programme demande ensuite la **ligne** puis la **colonne** de la case visée. Les lignes (1 à 15) et les colonnes (1 à 30) sont numérotées **à partir de 1**, comme sur l'affichage de la grille. Une saisie invalide (lettre, nombre hors limites) est refusée et redemandée, et une action impossible est refusée sans faire perdre de points d'action.
## 6. Organisation du dépôt

| Fichier / dossier | Contenu |
|---|---|
| `program.c` | Code source du jeu |
| `README.md` | Ce document : règles du jeu et choix de conception |
| `LLM.md` | Modèles utilisés, prompts clés et documents de contexte fournis |
| `flows/` | Logigrammes Flow-C des fonctions qui contiennent de la logique de jeu |

### Structure du code

La logique du jeu est séparée des entrées/sorties :

- **Logique :** initialisation de la grille, comptage des voisines, itération de Conway, actions du joueur, conditions de fin.
- **Affichage :** affichage de la grille, du menu et du résultat.
- **Saisie :** lecture de l'action et des coordonnées.

Le code respecte les contraintes du cours : pas de `struct`, pas de pointeurs, un seul fichier, aucune librairie externe, et aucune constante « en dur » (tout est défini en début de fichier).

## 7. Pistes d'amélioration

- Mode **2 joueurs** : un pyromane qui pose des flammes face à un pompier.
- Génération aléatoire de la configuration initiale.