/*
    Correctif du labo 6

    Les exercices 2, 3 et 4 prennent leurs paramètres en ligne de commande,
    je les ai donc mis dans des programmes à part : numeroter.c, wc.c et copier.c

    gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o labo6
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ETUDIANTS 50


typedef struct {
    char nom[32];
    double note;
} Etudiant;


void viderBuffer(void);

void ecrireRapport(void);
int gererErreurs(void);

int exporterCsv(const char *chemin, const Etudiant *t, int n);
void testExport(void);

int importerCsv(const char *chemin, Etudiant *t, int max);
void testImport(void);

void fichierBinaire(void);

void journaliser(const char *message);
void afficherJournal(void);


Etudiant classe[5] = {
    {"Alice", 15}, {"Bilal", 9}, {"Chloé", 12}, {"David", 7}, {"Emma", 17}
};


int main(void) {

    int choix;

    // exercice 9 : chaque lancement du programme laisse une trace dans le journal
    journaliser("Démarrage");

    do {

        printf("\n===== LABO 6 =====\n");
        printf("1. Ecrire rapport.txt\n");
        printf("5. Gerer les erreurs\n");
        printf("6. Exporter en CSV\n");
        printf("7. Relire le CSV\n");
        printf("8. Fichier binaire\n");
        printf("9. Afficher le journal\n");
        printf("0. Quitter\n");
        printf("Choix : ");

        if (scanf("%d", &choix) != 1) {
            choix = -1;
        }
        viderBuffer();

        switch (choix) {
            case 1: ecrireRapport(); break;
            case 5: gererErreurs(); break;
            case 6: testExport(); break;
            case 7: testImport(); break;
            case 8: fichierBinaire(); break;
            case 9: afficherJournal(); break;
            case 0: printf("Au revoir !\n"); break;
            default: printf("Choix invalide.\n");
        }

    } while (choix != 0);

    return 0;
}


void viderBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}


/*
    Exercice 1 - Écrire un rapport

    Créer un fichier texte depuis un programme.
    - Ouvre rapport.txt en écriture.
    - Écris un titre puis les nombres de 1 à 10 avec leur carré.
    - Ferme le fichier et ouvre-le avec un éditeur pour vérifier.
*/

void ecrireRapport(void) {

    FILE *f = fopen("rapport.txt", "w");   // "w" : je crée le fichier, ou je l'écrase s'il existe

    if (f == NULL) {
        perror("rapport.txt");
        return;
    }

    fprintf(f, "Rapport des carrés\n");

    for (int i = 1; i <= 10; i++) {
        fprintf(f, "%d %d\n", i, i * i);   // même chose qu'un printf, mais dans le fichier
    }

    fclose(f);
    printf("rapport.txt cree.\n");
}


/*
    Exercice 5 - Gérer les erreurs

    Un programme ne doit jamais planter parce qu'un fichier manque.
    - Essaie d'ouvrir un fichier inexistant et affiche l'erreur avec perror.
    - Essaie d'écrire dans un dossier protégé.
    - Renvoie EXIT_FAILURE en cas d'échec.

    Comme je suis dans un menu, je ne quitte pas le programme : la fonction
    renvoie EXIT_FAILURE et c'est l'appelant qui décide quoi en faire.
*/

int gererErreurs(void) {

    int resultat = EXIT_SUCCESS;
    FILE *f = fopen("config.txt", "r");

    if (f == NULL) {
        perror("config.txt");   // perror ajoute tout seul le message système qui correspond à errno
        resultat = EXIT_FAILURE;
    } else {
        fclose(f);
    }

    f = fopen("/etc/test.txt", "w");

    if (f == NULL) {
        perror("/etc/test.txt");
        resultat = EXIT_FAILURE;
    } else {
        fclose(f);
    }

    return resultat;
}


/*
    Exercice 6 - Exporter en CSV

    Sauvegarder un tableau d'étudiants dans un fichier tableur.
    - Une ligne d'en-tête, puis une ligne par étudiant : nom;note
    - Ouvre le fichier obtenu dans un tableur pour vérifier.
*/

int exporterCsv(const char *chemin, const Etudiant *t, int n) {

    FILE *f = fopen(chemin, "w");

    if (f == NULL) {
        return 0;
    }

    fprintf(f, "nom;note\n");

    for (int i = 0; i < n; i++) {
        fprintf(f, "%s;%g\n", t[i].nom, t[i].note);   // %g : j'écris 15 et pas 15.000000
    }

    fclose(f);
    return 1;
}

void testExport(void) {

    if (exporterCsv("etudiants.csv", classe, 5)) {
        printf("etudiants.csv cree.\n");
    } else {
        perror("etudiants.csv");
    }
}


