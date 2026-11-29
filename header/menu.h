#ifndef MENU_H
#define MENU_H

// Les 4 grands etats du programme
typedef enum {
    ETAT_MENU,    // Ecran d'accueil
    ETAT_JEU,     // Partie en cours
    ETAT_SCORES,  // Classement des meilleurs scores
    ETAT_QUITTER  // Arret propre du programme
} EtatJeu;

// Les 4 actions proposees quand on met en pause / quitte avec 'q'
typedef enum {
    SORTIE_SAUVEGARDER,    // Enregistre la partie puis revient au menu
    SORTIE_RECOMMENCER,    // Relance une partie neuve
    SORTIE_NOUVELLE_CARTE, // Charge une carte puis relance
    SORTIE_QUITTER         // Quitte directement le jeu
} ChoixSortie;

// Garde en memoire quelle ligne du menu est surlignee
typedef struct {
    int option_selectionnee; // Index actif (0 = 1re option)
    int nb_options;          // Nombre total d'options (4)
} Menu;

void initialiser_menu(Menu *m);                                     // Place le curseur sur la 1re option
void afficher_menu(const Menu *m);                                   // Dessine le menu dans ncurses
EtatJeu gerer_menu(Menu *m, char *nom_carte, int *charger_sauvegarde); // Boucle z/s/e pour choisir l'etat
void demander_carte(char *nom_carte, int taille);                    // Fixe la carte par defaut (sauvegarde/carte.txt)
ChoixSortie menu_quitter_partie(void);                               // Menu de sortie en cours de partie

#endif

