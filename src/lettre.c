#include <stdlib.h>
#include "../header/snake.h"
#include "../header/carte.h"

/* Vérifie si (ligne, col) est occupée par le snake */
static int case_occupee_par_snake(snake *tete, int ligne, int col) {
    snake *courant = tete;
    while (courant != NULL) {
        if (courant->ligne == ligne && courant->colonne == col) {
            return 1;
        }
        courant = courant->suivant;
    }
    return 0;
}

/* Place une lettre ('A'..'Z') aléatoirement sur une case libre de la carte.
   Retourne la lettre placée, ou '\0' si impossible. */
char placer_lettre_aleatoire(carte *c, snake *tete) {
    if (c == NULL || c->elt == NULL || c->n <= 0 || c->m <= 0) {
        return '\0';
    }

    int max_essais = c->n * c->m * 2;
    for (int essai = 0; essai < max_essais; essai++) {
        int i = rand() % c->n; 
        int j = rand() % c->m; 

        if (c->elt[i][j] == ' ' && !case_occupee_par_snake(tete, i, j)) {
            char lettre = (char)('A' + (rand() % 26));
            c->elt[i][j] = lettre;
            return lettre;
        }
    }
    return '\0';
}