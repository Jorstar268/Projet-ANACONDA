#include <stdio.h>
#include <string.h>
#include <ncurses.h>
#include "../header/menu.h"

// Initialise le menu principal avec 4 options
void initialiser_menu(Menu *m) {
    m->option_selectionnee = 0; // Commence sur la 1re option ("Nouvelle partie")
    m->nb_options = 4;          // 4 options dans le menu principal
}

// Affiche le menu principal et met ">" devant l'option active
void afficher_menu(const Menu *m) {
    clear(); // Efface l'écran ncurses
    printw("========================================\n");
    printw("              SNAKE - MENU              \n");
    printw("========================================\n\n");

    printw("%s 1. Nouvelle partie\n", (m->option_selectionnee == 0) ? "  >" : "   ");
    printw("%s 2. Charger une partie sauvegardee\n", (m->option_selectionnee == 1) ? "  >" : "   ");
    printw("%s 3. Meilleurs Scores\n", (m->option_selectionnee == 2) ? "  >" : "   ");
    printw("%s 4. Quitter\n", (m->option_selectionnee == 3) ? "  >" : "   ");

    printw("\nUtilise z (haut), s (bas) puis e pour valider.\n");
    refresh(); // Met à jour l'affichage à l'écran
}

// Demande au joueur le nom du fichier carte (.txt)
void demander_carte(char *nom_carte, int taille) {
    clear();
    printw("Nom du fichier carte (.txt) : ");
    refresh();

    // Active l'affichage des caractères tapés et le curseur le temps de la saisie
    echo();
    curs_set(1);
    getnstr(nom_carte, taille - 1);
    // Revient en mode jeu
    noecho();
    curs_set(0);

    // Retire le '\n' éventuel à la fin de la chaîne
    int len = strlen(nom_carte);
    if (len > 0 && nom_carte[len - 1] == '\n') {
        nom_carte[len - 1] = '\0';
    }
}

// Boucle de navigation du menu principal
EtatJeu gerer_menu(Menu *m, char *nom_carte, int *charger_sauvegarde) {
    int choix;           // int pour bien capter KEY_UP / KEY_DOWN
    keypad(stdscr, TRUE); // Active les touches fléchées du clavier

    while (1) {
        afficher_menu(m);
        choix = getch(); // Attend une touche sans appuyer sur Entrée

        // Déplacement vers le haut
        if (choix == 'z' || choix == 'Z' || choix == KEY_UP) {
            m->option_selectionnee--;
            if (m->option_selectionnee < 0) {
                m->option_selectionnee = m->nb_options - 1;
            }
        }
        // Déplacement vers le bas
        else if (choix == 's' || choix == 'S' || choix == KEY_DOWN) {
            m->option_selectionnee++;
            if (m->option_selectionnee >= m->nb_options) {
                m->option_selectionnee = 0;
            }
        }
        // Validation avec 'e' (ou 'E')
        else if (choix == 'e' || choix == 'E') {
            if (m->option_selectionnee == 0) {
                demander_carte(nom_carte, 100); // Demande le fichier .txt
                *charger_sauvegarde = 0;        // Nouvelle partie, pas une sauvegarde
                return ETAT_JEU;
            }
            if (m->option_selectionnee == 1) {
                *charger_sauvegarde = 1;        // Indique qu'on charge la sauvegarde
                return ETAT_JEU;
            }
            if (m->option_selectionnee == 2) {
                return ETAT_SCORES;
            }
            if (m->option_selectionnee == 3) {
                return ETAT_QUITTER;
            }
        }
    }
}

// Menu affiché lorsqu'on quitte une partie en cours
ChoixSortie menu_quitter_partie(void) {
    int pos = 0; // Option actuellement sélectionnée (0 à 3)
    int choix;
    keypad(stdscr, TRUE);

    while (1) {
        clear();
        printw("=== Partie mise en pause / quittee ===\n\n");
        printw("%s 1. Sauvegarder la partie\n", (pos == 0) ? "  >" : "   ");
        printw("%s 2. Recommencer a zero\n", (pos == 1) ? "  >" : "   ");
        printw("%s 3. Charger une nouvelle carte\n", (pos == 2) ? "  >" : "   ");
        printw("%s 4. Sortir du jeu\n", (pos == 3) ? "  >" : "   ");
        printw("\nUtilise z / s puis e pour valider.\n");
        refresh();

        choix = getch();
        if (choix == 'z' || choix == 'Z' || choix == KEY_UP) {
            pos = (pos - 1 + 4) % 4; // Remonte avec retour en bas si < 0
        }
        else if (choix == 's' || choix == 'S' || choix == KEY_DOWN) {
            pos = (pos + 1) % 4;     // Descend avec retour en haut si >= 4
        }
        else if (choix == 'e' || choix == 'E') {
            if (pos == 0) return SORTIE_SAUVEGARDER;
            if (pos == 1) return SORTIE_RECOMMENCER;
            if (pos == 2) return SORTIE_NOUVELLE_CARTE;
            if (pos == 3) return SORTIE_QUITTER;
        }
    }
}
