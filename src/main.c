#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../header/carte.h"
#include "../header/snake.h"
#include "../header/menu.h"

#define MAX_SCORES 5

// Fonctions de ton collegue (lettre.c et manger.c)
char placer_lettre_aleatoire(carte *c, snake *tete);
char manger_lettre(snake *tete, carte *c);

typedef struct {
    char nom[100];
    int score;
} ScoreItem;

// Demande le nom de la partie ou de la sauvegarde (ex: Olivio)
static void saisir_nom_partie(char *nom, int taille, int pour_chargement) {
    clear();
    if (pour_chargement) {
        printw("Nom de la partie a charger (ex: Olivio) : ");
    } else {
        printw("Nom de la partie (ex: Olivio) : ");
    }
    refresh();

    flushinp();
    echo();
    curs_set(1);
    getnstr(nom, taille - 1);
    noecho();
    curs_set(0);

    if (nom[0] == '\0') {
        snprintf(nom, (size_t)taille, "Olivio");
    }
}

// Compte le nombre de maillons du serpent
static int taille_serpent(const snake *tete) {
    int n = 0;
    for (const snake *cur = tete; cur != NULL; cur = cur->suivant) {
        n++;
    }
    return n;
}

// Sauvegarde toujours la carte, le score et le serpent dans sauvegarde/<nom>.txt
static int sauvegarder(const char *nom_partie, const char *chemin_carte,
                       const snake *tete, int score) {
    if (tete == NULL) return 0;

    char fichier[160];
    snprintf(fichier, sizeof(fichier), "sauvegarde/%s.txt", nom_partie);

    FILE *f = fopen(fichier, "w");
    if (f == NULL) return 0;

    int nb = taille_serpent(tete);
    fprintf(f, "%s\n%d\n%d\n", chemin_carte, score, nb);
    for (const snake *cur = tete; cur != NULL; cur = cur->suivant) {
        fprintf(f, "%d %d\n", cur->ligne, cur->colonne);
    }

    fclose(f);
    return 1;
}

// Charge les meilleurs scores depuis sauvegarde/scores.txt
static void charger_scores(ScoreItem tab[], int *nb_scores) {
    *nb_scores = 0;
    FILE *f = fopen("sauvegarde/scores.txt", "r");
    if (f == NULL) return;

    while (*nb_scores < MAX_SCORES &&
           fscanf(f, "%99s %d", tab[*nb_scores].nom, &tab[*nb_scores].score) == 2) {
        (*nb_scores)++;
    }
    fclose(f);
}

// Enregistre et trie les 5 meilleurs scores dans sauvegarde/scores.txt
static void ajouter_score(ScoreItem tab[], int *nb_scores, const char *nom, int score) {
    if (score <= 0) return;

    ScoreItem item;
    snprintf(item.nom, sizeof(item.nom), "%s", nom);
    item.score = score;

    if (*nb_scores < MAX_SCORES) {
        tab[*nb_scores] = item;
        (*nb_scores)++;
    } else if (item.score > tab[*nb_scores - 1].score) {
        tab[*nb_scores - 1] = item;
    } else {
        return;
    }

    for (int i = 0; i < *nb_scores - 1; i++) {
        for (int j = i + 1; j < *nb_scores; j++) {
            if (tab[j].score > tab[i].score) {
                ScoreItem tmp = tab[i];
                tab[i] = tab[j];
                tab[j] = tmp;
            }
        }
    }

    FILE *f = fopen("sauvegarde/scores.txt", "w");
    if (f != NULL) {
        for (int i = 0; i < *nb_scores; i++) {
            fprintf(f, "%s %d\n", tab[i].nom, tab[i].score);
        }
        fclose(f);
    }
}

// Calcule les points d'une lettre mangee (voyelle = +10, consonne = +5)
static int points_lettre(char lettre) {
    if (lettre == 'A' || lettre == 'E' || lettre == 'I' ||
        lettre == 'O' || lettre == 'U' || lettre == 'Y') {
        return 10;
    }
    return 5;
}

