
/*
 * Brasier : le jeu de la vie n'est pas amusant
 * Jeu solitaire en tour par tour base sur le jeu de la vie de Conway.
 * Le joueur est pompier et doit eteindre un feu avant que 2 maisons ne brulent.
 */

#include <stdio.h>
#include <stdlib.h>

/* ------------------------------------------------------------------ */
/* Constantes                                                          */
/* ------------------------------------------------------------------ */

/* Grille */
#define NB_LIGNES 15
#define NB_COLONNES 30

/* Etats d'une case */
#define VIDE 0
#define FLAMME 1
#define COUPE_FEU 2
#define MAISON 3
#define MAISON_BRULEE 4

/* Symboles d'affichage */
#define SYMBOLE_VIDE '.'
#define SYMBOLE_FLAMME '*'
#define SYMBOLE_COUPE_FEU '#'
#define SYMBOLE_MAISON 'M'
#define SYMBOLE_MAISON_BRULEE 'X'

/* Regles de Conway */
#define RAYON_VOISINAGE 1
#define VOISINES_NAISSANCE 3
#define VOISINES_SURVIE_MIN 2
#define VOISINES_SURVIE_MAX 3

/* Regles du jeu */
#define PA_PAR_TOUR 2
#define COUT_ETEINDRE 1
#define COUT_COUPE_FEU 1
#define COUT_CANADAIR 2
#define NB_CANADAIRS 2
#define RAYON_CANADAIR 1
#define TOURS_MAX 30
#define MAISONS_BRULEES_DEFAITE 2

/* Affichage des numeros de colonnes sur deux lignes (dizaines, unites) */
#define BASE_DECIMALE 10

/* Actions du menu */
#define ACTION_ETEINDRE 1
#define ACTION_COUPE_FEU 2
#define ACTION_CANADAIR 3
#define ACTION_PASSER 4

/* Etat de la partie */
#define EN_COURS 0
#define VICTOIRE 1
#define DEFAITE 2

/* Configuration de depart : un foyer de 12 flammes et 3 maisons a l'ouest */
#define NB_FLAMMES_DEPART 12
#define NB_MAISONS 3
const int FLAMMES_DEPART[NB_FLAMMES_DEPART][2] = {
    {4, 14}, {4, 15}, {4, 16}, {5, 13}, {5, 14}, {5, 16},
    {5, 17}, {6, 13}, {6, 16}, {6, 17}, {7, 14}, {7, 15}
};
const int MAISONS_DEPART[NB_MAISONS][2] = {
    {5, 8}, {2, 10}, {9, 12}
};

/* Messages */
#define MSG_PA_INSUFFISANTS "Pas assez de points d'action pour cette action."
#define MSG_PLUS_CANADAIR "Vous n'avez plus de Canadair."
#define MSG_ACTION_INVALIDE "Action impossible sur cette case, choisissez-en une autre."
#define MSG_SAISIE_INVALIDE "Saisie invalide, recommencez."

/* ------------------------------------------------------------------ */
/* Logique du jeu                                                      */
/* ------------------------------------------------------------------ */

/* Remplit la grille : forêt vide, flammes de depart et maisons. */
void initialiser_grille(int grille[NB_LIGNES][NB_COLONNES])
{
    int l, c, i;

    for (l = 0; l < NB_LIGNES; l++) {
        for (c = 0; c < NB_COLONNES; c++) {
            grille[l][c] = VIDE;
        }
    }
    for (i = 0; i < NB_FLAMMES_DEPART; i++) {
        grille[FLAMMES_DEPART[i][0]][FLAMMES_DEPART[i][1]] = FLAMME;
    }
    for (i = 0; i < NB_MAISONS; i++) {
        grille[MAISONS_DEPART[i][0]][MAISONS_DEPART[i][1]] = MAISON;
    }
}

