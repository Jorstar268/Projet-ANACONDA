
                                                                          
#include <stdio.h>                                                                                                
#include <stdlib.h>                                                                                               
#include "carte.h"                                                                                              
#include <stddef.h>                                                                                                                                                                                                               
                                                                                                                  
int main() {
  //  carte* c = carte_create(7, 5);
                                                                                                                  
  FILE* fp = fopen("sauvegarde/carte.txt", "r");                                                                                                
  
  if (fp == NULL){
	perror("fopen");                                                                     
    	printf("Erreur d'ouverture \n");                                                                             
    	return EXIT_FAILURE;                                                                                                     
  }                                                                                                                       
  carte*c = carte_file(fp);

  if(c == NULL){
	printf("Impossible de charger la carte.\n");
    	return EXIT_FAILURE;
  }

  carte_print(c);
  carte_free(c);                                                                                            
  return 0 ;                                                                                                      
}                                                                                                                 
                                                                                                                  
                                                                                                             
      
