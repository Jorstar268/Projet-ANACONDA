#include <ncurses.h>
#include "../header/menu.h"

int main(void) {
    // Initialisation de ncurses
    initscr();   // Démarre le mode ncurses
    noecho();    // N'affiche pas les touches appuyées par défaut
    cbreak();    // Lit les touches immédiatement sans attendre Entrée
    curs_set(0); // Cache le curseur clignotant

    Menu mon_menu;
    EtatJeu etat_actuel = ETAT_MENU;
    char nom_carte[100] = "carte.txt"; // Nom de carte par défaut
    int charger_sauvegarde = 0;        // 0 = nouvelle partie, 1 = sauvegarde

    initialiser_menu(&mon_menu);

    // Boucle principale du programme
    while (etat_actuel != ETAT_QUITTER) {

        // Écran 1 : Menu principal
        if (etat_actuel == ETAT_MENU) {
            etat_actuel = gerer_menu(&mon_menu, nom_carte, &charger_sauvegarde);
        }

        // Écran 2 : Partie en cours + menu de sortie de partie
        else if (etat_actuel == ETAT_JEU) {
            int rejouer = 1; // Permet de relancer directement sans repasser par le menu

            while (rejouer) {
                rejouer = 0;
                clear();

                if (charger_sauvegarde) {
                    printw("Partie chargee depuis la sauvegarde !\n");
                } else {
                    printw("Nouvelle partie sur la carte : %s\n", nom_carte);
                }
                printw("Appuie sur 'q' pour quitter la partie en cours...\n");
                refresh();

                // Simulation de la partie (à remplacer par la boucle Snake)
                while (getch() != 'q') {
                    // Déplacements, bonus, score...
                }

                // Le joueur a quitté la partie : on ouvre le menu de sortie
                ChoixSortie sortie = menu_quitter_partie();

                if (sortie == SORTIE_SAUVEGARDER) {
                    clear();
                    printw("Partie sauvegardee ! (touche pour revenir au menu)\n");
                    refresh();
                    getch();
                    etat_actuel = ETAT_MENU;
                }
                else if (sortie == SORTIE_RECOMMENCER) {
                    charger_sauvegarde = 0;
                    rejouer = 1; // Relance la partie à zéro
                }
                else if (sortie == SORTIE_NOUVELLE_CARTE) {
                    demander_carte(nom_carte, 100); // Choisit un nouveau .txt
                    charger_sauvegarde = 0;
                    rejouer = 1; // Relance avec la nouvelle carte
                }
                else if (sortie == SORTIE_QUITTER) {
                    etat_actuel = ETAT_QUITTER; // Ferme le programme
                }
            }
        }

        // Écran 3 : Meilleurs scores
        else if (etat_actuel == ETAT_SCORES) {
            clear();
            printw("\n>>> Affichage des scores ! (Appuie sur une touche pour revenir)\n");
            refresh();
            getch();
            etat_actuel = ETAT_MENU;
        }
    }

    // Fermeture propre de ncurses avant de quitter
    endwin();
    return 0;
}