/* Retourne 1 si (l, c) est dans la grille, 0 sinon. */
int est_dans_grille(int l, int c)
{
    return l >= 0 && l < NB_LIGNES && c >= 0 && c < NB_COLONNES;
}

/* Compte les flammes parmi les 8 voisines de (l, c). Hors grille = mort. */
int compter_voisines(int grille[NB_LIGNES][NB_COLONNES], int l, int c)
{
    int dl, dc;
    int total = 0;

    for (dl = -RAYON_VOISINAGE; dl <= RAYON_VOISINAGE; dl++) {
        for (dc = -RAYON_VOISINAGE; dc <= RAYON_VOISINAGE; dc++) {
            if (!(dl == 0 && dc == 0) && est_dans_grille(l + dl, c + dc)) {
                if (grille[l + dl][c + dc] == FLAMME) {
                    total++;
                }
            }
        }
    }
    return total;
}

/* Calcule le nouvel etat d'une case selon son etat et son nombre de voisines. */
int nouvel_etat(int etat, int voisines)
{
    if (etat == FLAMME) {
        if (voisines >= VOISINES_SURVIE_MIN && voisines <= VOISINES_SURVIE_MAX) {
            return FLAMME;
        }
        return VIDE;
    }
    if (etat == VIDE && voisines == VOISINES_NAISSANCE) {
        return FLAMME;
    }
    if (etat == MAISON && voisines == VOISINES_NAISSANCE) {
        return MAISON_BRULEE;
    }
    return etat; /* coupe-feu, maison brulee, ou aucun changement */
}

/* Fait evoluer toute la grille d'une iteration de Conway (mise a jour simultanee). */
void iteration_conway(int grille[NB_LIGNES][NB_COLONNES])
{
    int suivante[NB_LIGNES][NB_COLONNES];
    int l, c;

    for (l = 0; l < NB_LIGNES; l++) {
        for (c = 0; c < NB_COLONNES; c++) {
            suivante[l][c] = nouvel_etat(grille[l][c], compter_voisines(grille, l, c));
        }
    }
    for (l = 0; l < NB_LIGNES; l++) {
        for (c = 0; c < NB_COLONNES; c++) {
            grille[l][c] = suivante[l][c];
        }
    }
}

/* Eteint une flamme. Retourne 1 si l'action a reussi, 0 sinon. */
int eteindre_case(int grille[NB_LIGNES][NB_COLONNES], int l, int c)
{
    if (est_dans_grille(l, c) && grille[l][c] == FLAMME) {
        grille[l][c] = VIDE;
        return 1;
    }
    return 0;
}

/* Pose un coupe-feu sur une case vide. Retourne 1 si reussi, 0 sinon. */
int poser_coupe_feu(int grille[NB_LIGNES][NB_COLONNES], int l, int c)
{
    if (est_dans_grille(l, c) && grille[l][c] == VIDE) {
        grille[l][c] = COUPE_FEU;
        return 1;
    }
    return 0;
}

/* Eteint toutes les flammes du carre centre sur (l, c). Retourne 1 si reussi, 0 sinon. */
int lancer_canadair(int grille[NB_LIGNES][NB_COLONNES], int l, int c)
{
    int dl, dc;

    if (!est_dans_grille(l, c)) {
        return 0;
    }
    for (dl = -RAYON_CANADAIR; dl <= RAYON_CANADAIR; dl++) {
        for (dc = -RAYON_CANADAIR; dc <= RAYON_CANADAIR; dc++) {
            if (est_dans_grille(l + dl, c + dc) && grille[l + dl][c + dc] == FLAMME) {
                grille[l + dl][c + dc] = VIDE;
            }
        }
    }
    return 1;
}

/* Retourne le cout en PA d'une action. */
int cout_action(int action)
{
    if (action == ACTION_ETEINDRE) {
        return COUT_ETEINDRE;
    }
    if (action == ACTION_COUPE_FEU) {
        return COUT_COUPE_FEU;
    }
    return COUT_CANADAIR;
}

