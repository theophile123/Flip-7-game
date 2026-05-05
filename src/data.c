#include <stdio.h>
#include <string.h>

#include "data.h"

// save the score in file .txt 
void fill_file(const Player* players, int nbPlayers){

    char name_file[50];
    int itemsRead;
    char nextChar;

    
    do{
        nextChar = '\0';
        
        printf("\nQuel est le nom de votre fichier ? (sans le .txt) : ");
        itemsRead = scanf("%45s%c", name_file, &nextChar);


        if(itemsRead == 2 && nextChar == '\n'){
            strcat(name_file, ".txt");
            break;
        }

        if(itemsRead != 2 || nextChar != '\n'){
            while(getchar() != '\n');
        }

        printf("Mauvaise saisie. Réessayez :\n");

    } while(1);

    FILE* checkFile = fopen(name_file, "r");
    char mode[3] = "a+"; // By default, mode "a"

    if (checkFile != NULL) {
        // If checkFile != NULL => file already exist
        fclose(checkFile);
        
        printf("\nLe fichier '%s' existe déjà.\n", name_file);
        printf("Voulez-vous (a)jouter a la suite ou (e)craser le fichier ? [a/e] : ");
        
        char choix;
        do {
            nextChar = '\0';
            itemsRead = scanf("%c%c", &choix, &nextChar);
            if(itemsRead == 2 && nextChar == '\n' && (choix == 'a' || choix == 'e' || choix == 'A' || choix == 'E')){
                break;
            }
            if(itemsRead != 2 || nextChar != '\n'){
                while(getchar() != '\n');
            }
            printf("Saisie invalide. Tapez 'a' pour ajouter ou 'e' pour écraser : ");
        } while(1);

        if (choix == 'e') {
            mode[0] = 'w';
            mode[1] = '+';
        }
    }
        
    // write in the file
    FILE* file = NULL;
    file = fopen(name_file, mode);
    
    if (file == NULL){
        printf("Ouverture du fichier impossible\n");
        return;
    }

    fputs("||||||||   SCORE DE LA PARTIE   ||||||||\n\n",file);

    for (int i = 0 ; i < nbPlayers ; i++){
        if (fprintf(file,"%s : %d points\n", players[i].username, players[i].gameScore) == EOF){
            printf("Erreur lors de l'écriture dans le fichier\n");
            return;
        }
        fputc('\n', file);
    }

    printf("Sauvegarde de la partie réussie dans %s\n\n", name_file);
    
    // Display the file

    rewind(file);

    printf("--- %s ---\n", name_file);

    char row[100];
    while(fgets(row, 100, file) != NULL){
        printf("%s", row);
    }
    printf("----------");

    fclose(file);
}

