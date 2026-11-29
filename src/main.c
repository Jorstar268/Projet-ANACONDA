
                                                                          
#include <stdio.h>                                                                                                
#include <stdlib.h>                                                                                               
#include "carte.h"
#include "snake.h"                                                                                              
#include <stddef.h>                                                                                                                                                                                                               
#include <ncurses.h>
                                                                                                                  
int main() {
  //  carte* c = carte_create(7, 5);
                                                                                                                  
  FILE* fp = fopen("sauvegarde/carte.txt", "r");                                                                                                
  
  if (fp == NULL){
	perror("fopen");                                                                     
    	printf("Erreur d'ouverture \n");                                                                             
    	return EXIT_FAILURE;                                                                                                     
  }                                                                                                                       
  carte*c = carte_file(fp);
  fclose(fp);

  if(c == NULL){
	printf("Impossible de charger la carte.\n");
    	return EXIT_FAILURE;
  }



// Charger le serpent
snake *tete = create_snake();

if (tete == NULL) {
    carte_free(c);
    return EXIT_FAILURE;
}


// Initialiser ncurses
initscr();  //Initialise ncurses.
cbreak();  //Permet de lire les touches sans attendre Entrée
noecho();  //Empêche les touches pressées de s'afficher dans le terminal
keypad(stdscr, TRUE);  //Active la reconnaissance des touches spéciales
nodelay(stdscr, TRUE); // Permet de ne pas bloquer le programme en attendant une touche


//Direction initiale
commande direction  = DROITE;
int continuer = 1;

//Le jeu ne commence que si on appuie sur une touche
int demarrer = 0;

 // BOUCLE DU JEU
	
    while (continuer) {

       	// LECTURE DU CLAVIER
        int touche = getch();
		
	if (!demarrer) {
    	    if (touche == 'o' || touche == 'l' ||
       		touche == 'k' || touche == 'm') {
       		demarrer = 1;
            }
	}

	switch (touche) {
           	case 'o':
               	      direction = HAUT;
               	      break;

        		
	         case 'l':
              	       direction = BAS;
                       break;

           	 case 'k':
                      direction = GAUCHE;
                      break;

            	case 'm':
                      direction = DROITE;
                              break;

                case 'q':
                      continuer = 0;
                      break;
	}         
	
        if (!continuer) {
            break;
        }

        // DEPLACEMENT DU SERPENT
	if(demarrer){
       	      moov_snake(tete, direction);
	}
	if(collision_snake(tete, c)){
		continuer = 0;
	}

        // EFFACEMENT DE L'ECRAN
        erase();


// 4. Afficher la carte et le serpent
	for (int i = 0; i < c->n; i++) {
      		for (int j = 0; j < c->m; j++) {
            		mvaddch(i, j, c->elt[i][j]); //affiche ce caractère à la position correspondante dans le terminal
        	}
  	}

	affich_snake(tete,c);

	//actualise l'ecran
 	refresh();
	
	//vitesse du serpent
 	napms(190);
}

 // 5. Restaurer le terminal
    endwin();


// Libérer la mémoire
free_snake(tete);
carte_free(c);                                                                                            

 return 0;                                                                                                      
}                                                                                                                 
                                                                                                                  
                                                                                                             
      