/* Applique l'action choisie sur (l, c). Retourne 1 si reussi, 0 sinon. */
int appliquer_action(int grille[NB_LIGNES][NB_COLONNES], int action, int l, int c)
{
    if (action == ACTION_ETEINDRE) {
        return eteindre_case(grille, l, c);
    }
    if (action == ACTION_COUPE_FEU) {
        return poser_coupe_feu(grille, l, c);
    }
    return lancer_canadair(grille, l, c);
}

/* Compte le nombre de cases ayant un etat donne. */
int compter_cases(int grille[NB_LIGNES][NB_COLONNES], int etat)
{
    int l, c;
    int total = 0;

    for (l = 0; l < NB_LIGNES; l++) {
        for (c = 0; c < NB_COLONNES; c++) {
            if (grille[l][c] == etat) {
                total++;
            }
        }
    }
    return total;
}

/* Retourne EN_COURS, VICTOIRE ou DEFAITE. "tour" = nombre de tours joues. */
int evaluer_partie(int grille[NB_LIGNES][NB_COLONNES], int tour)
{
    if (compter_cases(grille, MAISON_BRULEE) >= MAISONS_BRULEES_DEFAITE) {
        return DEFAITE;
    }
    if (compter_cases(grille, FLAMME) == 0) {
        return VICTOIRE;
    }
    if (tour >= TOURS_MAX) {
        return DEFAITE;
    }
    return EN_COURS;
}

/* ------------------------------------------------------------------ */
/* Affichage                                                           */
/* ------------------------------------------------------------------ */

/* Retourne le symbole correspondant a un etat de case. */
char symbole_case(int etat)
{
    if (etat == FLAMME) {
        return SYMBOLE_FLAMME;
    }
    if (etat == COUPE_FEU) {
        return SYMBOLE_COUPE_FEU;
    }
    if (etat == MAISON) {
        return SYMBOLE_MAISON;
    }
    if (etat == MAISON_BRULEE) {
        return SYMBOLE_MAISON_BRULEE;
    }
    return SYMBOLE_VIDE;
}

/* Affiche la grille avec les numeros de lignes et de colonnes (a partir de 1). */
void afficher_grille(int grille[NB_LIGNES][NB_COLONNES])
{
    int l, c;

    printf("\n  ");
    for (c = 0; c < NB_COLONNES; c++) {
        printf(" %d", (c + 1) / BASE_DECIMALE);
    }
    printf("\n  ");
    for (c = 0; c < NB_COLONNES; c++) {
        printf(" %d", (c + 1) % BASE_DECIMALE);
    }
    printf("\n");
    for (l = 0; l < NB_LIGNES; l++) {
        printf("%2d", l + 1);
        for (c = 0; c < NB_COLONNES; c++) {
            printf(" %c", symbole_case(grille[l][c]));
        }
        printf("\n");
    }
}

/* Affiche les informations du tour en cours. */
void afficher_infos(int grille[NB_LIGNES][NB_COLONNES], int tour, int pa, int canadairs)
{
    printf("\n--- Tour %d/%d | PA restants : %d | Canadairs : %d | Flammes : %d | Maisons brulees : %d/%d ---\n",
           tour, TOURS_MAX, pa, canadairs,
           compter_cases(grille, FLAMME),
           compter_cases(grille, MAISON_BRULEE), MAISONS_BRULEES_DEFAITE);
}

/* Affiche le menu des actions. */
void afficher_menu(void)
{
    printf("%d) Eteindre une flamme (%d PA)\n", ACTION_ETEINDRE, COUT_ETEINDRE);
    printf("%d) Poser un coupe-feu (%d PA)\n", ACTION_COUPE_FEU, COUT_COUPE_FEU);
    printf("%d) Canadair, carre %dx%d (%d PA)\n", ACTION_CANADAIR,
           2 * RAYON_CANADAIR + 1, 2 * RAYON_CANADAIR + 1, COUT_CANADAIR);
    printf("%d) Terminer le tour\n", ACTION_PASSER);
}

