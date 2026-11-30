#ifndef SNAKE_H
#define SNAKE_H

#include "carte.h"

/*snake.h                                                                                                                                                                                                      
 *Déclaration de la structure snake                                                                                                                                                                            
 */

typedef struct snake{
  int colonne;
  int ligne;
  struct snake *suivant;
    }snake;

typedef enum commande{
  HAUT = 'o',
  BAS ='l',
  GAUCHE = 'k',
  DROITE = 'm',
}commande;

snake *create_snake(void);
void affich_snake(snake *tete,carte *c);
void moov_snake(snake *tete, commande direction);
int collision_snake(snake *tete, carte *c);
void plus_snake(snake *tete);
void free_snake(snake *tete);
char manger_lettre(snake *tete, carte *c);
char placer_lettre_aleatoire(carte *c, snake *tete);
#endif

