/*
    Labo 6 - Exercice 4 - Copier un fichier

    Écrire sa propre commande de copie.
    - ./copier source destination
    - Refuse de copier si la destination existe déjà (ouvre-la d'abord en lecture).
    - Affiche le nombre d'octets copiés.

    gcc -std=c11 -Wall -Wextra -Wpedantic copier.c -o copier
*/

#include <stdio.h>
#include <stdlib.h>


int main(int argc, char *argv[]) {

    FILE *source;
    FILE *destination;
    int c;
    long total = 0;

    if (argc != 3) {
        fprintf(stderr, "Usage : %s source destination\n", argv[0]);
        return EXIT_FAILURE;
    }

    // si j'arrive à l'ouvrir en lecture, c'est qu'il existe déjà : je n'écrase rien
    destination = fopen(argv[2], "r");
    if (destination != NULL) {
        fclose(destination);
        fprintf(stderr, "%s existe deja, copie annulee.\n", argv[2]);
        return EXIT_FAILURE;
    }

    // mode binaire : je copie les octets tels quels, ça marche aussi pour une image
    source = fopen(argv[1], "rb");
    if (source == NULL) {
        perror(argv[1]);
        return EXIT_FAILURE;
    }

    destination = fopen(argv[2], "wb");
    if (destination == NULL) {
        perror(argv[2]);
        fclose(source);   // la source est déjà ouverte, je n'oublie pas de la fermer
        return EXIT_FAILURE;
    }

    while ((c = fgetc(source)) != EOF) {
        fputc(c, destination);
        total++;
    }

    fclose(source);
    fclose(destination);

    printf("%ld octets copies.\n", total);
    return EXIT_SUCCESS;
}
