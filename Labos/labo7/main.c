/*
    Correctif du labo 7

    gcc -std=c11 -Wall -Wextra -Wpedantic -g -fsanitize=address main.c -o labo7
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAILLE_PILE 100


typedef struct Noeud {
    int valeur;
    struct Noeud *suivant;   // l'adresse du nœud suivant, NULL si c'est le dernier
} Noeud;

typedef struct {
    int t[TAILLE_PILE];
    int sommet;   // le nombre d'éléments, c'est aussi l'indice de la prochaine case libre
} Pile;

typedef struct {
    Noeud *tete;    // c'est par ici que je retire
    Noeud *queue;   // et par ici que j'ajoute
} File;

typedef struct Travail {
    char document[32];
    int pages;
    struct Travail *suivant;
} Travail;

typedef struct {
    Travail *tete;
    Travail *queue;
} FileImpression;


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

void initPile(Pile *p);
int estVide(const Pile *p);
int empiler(Pile *p, int v);
int depiler(Pile *p, int *v);
int sommet(const Pile *p, int *v);
void testPile(void);

int estEquilibree(const char *expr);
void testParentheses(void);

void initFile(File *f);
int enfiler(File *f, int v);
int defiler(File *f, int *v);
void libererFile(File *f);
void testFile(void);

int ajouterTravail(FileImpression *f, const char *document, int pages);
void imprimerSuivant(FileImpression *f);
void afficherFileImpression(const FileImpression *f);
void simulateurImpression(void);


int main(void) {

    int choix;

    do {

        printf("\n===== LABO 7 =====\n");
        printf("1. Ma premiere liste chainee\n");
        printf("2. Inserer en tete et en queue\n");
        printf("3. Longueur et recherche\n");
        printf("4. Liberer la liste\n");
        printf("5. Supprimer un element\n");
        printf("6. Une pile avec un tableau\n");
        printf("7. Parentheses equilibrees\n");
        printf("8. Une file avec une liste\n");
        printf("9. Simulateur d'impression\n");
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
            case 6: testPile(); break;
            case 7: testParentheses(); break;
            case 8: testFile(); break;
            case 9: simulateurImpression(); break;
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


/*
    Exercice 6 - Une pile avec un tableau

    Une pile d'entiers de capacité fixe.
    - Structure Pile : tableau de 100 entiers et sommet.
    - empiler, depiler, sommet, estVide.
    - Empiler sur une pile pleine ou dépiler une pile vide renvoie 0.
*/

void initPile(Pile *p) {
    p->sommet = 0;   // pile vide
}

int estVide(const Pile *p) {
    return p->sommet == 0;
}

int empiler(Pile *p, int v) {

    if (p->sommet == TAILLE_PILE) {
        return 0;   // pile pleine, je refuse
    }

    p->t[p->sommet] = v;   // je pose la valeur dans la case libre...
    p->sommet++;           // ...et le sommet monte d'une case

    return 1;
}

int depiler(Pile *p, int *v) {

    if (estVide(p)) {
        return 0;
    }

    p->sommet--;            // je redescends sur le dernier élément posé...
    *v = p->t[p->sommet];   // ...et je le renvoie par le pointeur

    return 1;
}

int sommet(const Pile *p, int *v) {

    if (estVide(p)) {
        return 0;
    }

    *v = p->t[p->sommet - 1];   // je regarde le dessus sans le retirer
    return 1;
}

void testPile(void) {

    Pile p;
    int v;

    initPile(&p);

    printf("Empile 1 2 3\n");
    empiler(&p, 1);
    empiler(&p, 2);
    empiler(&p, 3);

    if (sommet(&p, &v)) {
        printf("Sommet : %d\n", v);
    }

    // le dernier entré sort en premier : 3 2 1
    printf("Depile :");
    while (depiler(&p, &v)) {
        printf(" %d", v);
    }
    printf("\n");

    if (depiler(&p, &v)) {
        printf("Depiler une pile vide : accepte ?!\n");
    } else {
        printf("Depiler une pile vide : refuse\n");
    }
}


/*
    Exercice 7 - Parenthèses équilibrées

    Vérifier qu'une expression a des parenthèses, crochets et accolades
    bien imbriqués.
    - Empile chaque symbole ouvrant.
    - Pour chaque symbole fermant, dépile et vérifie la correspondance.
    - L'expression est correcte si la pile est vide à la fin.

    Je réutilise ma pile d'entiers : un char est un petit entier, ça passe sans problème.
*/

int estEquilibree(const char *expr) {

    Pile p;
    int ouvrant;

    initPile(&p);

    for (int i = 0; expr[i] != '\0'; i++) {

        char c = expr[i];

        if (c == '(' || c == '[' || c == '{') {

            if (!empiler(&p, c)) {
                return 0;   // plus de 100 symboles ouverts, je considère que c'est faux
            }

        } else if (c == ')' || c == ']' || c == '}') {

            // un fermant alors que la pile est vide : il n'a pas d'ouvrant
            if (!depiler(&p, &ouvrant)) {
                return 0;
            }

            // le dernier ouvert doit être le premier fermé, et du même type
            if ((c == ')' && ouvrant != '(')
                || (c == ']' && ouvrant != '[')
                || (c == '}' && ouvrant != '{')) {
                return 0;
            }
        }
    }

    // s'il reste quelque chose dans la pile, un symbole n'a jamais été refermé
    return estVide(&p);
}