/* Affiche un message d'erreur ou d'information. */
void afficher_message(const char texte[])
{
    printf(">> %s\n", texte);
}

/* Affiche le resultat final de la partie. */
void afficher_resultat(int etat, int tour)
{
    if (etat == VICTOIRE) {
        printf("\nVICTOIRE ! Le feu est eteint en %d tour(s).\n", tour);
    } else {
        printf("\nDEFAITE... Le feu a gagne.\n");
    }
}

/* ------------------------------------------------------------------ */
/* Saisie                                                              */
/* ------------------------------------------------------------------ */

/* Lit un entier entre min et max inclus, en redemandant tant que c'est invalide. */
int saisir_entier(int min, int max)
{
    int valeur = 0;
    int resultat;
    int caractere;
    int valide = 0;

    while (!valide) {
        printf("> ");
        resultat = scanf("%d", &valeur);
        if (resultat == EOF) {
            exit(EXIT_SUCCESS); /* fin de l'entree : on quitte proprement */
        }
        if (resultat == 1 && valeur >= min && valeur <= max) {
            valide = 1;
        } else {
            afficher_message(MSG_SAISIE_INVALIDE);
        }
        /* vide le reste de la ligne saisie */
        do {
            caractere = getchar();
        } while (caractere != '\n' && caractere != EOF);
    }
    return valeur;
}

/* Demande l'action a effectuer. */
int saisir_action(void)
{
    return saisir_entier(ACTION_ETEINDRE, ACTION_PASSER);
}

/* Demande un numero de ligne (affiche a partir de 1, retourne a partir de 0). */
int saisir_ligne(void)
{
    printf("Ligne (1-%d)\n", NB_LIGNES);
    return saisir_entier(1, NB_LIGNES) - 1;
}

/* Demande un numero de colonne (affiche a partir de 1, retourne a partir de 0). */
int saisir_colonne(void)
{
    printf("Colonne (1-%d)\n", NB_COLONNES);
    return saisir_entier(1, NB_COLONNES) - 1;
}

/* ------------------------------------------------------------------ */
/* Programme principal                                                 */
/* ------------------------------------------------------------------ */

int main(void)
{
    int grille[NB_LIGNES][NB_COLONNES];
    int tour = 1;
    int etat = EN_COURS;
    int canadairs = NB_CANADAIRS;
    int pa, action, cout, l, c;
    int fin_phase;

    initialiser_grille(grille);

    while (etat == EN_COURS) {
        pa = PA_PAR_TOUR;
        fin_phase = 0;

        /* Phase du joueur */
        while (pa > 0 && !fin_phase) {
            afficher_grille(grille);
            afficher_infos(grille, tour, pa, canadairs);
            afficher_menu();
            action = saisir_action();

            if (action == ACTION_PASSER) {
                fin_phase = 1;
            } else {
                cout = cout_action(action);
                if (cout > pa) {
                    afficher_message(MSG_PA_INSUFFISANTS);
                } else if (action == ACTION_CANADAIR && canadairs == 0) {
                    afficher_message(MSG_PLUS_CANADAIR);
                } else {
                    l = saisir_ligne();
                    c = saisir_colonne();
                    if (appliquer_action(grille, action, l, c)) {
                        pa = pa - cout;
                        if (action == ACTION_CANADAIR) {
                            canadairs--;
                        }
                    } else {
                        afficher_message(MSG_ACTION_INVALIDE);
                    }
                }
            }
        }

        /* Phase d'evolution */
        iteration_conway(grille);

        /* Verification */
        etat = evaluer_partie(grille, tour);
        if (etat == EN_COURS) {
            tour++;
        }
    }

    afficher_grille(grille);
    afficher_resultat(etat, tour);
    return 0;
}