/*
    Exercice 7 - Relire un CSV

    Recharger le fichier de l'exercice 6 dans un tableau.
    - Ignore la ligne d'en-tête.
    - Découpe chaque ligne et remplis une structure.
    - Signale les lignes mal formées avec leur numéro, sans s'arrêter.

    Pour tester, j'ai ajouté à la main une ligne "Frank" (sans note) dans le fichier.
*/

int importerCsv(const char *chemin, Etudiant *t, int max) {

    FILE *f = fopen(chemin, "r");
    char ligne[128];
    int numLigne = 0;
    int n = 0;

    if (f == NULL) {
        return -1;
    }

    while (n < max && fgets(ligne, sizeof ligne, f) != NULL) {

        numLigne++;

        if (numLigne == 1) {
            continue;   // je saute l'en-tête nom;note
        }

        // %31[^;] : je lis au maximum 31 caractères, jusqu'au point-virgule (pas de débordement de nom)
        if (sscanf(ligne, "%31[^;];%lf", t[n].nom, &t[n].note) != 2) {
            printf("Ligne %d ignoree : format invalide.\n", numLigne);
            continue;
        }

        n++;   // je n'avance que si la ligne était correcte
    }

    fclose(f);
    return n;
}

void testImport(void) {

    Etudiant t[MAX_ETUDIANTS];
    int n = importerCsv("etudiants.csv", t, MAX_ETUDIANTS);

    if (n < 0) {
        perror("etudiants.csv");
        return;
    }

    for (int i = 0; i < n; i++) {
        printf("%-10s %g\n", t[i].nom, t[i].note);
    }

    printf("%d etudiants charges.\n", n);
}


/*
    Exercice 8 - Fichier binaire

    Sauvegarder des structures telles quelles, sans conversion en texte.
    - Écris le nombre d'éléments puis le tableau avec fwrite.
    - Relis-le avec fread dans un nouveau tableau et compare.
    - Compare la taille du fichier binaire et du CSV.

    Le binaire fait 4 + 5 * 40 = 204 octets, peu importe les noms et les notes.
    Le CSV est plus petit ici, mais pour le relire il faut découper chaque ligne.
*/

void fichierBinaire(void) {

    Etudiant relu[MAX_ETUDIANTS];
    int n = 5;
    int nLu = 0;
    long taille;
    FILE *f = fopen("etudiants.bin", "wb");   // "b" : j'écris les octets tels quels

    if (f == NULL) {
        perror("etudiants.bin");
        return;
    }

    fwrite(&n, sizeof n, 1, f);               // d'abord le nombre d'étudiants...
    fwrite(classe, sizeof classe[0], n, f);   // ...puis le tableau d'un seul coup

    taille = ftell(f);   // je suis à la fin du fichier, donc ftell me donne sa taille
    fclose(f);

    printf("Ecrit : %d etudiants (%ld octets)\n", n, taille);

    f = fopen("etudiants.bin", "rb");
    if (f == NULL) {
        perror("etudiants.bin");
        return;
    }

    // je relis dans le même ordre ; je vérifie nLu avant de lire le tableau pour ne pas déborder
    if (fread(&nLu, sizeof nLu, 1, f) != 1 || nLu < 0 || nLu > MAX_ETUDIANTS
        || fread(relu, sizeof relu[0], nLu, f) != (size_t) nLu) {
        printf("Fichier binaire corrompu.\n");
        fclose(f);
        return;
    }

    fclose(f);

    // memcmp compare octet par octet : ça marche ici car je relis exactement ce que j'ai écrit
    if (nLu == n && memcmp(relu, classe, n * sizeof classe[0]) == 0) {
        printf("Relu  : %d etudiants, identiques.\n", nLu);
    } else {
        printf("Relu  : les donnees ne correspondent pas !\n");
    }
}


/*
    Exercice 9 - Un journal horodaté

    Chaque exécution ajoute une ligne à la fin d'un journal.
    - Ouvre journal.log en mode ajout.
    - Écris la date et l'heure avec strftime, puis un message.
    - Lance le programme trois fois et affiche le journal.

    journaliser est appelé au début du main, il suffit donc de lancer
    le programme trois fois puis de choisir 9.
*/

void journaliser(const char *message) {

    FILE *f = fopen("journal.log", "a");   // "a" : j'écris à la fin, sans effacer ce qui existe
    char horodatage[32];
    time_t maintenant = time(NULL);

    if (f == NULL) {
        return;   // si je n'arrive pas à journaliser, je ne bloque pas le programme pour autant
    }

    strftime(horodatage, sizeof horodatage, "%Y-%m-%d %H:%M:%S", localtime(&maintenant));
    fprintf(f, "[%s] %s\n", horodatage, message);

    fclose(f);
}

void afficherJournal(void) {

    FILE *f = fopen("journal.log", "r");
    char ligne[256];

    if (f == NULL) {
        perror("journal.log");
        return;
    }

    while (fgets(ligne, sizeof ligne, f) != NULL) {
        printf("%s", ligne);
    }

    fclose(f);
}