void testParentheses(void) {

    const char *tests[] = { "{ t[i] = (a + b); }", "( [ a + b ) ]", "((a)" };
    char expr[128];

    for (int i = 0; i < 3; i++) {
        if (estEquilibree(tests[i])) {
            printf("%-22s -> correcte\n", tests[i]);
        } else {
            printf("%-22s -> incorrecte\n", tests[i]);
        }
    }

    printf("A toi : ");
    if (fgets(expr, sizeof expr, stdin) != NULL) {

        expr[strcspn(expr, "\n")] = '\0';   // j'enlève le \n gardé par fgets

        if (estEquilibree(expr)) {
            printf("%-22s -> correcte\n", expr);
        } else {
            printf("%-22s -> incorrecte\n", expr);
        }
    }
}


/*
    Exercice 8 - Une file avec une liste

    Une file d'entiers sans limite de taille.
    - Structure File : pointeurs vers la tête et la queue.
    - enfiler ajoute en queue en O(1), defiler retire en tête.
    - libererFile libère tout.
*/

void initFile(File *f) {
    f->tete = NULL;
    f->queue = NULL;
}

int enfiler(File *f, int v) {

    Noeud *n = malloc(sizeof *n);

    if (n == NULL) {
        return 0;
    }

    n->valeur = v;
    n->suivant = NULL;

    // grâce au pointeur queue, je n'ai pas besoin de parcourir toute la liste : c'est O(1)
    if (f->queue == NULL) {
        f->tete = n;            // file vide : le nouveau est à la fois le premier...
    } else {
        f->queue->suivant = n;  // sinon je l'accroche derrière le dernier
    }

    f->queue = n;               // ...et dans tous les cas il devient le dernier

    return 1;
}

int defiler(File *f, int *v) {

    Noeud *premier = f->tete;

    if (premier == NULL) {
        return 0;   // file vide
    }

    *v = premier->valeur;
    f->tete = premier->suivant;

    // si je viens de retirer le dernier, la queue pointerait encore sur un nœud libéré
    if (f->tete == NULL) {
        f->queue = NULL;
    }

    free(premier);
    return 1;
}

void libererFile(File *f) {

    libererListe(&f->tete);   // une file, c'est une liste : je réutilise l'exercice 4
    f->queue = NULL;
}

void testFile(void) {

    File f;
    int v;

    initFile(&f);

    printf("Enfile 1 2 3\n");
    enfiler(&f, 1);
    enfiler(&f, 2);
    enfiler(&f, 3);

    // le premier entré sort en premier : 1 2 3
    printf("Defile :");
    while (defiler(&f, &v)) {
        printf(" %d", v);
    }
    printf("\n");

    libererFile(&f);
}


/*
    Exercice 9 - Simulateur d'impression

    Une imprimante réseau traite les documents dans l'ordre d'arrivée.
    - Chaque travail : nom du document, nombre de pages.
    - Un menu : ajouter un travail, imprimer le suivant, afficher la file.
    - Affiche le nombre total de pages en attente.

    C'est la file de l'exercice 8, sauf qu'un nœud contient un document
    et un nombre de pages au lieu d'un entier.
*/

int ajouterTravail(FileImpression *f, const char *document, int pages) {

    Travail *t = malloc(sizeof *t);

    if (t == NULL) {
        return 0;
    }

    // strncpy + '\0' à la main : un nom trop long est coupé au lieu de déborder
    strncpy(t->document, document, sizeof t->document - 1);
    t->document[sizeof t->document - 1] = '\0';
    t->pages = pages;
    t->suivant = NULL;

    if (f->queue == NULL) {
        f->tete = t;
    } else {
        f->queue->suivant = t;
    }

    f->queue = t;

    return 1;
}

void imprimerSuivant(FileImpression *f) {

    Travail *t = f->tete;

    if (t == NULL) {
        printf("Rien a imprimer.\n");
        return;
    }

    printf("Impression de %s...\n", t->document);

    f->tete = t->suivant;
    if (f->tete == NULL) {
        f->queue = NULL;
    }

    free(t);
}

void afficherFileImpression(const FileImpression *f) {

    int total = 0;

    if (f->tete == NULL) {
        printf("File vide.\n");
        return;
    }

    printf("File : ");

    for (const Travail *t = f->tete; t != NULL; t = t->suivant) {

        printf("%s (%d p.)", t->document, t->pages);

        if (t->suivant != NULL) {
            printf(" -> ");
        }

        total += t->pages;   // je compte les pages en même temps que j'affiche
    }

    printf("\nEn attente : %d pages\n", total);
}

void simulateurImpression(void) {

    FileImpression f = { NULL, NULL };
    char document[32];
    int pages;
    int choix;

    do {

        printf("\n--- Imprimante ---\n");
        printf("1. Ajouter un travail\n");
        printf("2. Imprimer le suivant\n");
        printf("3. Afficher la file\n");
        printf("0. Retour\n");
        printf("Choix : ");

        if (scanf("%d", &choix) != 1) {
            choix = -1;
        }
        viderBuffer();

        switch (choix) {

            case 1:
                printf("Document : ");
                if (fgets(document, sizeof document, stdin) == NULL) {
                    break;
                }
                document[strcspn(document, "\n")] = '\0';

                printf("Pages : ");
                if (scanf("%d", &pages) != 1 || pages <= 0) {
                    printf("Nombre de pages invalide.\n");
                    viderBuffer();
                    break;
                }
                viderBuffer();

                if (!ajouterTravail(&f, document, pages)) {
                    printf("Plus de memoire.\n");
                }
                break;

            case 2: imprimerSuivant(&f); break;
            case 3: afficherFileImpression(&f); break;
            case 0: break;
            default: printf("Choix invalide.\n");
        }

    } while (choix != 0);

    // je vide ce qui reste dans la file avant de revenir au menu, sinon ASan me signale une fuite
    while (f.tete != NULL) {
        Travail *suivant = f.tete->suivant;
        free(f.tete);
        f.tete = suivant;
    }
}
