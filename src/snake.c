#include <stdio.h>
#include<stdlib.h>
#include<ncurses.h>
#include "snake.h"
#include "carte.h"
/* snake.c */

snake *create_snake(void){
  snake *tete = malloc(sizeof(snake));
  if(tete == NULL){
    return NULL;
  }

  snake *courant = tete;
  courant->ligne = 1;
  courant->colonne = 1;
  courant->suivant = NULL;

  return tete;
}


void affich_snake(snake *tete,carte* c){
    if (tete == NULL || c == NULL) {
        return;
    }
	
   snake *courant = tete;

   while(courant != NULL){
     mvaddch(courant->ligne ,courant->colonne, 'z');
     courant = courant->suivant;
   }
  }



void  moov_snake(snake *tete, commande direction){
  int ligne_temp, colonne_temp;
  int ligne_ancienne = tete->ligne;
  int colonne_ancienne = tete->colonne;
  snake *courant = tete->suivant;

  if(tete == NULL){
    return;
  }
  //int dir = 2;

  switch (direction) {
    case HAUT :
        
        tete->ligne = tete->ligne - 1;

        break;

    case BAS :
        tete->ligne = tete->ligne + 1;
        break;

    case GAUCHE :
        tete->colonne = tete->colonne - 1;
        break;

    case DROITE :
        tete->colonne = tete->colonne + 1;
        break;
  }

  while(courant != NULL){
    ligne_temp = courant->ligne, colonne_temp = courant->colonne;
    courant->ligne = ligne_ancienne, courant->colonne = colonne_ancienne;
    ligne_ancienne = ligne_temp, colonne_ancienne = colonne_temp;
    courant = courant->suivant;
  }
}


int collision_snake(snake *tete, carte *c){

 if(tete == NULL){
    return 0;
 }

 if(c->elt[tete->ligne][tete->colonne] == '#'){        
    return 1;
 }

  snake *courant = tete->suivant;

  while(courant != NULL){
    if(courant->ligne == tete->ligne && courant->colonne == tete->colonne){
      return 1;
    }
    courant = courant->suivant;
  }
  return 0;
}


void plus_snake(snake *tete){
  snake *courant = tete;

  if(tete == NULL){
    return;
  }

   while(courant->suivant != NULL){
      courant = courant->suivant;
   }
   snake *nouvelle = malloc(sizeof(snake));
   if(nouvelle == NULL){
     return;
   }
   nouvelle->ligne = courant->ligne, nouvelle->colonne = courant->colonne;
   nouvelle->suivant = NULL;
   courant->suivant = nouvelle;
 }

void free_snake(snake *tete){
  snake *courant = tete;

   while(courant != NULL){
    snake *suivant = courant->suivant;
    free(courant);
    courant = suivant;
  }
}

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
        //placer_lettre_aleatoire(c, tete); 
        return case_actuelle;
    }

    return '\0';
}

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

    int max_essais = c->n * c->m;
    for (int essai = 0; essai < max_essais; essai++) {
        int i = rand() % c->n; 
        int j = rand() % c->m; 

        if (c->elt[i][j] == ' ' && !case_occupee_par_snake(tete, i, j)) {
            char lettre = (char)('A' + (rand() % 26));
            c->elt[i][j] = lettre;
            return 0;
        }
    }
    return '\0';
}