// Lance une partie et retourne l'action choisie apres ('q' ou defaite)
static ChoixSortie lancer_jeu(const char *nom_partie, const char *chemin_carte,
                               int depuis_save, int *save_ok,
                               ScoreItem scores[], int *nb_scores) {
    (void)depuis_save;
    *save_ok = 0;

    // Restauration de la position/taille du serpent et du score au chargement retiree ;
    // la sauvegarde reste active et ecrit toujours dans sauvegarde/<nom>.txt.
    snake *tete = create_snake();
    if (tete == NULL) return SORTIE_QUITTER;

    int score = 0;

    FILE *fp = fopen(chemin_carte, "r");
    if (fp == NULL) {
        clear();
        printw("Impossible d'ouvrir '%s'.\nAppuie sur une touche...\n", chemin_carte);
        refresh();
        getch();
        free_snake(tete);
        return menu_quitter_partie();
    }

    carte *c = carte_file(fp);
    fclose(fp);
    if (c == NULL) {
        clear();
        printw("Carte invalide.\nAppuie sur une touche...\n");
        refresh();
        getch();
        free_snake(tete);
        return menu_quitter_partie();
    }

    // Place une premiere lettre aleatoire sur la carte
    char lettre_active = placer_lettre_aleatoire(c, tete);

    commande dir = DROITE;

    while (1) {
        erase();
        printw("Partie: %s | Score: %d | Lettre: %c\n",
               nom_partie, score, (lettre_active != '\0' ? lettre_active : '-'));
        printw("o: haut | l: bas | k: gauche | m: droite | q: quitter\n");

        // Dessine la carte (y compris les lettres placees dedans)
        for (int i = 0; i < c->n; i++) {
            for (int j = 0; j < c->m; j++) {
                mvaddch(i + 3, j, c->elt[i][j]);
            }
        }

        // Dessine le serpent
        for (snake *cur = tete; cur != NULL; cur = cur->suivant) {
            mvaddch(cur->ligne + 3, cur->colonne, 'z');
        }

        refresh();

        int touche = getch();
        if (touche == 'q') {
            ChoixSortie choix = menu_quitter_partie();
            if (choix == SORTIE_SAUVEGARDER) {
                *save_ok = sauvegarder(nom_partie, chemin_carte, tete, score);
                ajouter_score(scores, nb_scores, nom_partie, score);
            }
            free_snake(tete);
            carte_free(c);
            return choix;
        }

        if (touche == 'o')      dir = HAUT;
        else if (touche == 'l') dir = BAS;
        else if (touche == 'k') dir = GAUCHE;
        else if (touche == 'm') dir = DROITE;
        else continue;

        moov_snake(tete, dir);

        if (collision_snake(tete, c)) {
            ajouter_score(scores, nb_scores, nom_partie, score);
            clear();
            printw("Perdu ! Score final : %d\nAppuie sur une touche...\n", score);
            refresh();
            getch();
            free_snake(tete);
            carte_free(c);
            return menu_quitter_partie();
        }

        // Utilise la fonction manger_lettre de ton collegue (agrandit + replace une lettre)
        char mangee = manger_lettre(tete, c);
        if (mangee != '\0') {
            score += points_lettre(mangee);
            lettre_active = placer_lettre_aleatoire(c, tete);
        }
    }
}

int main(void) {
    srand((unsigned int)time(NULL));

    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);

    Menu mon_menu;
    initialiser_menu(&mon_menu);

    EtatJeu etat = ETAT_MENU;
    char nom_carte[100] = "sauvegarde/carte.txt";
    char nom_partie[100] = "Olivio";
    int charger_save = 0;

    ScoreItem scores[MAX_SCORES];
    int nb_scores = 0;
    charger_scores(scores, &nb_scores);

    while (etat != ETAT_QUITTER) {
        if (etat == ETAT_MENU) {
            int ancien_option = mon_menu.option_selectionnee;
            etat = gerer_menu(&mon_menu, nom_carte, &charger_save);

            if (etat == ETAT_JEU) {
                charger_save = (ancien_option == 1) ? 1 : 0;
                saisir_nom_partie(nom_partie, sizeof(nom_partie), charger_save);
            }
        } else if (etat == ETAT_JEU) {
            int rejouer = 1;
            while (rejouer) {
                rejouer = 0;
                int save_ok = 0;
                ChoixSortie sortie = lancer_jeu(nom_partie, nom_carte, charger_save,
                                               &save_ok, scores, &nb_scores);

                if (sortie == SORTIE_SAUVEGARDER) {
                    clear();
                    if (save_ok) {
                        printw("Sauvegarde enregistree dans sauvegarde/%s.txt !\n", nom_partie);
                    } else {
                        printw("Erreur : impossible d'ecrire sauvegarde/%s.txt !\n", nom_partie);
                    }
                    printw("Appuie sur une touche...\n");
                    refresh();
                    getch();
                    etat = ETAT_MENU;
                } else if (sortie == SORTIE_RECOMMENCER) {
                    charger_save = 0;
                    rejouer = 1;
                } else if (sortie == SORTIE_NOUVELLE_CARTE) {
                    demander_carte(nom_carte, sizeof(nom_carte));
                    charger_save = 0;
                    rejouer = 1;
                } else if (sortie == SORTIE_QUITTER) {
                    etat = ETAT_QUITTER;
                }
            }
        } else if (etat == ETAT_SCORES) {
            clear();
            printw("=== Meilleurs Scores ===\n\n");
            if (nb_scores == 0) {
                printw("Aucun score enregistre.\n");
            } else {
                for (int i = 0; i < nb_scores; i++) {
                    printw("%d. %s : %d pts\n", i + 1, scores[i].nom, scores[i].score);
                }
            }
            printw("\nAppuie sur une touche...\n");
            refresh();
            getch();
            etat = ETAT_MENU;
        }
    }

    endwin();
    return 0;
}