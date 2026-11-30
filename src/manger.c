#include <stddef.h>
#include "../header/snake.h"
#include "../header/carte.h"

char placer_lettre_aleatoire(carte *c, snake *tete);

/* Retourne la lettre mangée (ex: 'A'..'Z'), ou '\0' sinon */
char manger_lettre(snake *tete, carte *c) {
    if (tete == NULL || c == NULL || c->elt == NULL) {
        return '\0';
    }

    int l = tete->ligne;
    int col = tete->colonne;

    if (l < 0 || l >= c->n || col < 0 || col >= c->m) {
        return '\0';
    }

    char case_actuelle = c->elt[l][col];
    if (case_actuelle >= 'A' && case_actuelle <= 'Z') {
        c->elt[l][col] = ' ';      
        plus_snake(tete);           
        placer_lettre_aleatoire(c, tete); 
        return case_actuelle;
    }

    return '\0';
}