#include <stdio.h>
#include <stdlib.h>

struct nod {
    int val;
    struct nod *next;
};

struct nod *creareLista(int n) {
    struct nod *cap = NULL, *crt = NULL, *nou;
    int i;

    for (i = 0; i < n; i++) {
        nou = (struct nod *)malloc(sizeof(struct nod));
        if (nou == NULL) {
            printf("Eroare la alocare\n");
            exit(1);
        }
        printf("Element %d: ", i + 1);
        scanf("%d", &nou->val);
        nou->next = NULL;

        if (cap == NULL) {
            cap = nou;
            crt = nou;
        } else {
            crt->next = nou;
            crt = nou;
        }
    }

    return cap;
}

void afisare(struct nod *cap) {
    struct nod *crt = cap;
    while (crt != NULL) {
        printf("%d ", crt->val);
        crt = crt->next;
    }
    printf("\n");
}

void sterge6(struct nod *cap) {
    struct nod *crt, *aux;

    if (cap == NULL) {
        return;
    }

    if (cap->val == 6) {
        printf("Valoarea 6 este chiar primul element, nu se sterge.\n");
        return;
    }

    crt = cap;
    while (crt->next != NULL) {
        if (crt->next->val == 6) {
            aux = crt->next;
            crt->next = aux->next;
            free(aux);
            printf("Elementul cu valoarea 6 a fost eliminat.\n");
            return;
        }
        crt = crt->next;
    }

    printf("Valoarea 6 nu a fost gasita in lista.\n");
}

void inserarePoz3(struct nod *cap, int x) {
    struct nod *nou, *crt;

    if (cap == NULL || cap->next == NULL) {
        printf("Lista nu are cel putin 2 elemente.\n");
        return;
    }

    nou = (struct nod *)malloc(sizeof(struct nod));
    if (nou == NULL) {
        printf("Eroare la alocare\n");
        exit(1);
    }
    nou->val = x;

    crt = cap->next;
    nou->next = crt->next;
    crt->next = nou;
}

struct nod *inserareInceput(struct nod *cap, int x) {
    struct nod *nou;

    nou = (struct nod *)malloc(sizeof(struct nod));
    if (nou == NULL) {
        printf("Eroare la alocare\n");
        exit(1);
    }
    nou->val = x;
    nou->next = cap;

    return nou;
}

int main() {
    struct nod *cap, *aux;
    int n, x, y;

    printf("Numar elemente: ");
    scanf("%d", &n);

    cap = creareLista(n);

    printf("Lista initiala: ");
    afisare(cap);

    sterge6(cap);
    printf("Dupa cerinta a): ");
    afisare(cap);

    printf("Element de inserat pe pozitia 3: ");
    scanf("%d", &x);
    inserarePoz3(cap, x);
    printf("Dupa cerinta b): ");
    afisare(cap);

    printf("Element de inserat la inceput: ");
    scanf("%d", &y);
    cap = inserareInceput(cap, y);
    printf("Dupa cerinta c): ");
    afisare(cap);

    while (cap != NULL) {
        aux = cap;
        cap = cap->next;
        free(aux);
    }

    return 0;
}
