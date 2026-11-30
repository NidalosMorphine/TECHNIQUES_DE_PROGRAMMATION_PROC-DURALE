/*
    Correctif du labo 7 (exercices 1 à 5 : les listes chaînées)

    gcc -std=c11 -Wall -Wextra -Wpedantic -g -fsanitize=address main.c -o labo7
*/

#include <stdio.h>
#include <stdlib.h>


typedef struct Noeud {
    int valeur;
    struct Noeud *suivant;   // l'adresse du nœud suivant, NULL si c'est le dernier
} Noeud;


void viderBuffer(void);

void afficherListe(const Noeud *tete);
void premiereListe(void);

int insererTete(Noeud **tete, int valeur);
int insererQueue(Noeud **tete, int valeur);
void testInsertion(void);

int longueur(const Noeud *tete);
Noeud *chercher(Noeud *tete, int valeur);
void testRecherche(void);

void libererListe(Noeud **tete);
void testLiberer(void);

int supprimer(Noeud **tete, int valeur);
void testSupprimer(void);


int main(void) {

    int choix;

    do {

        printf("\n===== LABO 7 =====\n");
        printf("1. Ma premiere liste chainee\n");
        printf("2. Inserer en tete et en queue\n");
        printf("3. Longueur et recherche\n");
        printf("4. Liberer la liste\n");
        printf("5. Supprimer un element\n");
        printf("0. Quitter\n");
        printf("Choix : ");

        if (scanf("%d", &choix) != 1) {
            choix = -1;
        }
        viderBuffer();

        switch (choix) {
            case 1: premiereListe(); break;
            case 2: testInsertion(); break;
            case 3: testRecherche(); break;
            case 4: testLiberer(); break;
            case 5: testSupprimer(); break;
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
    Exercice 1 - Ma première liste chaînée

    Construire à la main une liste de trois nœuds et l'afficher.
    - Définis typedef struct Noeud { int valeur; struct Noeud *suivant; } Noeud;
    - Crée trois nœuds, relie-les, puis parcours la liste pour l'afficher.
*/

void afficherListe(const Noeud *tete) {

    // je pars de la tête et je saute de nœud en nœud jusqu'à tomber sur NULL
    for (const Noeud *n = tete; n != NULL; n = n->suivant) {
        printf("%d -> ", n->valeur);
    }

    printf("NULL\n");
}

void premiereListe(void) {

    Noeud *a = malloc(sizeof *a);
    Noeud *b = malloc(sizeof *b);
    Noeud *c = malloc(sizeof *c);

    if (a == NULL || b == NULL || c == NULL) {
        printf("Plus de memoire.\n");
        free(a);   // free(NULL) ne fait rien, je peux donc tout libérer sans tester
        free(b);
        free(c);
        return;
    }

    a->valeur = 10;
    b->valeur = 20;
    c->valeur = 30;

    // c'est ici que je fais la chaîne : a -> b -> c -> NULL
    a->suivant = b;
    b->suivant = c;
    c->suivant = NULL;

    afficherListe(a);   // je ne donne que le premier, il connaît le suivant

    free(a);
    free(b);
    free(c);
}


/*
    Exercice 2 - Insérer en tête et en queue

    Deux fonctions d'insertion qui peuvent modifier la tête de liste.
    - insererTete ajoute un nœud au début.
    - insererQueue ajoute un nœud à la fin (la liste peut être vide).
    - Construis la liste 5 -> 10 -> 20 -> 30 avec ces fonctions.

    Je reçois Noeud **tete (l'adresse de la tête) parce que je dois pouvoir
    modifier la variable tete de l'appelant. Avec un simple Noeud *, je ne
    modifierais qu'une copie.
*/

int insererTete(Noeud **tete, int valeur) {

    Noeud *n = malloc(sizeof *n);

    if (n == NULL) {
        return 0;
    }

    n->valeur = valeur;
    n->suivant = *tete;   // le nouveau pointe vers l'ancien premier
    *tete = n;            // et c'est lui qui devient le premier

    return 1;
}

int insererQueue(Noeud **tete, int valeur) {

    Noeud *n = malloc(sizeof *n);
    Noeud *dernier;

    if (n == NULL) {
        return 0;
    }

    n->valeur = valeur;
    n->suivant = NULL;   // il sera le dernier, personne après lui

    // liste vide : le nouveau nœud devient simplement la tête
    if (*tete == NULL) {
        *tete = n;
        return 1;
    }

    // sinon je cherche le dernier (celui dont le suivant est NULL)
    dernier = *tete;
    while (dernier->suivant != NULL) {
        dernier = dernier->suivant;
    }

    dernier->suivant = n;   // j'accroche le nouveau derrière lui
    return 1;
}

void testInsertion(void) {

    Noeud *liste = NULL;   // liste vide

    insererQueue(&liste, 10);   // 10
    insererQueue(&liste, 20);   // 10 -> 20
    insererQueue(&liste, 30);   // 10 -> 20 -> 30
    insererTete(&liste, 5);     // 5 -> 10 -> 20 -> 30

    afficherListe(liste);

    libererListe(&liste);   // fonction de l'exercice 4
}


/*
    Exercice 3 - Longueur et recherche

    Deux opérations de lecture sur la liste.
    - longueur compte les nœuds.
    - chercher renvoie le premier nœud contenant la valeur, ou NULL.

    Ici je ne modifie pas la liste, un simple Noeud * suffit.
*/

int longueur(const Noeud *tete) {

    int n = 0;

    for (const Noeud *courant = tete; courant != NULL; courant = courant->suivant) {
        n++;
    }

    return n;
}

Noeud *chercher(Noeud *tete, int valeur) {

    Noeud *courant = tete;

    // l'ordre des conditions compte : je teste NULL AVANT de lire courant->valeur
    while (courant != NULL && courant->valeur != valeur) {
        courant = courant->suivant;
    }

    return courant;   // soit le nœud trouvé, soit NULL si je suis arrivé au bout
}

void testRecherche(void) {

    Noeud *liste = NULL;

    insererQueue(&liste, 5);
    insererQueue(&liste, 10);
    insererQueue(&liste, 20);
    insererQueue(&liste, 30);

    printf("Longueur : %d\n", longueur(liste));

    if (chercher(liste, 20) != NULL) {
        printf("20 trouve\n");
    } else {
        printf("20 introuvable\n");
    }

    if (chercher(liste, 99) != NULL) {
        printf("99 trouve\n");
    } else {
        printf("99 introuvable\n");
    }

    libererListe(&liste);
}


/*
    Exercice 4 - Libérer la liste

    Une liste mal libérée, c'est une fuite par nœud.
    - Libère chaque nœud en gardant l'adresse du suivant avant le free.
    - Remets la tête à NULL.
    - Vérifie avec -fsanitize=address : aucune fuite.
*/

void libererListe(Noeud **tete) {

    Noeud *courant = *tete;

    while (courant != NULL) {
        Noeud *suivant = courant->suivant;   // je le garde de côté : après le free je n'ai plus le droit de lire courant
        free(courant);
        courant = suivant;
    }

    *tete = NULL;   // sinon la tête pointe encore vers de la mémoire libérée
}

void testLiberer(void) {

    Noeud *liste = NULL;

    for (int i = 1; i <= 5; i++) {
        insererQueue(&liste, i * 10);
    }

    afficherListe(liste);
    libererListe(&liste);

    // si j'oublie un nœud, ASan affiche "detected memory leaks" en quittant le programme
    printf("Apres liberation : ");
    afficherListe(liste);
}


/*
    Exercice 5 - Supprimer un élément

    Supprimer le premier nœud contenant une valeur.
    - Gère trois cas : liste vide, suppression de la tête, suppression
      au milieu ou en fin.
    - Renvoie 1 si un nœud a été supprimé, 0 sinon.
*/

int supprimer(Noeud **tete, int valeur) {

    Noeud *courant = *tete;
    Noeud *precedent = NULL;   // je garde celui d'avant pour pouvoir le raccrocher

    // liste vide : courant vaut NULL tout de suite, je ne rentre pas dans la boucle
    while (courant != NULL && courant->valeur != valeur) {
        precedent = courant;
        courant = courant->suivant;
    }

    if (courant == NULL) {
        return 0;   // liste vide ou valeur absente
    }

    if (precedent == NULL) {
        *tete = courant->suivant;               // c'était la tête : la tête passe au suivant
    } else {
        precedent->suivant = courant->suivant;  // au milieu ou en fin : je "saute" le nœud
    }

    free(courant);
    return 1;
}

void testSupprimer(void) {

    Noeud *liste = NULL;
    int aSupprimer[] = { 5, 20, 99 };

    insererQueue(&liste, 10);
    insererQueue(&liste, 20);
    insererQueue(&liste, 30);
    insererTete(&liste, 5);

    afficherListe(liste);

    for (int i = 0; i < 3; i++) {

        printf("supprimer(%d) : ", aSupprimer[i]);

        if (supprimer(&liste, aSupprimer[i])) {
            afficherListe(liste);
        } else {
            printf("rien a supprimer\n");
        }
    }

    libererListe(&liste);
}
