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
