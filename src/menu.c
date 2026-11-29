#include <stdio.h>
#include <string.h>
#include <ncurses.h>
#include "../header/menu.h"

// Initialise le menu sur "Nouvelle partie"
void initialiser_menu(Menu *m) {
    m->option_selectionnee = 0;
    m->nb_options = 4;
}

// Affiche le menu principal avec ">" devant l'option active
void afficher_menu(const Menu *m) {
    clear(); // Efface l'ecran avant de redessiner
    printw("========================================\n");
    printw("              SNAKE - MENU              \n");
    printw("========================================\n\n");

    printw("%s 1. Nouvelle partie\n", (m->option_selectionnee == 0) ? "  >" : "   ");
    printw("%s 2. Charger une partie sauvegardee\n", (m->option_selectionnee == 1) ? "  >" : "   ");
    printw("%s 3. Meilleurs Scores\n", (m->option_selectionnee == 2) ? "  >" : "   ");
    printw("%s 4. Quitter\n", (m->option_selectionnee == 3) ? "  >" : "   ");

    printw("\nUtilise z (haut), s (bas) puis e pour valider.\n");
    refresh(); // Envoie l'affichage vers l'ecran
}

// Utilise directement sauvegarde/carte.txt pour garder le demarrage simple
void demander_carte(char *nom_carte, int taille) {
    snprintf(nom_carte, (size_t)taille, "sauvegarde/carte.txt");
}

// Gere les touches z/s (ou fleches) et 'e' pour changer d'etat
EtatJeu gerer_menu(Menu *m, char *nom_carte, int *charger_sauvegarde) {
    int choix;
    keypad(stdscr, TRUE); // Permet de capter KEY_UP et KEY_DOWN

    while (1) {
        afficher_menu(m);
        choix = getch(); // Attend une touche sans appuyer sur Entree

        if (choix == 'z' || choix == 'Z' || choix == KEY_UP) {
            // Modulo + nb_options evite les nombres negatifs quand on remonte depuis 0
            m->option_selectionnee = (m->option_selectionnee - 1 + m->nb_options) % m->nb_options;
        } else if (choix == 's' || choix == 'S' || choix == KEY_DOWN) {
            m->option_selectionnee = (m->option_selectionnee + 1) % m->nb_options;
        } else if (choix == 'e' || choix == 'E') {
            if (m->option_selectionnee == 0) {
                demander_carte(nom_carte, 100);
                *charger_sauvegarde = 0; // Nouvelle partie
                return ETAT_JEU;
            }
            if (m->option_selectionnee == 1) {
                *charger_sauvegarde = 1; // Chargement d'une sauvegarde existante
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

// Menu de pause/sortie quand le joueur appuie sur 'q' en jeu
ChoixSortie menu_quitter_partie(void) {
    int pos = 0;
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
            pos = (pos - 1 + 4) % 4;
        } else if (choix == 's' || choix == 'S' || choix == KEY_DOWN) {
            pos = (pos + 1) % 4;
        } else if (choix == 'e' || choix == 'E') {
            if (pos == 0) return SORTIE_SAUVEGARDER;
            if (pos == 1) return SORTIE_RECOMMENCER;
            if (pos == 2) return SORTIE_NOUVELLE_CARTE;
            if (pos == 3) return SORTIE_QUITTER;
        }
    }
}
