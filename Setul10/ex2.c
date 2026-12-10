#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct nod {
    char nume[30];
    int varsta;
    struct nod *next;
};

int main() {
    struct nod *cap = NULL, *crt = NULL, *nou, *aux;
    int n, i, gasit = 0;

    printf("Numar persoane: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        nou = (struct nod *)malloc(sizeof(struct nod));
        if (nou == NULL) {
            printf("Eroare la alocare\n");
            exit(1);
        }
        printf("Nume persoana %d: ", i + 1);
        scanf("%s", nou->nume);
        printf("Varsta persoana %d: ", i + 1);
        scanf("%d", &nou->varsta);
        nou->next = NULL;

        if (cap == NULL) {
            cap = nou;
            crt = nou;
        } else {
            crt->next = nou;
            crt = nou;
        }
    }

    crt = cap;
    while (crt != NULL) {
        if (strcmp(crt->nume, "George") == 0 && crt->varsta == 19) {
            gasit = 1;
            if (crt->next == NULL) {
                printf("George (19 ani) este ultimul element din lista.\n");
            } else {
                if (crt->next->varsta < crt->varsta) {
                    printf("Urmatoarea persoana (%s, %d ani) este mai tanara.\n", crt->next->nume, crt->next->varsta);
                } else {
                    printf("Urmatoarea persoana (%s, %d ani) NU este mai tanara.\n", crt->next->nume, crt->next->varsta);
                }
            }
            break;
        }
        crt = crt->next;
    }

    if (gasit == 0) {
        printf("George cu varsta de 19 ani nu a fost gasit in lista.\n");
    }

    while (cap != NULL) {
        aux = cap;
        cap = cap->next;
        free(aux);
    }

    return 0;
}
