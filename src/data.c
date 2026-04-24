#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#include "data.h"

// save the score in file .txt 
void fill_file(Player *tab, int nbPlayers){
    char save;
    char name_file[50];
    char nextChar;
    int itemsRead;
    printf("Souhaitez vous enregistrer les scores de la partie ? [o/n] \n");
    scanf("%c", &save);

    // read what is write by the player
    if (save == 'o'){
         do{
            printf("\n Quel est le nom de votre fichier ? (whitout .txt) :");
            itemsRead = scanf("%45s%c", name_file, &nextChar);

            if(itemsRead == 2 && nextChar == '\n'){
                strcat(name_file, ".txt");
                break;
            }

            if(nextChar != '\n'){
                while(getchar() != '\n');
            }

            printf("Mauvaise saisie. Réessayez :\n");

        } while(1);
        
        // write in the file
        FILE *file = NULL;
        file = fopen(name_file, "a+");
        // open is okay ?
        if (file == NULL){
            printf("Ouverture du fichier impossible\n");
            printf("code d'erreur = %d \n", errno );
            printf("Message d'erreur = %s \n", strerror(errno) );
            exit(1);
        }

        fputs("\n", file);
        fputs("||||||||   SCORE DE LA PARTIE   ||||||||",file);

        for (int i = 0; i < nbPlayers; i ++){
            fputs("\n", file);
            if (EOF == fputs(tab[i].pseudo, file)){
                printf("error for write \n");
            }
            if (EOF == fprintf(file," : score = %d", tab[i].gameScore)){
               printf("error for write \n");
           }
        }
        fputs("\n", file);
        fclose(file);
        printf("Sauvegarde de la partie réussie dans \n");
    }
}

