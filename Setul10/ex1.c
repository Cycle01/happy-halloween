#include <stdio.h>
#include <stdlib.h>

struct nod {
    int val;
    struct nod *next;
};

int main() {
    struct nod *cap = NULL, *crt = NULL, *nou, *aux;
    int n, i;

    printf("Numar elemente: ");
    scanf("%d", &n);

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

    while (cap != NULL && cap->val % 2 == 0) {
        aux = cap;
        cap = cap->next;
        free(aux);
    }

    if (cap != NULL) {
        crt = cap;
        while (crt->next != NULL) {
            if (crt->next->val % 2 == 0) {
                aux = crt->next;
                crt->next = aux->next;
                free(aux);
            } else {
                crt = crt->next;
            }
        }
    }

    printf("Lista fara elemente pare: ");
    if (cap == NULL) {
        printf("lista este goala");
    } else {
        crt = cap;
        while (crt != NULL) {
            printf("%d ", crt->val);
            crt = crt->next;
        }
    }
    printf("\n");

    while (cap != NULL) {
        aux = cap;
        cap = cap->next;
        free(aux);
    }

    return 0;
}
