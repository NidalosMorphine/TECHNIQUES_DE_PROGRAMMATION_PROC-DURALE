/*
    Labo 6 - Exercice 2 - Lire et numéroter

    Afficher un fichier texte avec un numéro devant chaque ligne.
    - Le nom du fichier est passé en argument : ./numeroter rapport.txt
    - Lis ligne par ligne avec fgets jusqu'à NULL.

    gcc -std=c11 -Wall -Wextra -Wpedantic numeroter.c -o numeroter
*/

#include <stdio.h>
#include <stdlib.h>


int main(int argc, char *argv[]) {

    FILE *f;
    char ligne[256];
    int numero = 1;

    // argv[0] c'est le nom du programme, argv[1] le fichier : j'en attends donc 2
    if (argc != 2) {
        fprintf(stderr, "Usage : %s fichier\n", argv[0]);
        return EXIT_FAILURE;
    }

    f = fopen(argv[1], "r");
    if (f == NULL) {
        perror(argv[1]);
        return EXIT_FAILURE;
    }

    while (fgets(ligne, sizeof ligne, f) != NULL) {
        // fgets garde le \n de la ligne, je n'en remets donc pas un dans le printf
        printf("%3d | %s", numero, ligne);
        numero++;
    }

    fclose(f);
    return EXIT_SUCCESS;
}
