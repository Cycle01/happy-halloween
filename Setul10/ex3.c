#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct nod {
    char cuv[15];
    struct nod *next;
};

int main() {
    struct nod *cap = NULL, *crt = NULL, *nou, *aux;
    int n, i;
    char fraza[500] = "";

    printf("Numar cuvinte: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        nou = (struct nod *)malloc(sizeof(struct nod));
        if (nou == NULL) {
            printf("Eroare la alocare\n");
            exit(1);
        }
        printf("Cuvant %d: ", i + 1);
        scanf("%s", nou->cuv);
        nou->next = NULL;

        if (cap == NULL) {
            cap = nou;
            crt = nou;
        } else {
            crt->next = nou;
            crt = nou;
        }
    }

    printf("Continutul listei:\n");
    crt = cap;
    while (crt != NULL) {
        printf("%s\n", crt->cuv);
        crt = crt->next;
    }

    crt = cap;
    while (crt != NULL) {
        strcat(fraza, crt->cuv);
        if (crt->next != NULL) {
            strcat(fraza, " ");
        }
        crt = crt->next;
    }

    printf("Fraza construita: %s\n", fraza);

    while (cap != NULL) {
        aux = cap;
        cap = cap->next;
        free(aux);
    }

    return 0;
}
