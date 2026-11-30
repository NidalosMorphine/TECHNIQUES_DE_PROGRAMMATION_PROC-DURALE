/*
    Labo 6 - Exercice 3 - Compter comme wc

    Compter les lignes, les mots et les caractères d'un fichier.
    - Lis caractère par caractère avec fgetc.
    - Un mot commence quand on passe d'un espace à un caractère visible.

    gcc -std=c11 -Wall -Wextra -Wpedantic wc.c -o wc
*/

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>


int main(int argc, char *argv[]) {

    FILE *f;
    int c;   // un int et pas un char : sinon je ne sais pas faire la différence entre EOF et un vrai caractère
    int lignes = 0, mots = 0, caracteres = 0;
    int dansUnMot = 0;

    if (argc != 2) {
        fprintf(stderr, "Usage : %s fichier\n", argv[0]);
        return EXIT_FAILURE;
    }

    f = fopen(argv[1], "r");
    if (f == NULL) {
        perror(argv[1]);
        return EXIT_FAILURE;
    }

    while ((c = fgetc(f)) != EOF) {

        caracteres++;

        if (c == '\n') {
            lignes++;
        }

        // je compte un mot au moment où je passe d'un espace à autre chose
        if (isspace(c)) {
            dansUnMot = 0;
        } else if (!dansUnMot) {
            dansUnMot = 1;
            mots++;
        }
    }

    fclose(f);

    printf("Lignes : %d\n", lignes);
    printf("Mots   : %d\n", mots);
    printf("Caracteres : %d\n", caracteres);

    return EXIT_SUCCESS;
}
