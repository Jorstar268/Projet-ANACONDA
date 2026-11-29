#ifndef MENU_H
#define MENU_H

// Grands écrans / états du programme
typedef enum {
    ETAT_MENU,    // Menu principal
    ETAT_JEU,     // Dans une partie
    ETAT_SCORES,  // Écran des meilleurs scores
    ETAT_QUITTER  // Sortie complète du programme
} EtatJeu;

// Options proposées quand le joueur quitte une partie en cours
typedef enum {
    SORTIE_SAUVEGARDER,   // Sauvegarder la partie puis revenir au menu
    SORTIE_RECOMMENCER,   // Recommencer la partie actuelle à zéro
    SORTIE_NOUVELLE_CARTE,// Choisir un autre fichier .txt et relancer
    SORTIE_QUITTER        // Quitter directement le jeu
} ChoixSortie;

// Données du curseur dans le menu principal
typedef struct {
    int option_selectionnee; // Index de l'option surlignée
    int nb_options;          // Nombre total d'options du menu
} Menu;

// Fonctions du menu principal
void initialiser_menu(Menu *m);
void afficher_menu(const Menu *m);
EtatJeu gerer_menu(Menu *m, char *nom_carte, int *charger_sauvegarde);

// Fonctions ajoutées pour la consigne du menu
void demander_carte(char *nom_carte, int taille); // Saisie du nom de fichier .txt
ChoixSortie menu_quitter_partie(void);            // Menu de sortie d'une partie en cours

#endif

