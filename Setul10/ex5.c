#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct nod {
    char nume[21];
    int nr_matricol;
    int cod_materie[3];
    float medie_materie[3];
    struct nod *next;
};

float medieStudent(struct nod *s) {
    return (s->medie_materie[0] + s->medie_materie[1] + s->medie_materie[2]) / 3.0f;
}

struct nod *citireStudent() {
    struct nod *nou;
    int j;

    nou = (struct nod *)malloc(sizeof(struct nod));
    if (nou == NULL) {
        printf("Eroare la alocare\n");
        exit(1);
    }

    printf("Nume: ");
    scanf("%s", nou->nume);
    printf("Nr matricol: ");
    scanf("%d", &nou->nr_matricol);

    for (j = 0; j < 3; j++) {
        printf("Cod materie %d: ", j + 1);
        scanf("%d", &nou->cod_materie[j]);
        printf("Medie materie %d: ", j + 1);
        scanf("%f", &nou->medie_materie[j]);
    }

    nou->next = NULL;
    return nou;
}

int main() {
    struct nod *cap = NULL, *crt = NULL, *nou, *prev, *aux, *premiant;
    int n, i, nr = 0, k;
    float suma = 0, maxMedie, m;

    printf("Numar studenti: ");
    scanf("%d", &n);

    printf("Introduceti studentii in ordine alfabetica:\n");
    for (i = 0; i < n; i++) {
        printf("\nStudent %d:\n", i + 1);
        nou = citireStudent();

        if (cap == NULL) {
            cap = nou;
            crt = nou;
        } else {
            crt->next = nou;
            crt = nou;
        }
    }

    if (cap != NULL) {
        crt = cap;
        while (crt != NULL) {
            suma = suma + medieStudent(crt);
            nr++;
            crt = crt->next;
        }
        printf("\na) Media generala a grupei: %.2f\n", suma / nr);

        premiant = cap;
        maxMedie = medieStudent(cap);
        crt = cap->next;
        while (crt != NULL) {
            m = medieStudent(crt);
            if (m > maxMedie) {
                maxMedie = m;
                premiant = crt;
            }
            crt = crt->next;
        }
        printf("b) Premiantul grupei: %s (nr matricol: %d, medie: %.2f)\n", premiant->nume, premiant->nr_matricol, maxMedie);
    }

    printf("\nc) Introduceti datele studentului transferat:\n");
    nou = citireStudent();

    if (cap == NULL) {
        cap = nou;
    } else {
        crt = cap;
        while (crt->next != NULL) {
            crt = crt->next;
        }
        crt->next = nou;

        prev = crt;
        prev->next = NULL;

        if (strcmp(nou->nume, cap->nume) < 0) {
            nou->next = cap;
            cap = nou;
        } else {
            crt = cap;
            while (crt->next != NULL && strcmp(crt->next->nume, nou->nume) < 0) {
                crt = crt->next;
            }
            nou->next = crt->next;
            crt->next = nou;
        }
    }

    printf("Lista actualizata (catalog final):\n");
    crt = cap;
    while (crt != NULL) {
        printf("%s\n", crt->nume);
        crt = crt->next;
    }

    if (cap != NULL && cap->next != NULL && cap->next->next != NULL) {
        crt = cap->next;
        aux = crt->next;
        crt->next = aux->next;
        free(aux);
        printf("\nd) Al treilea student a fost eliminat.\n");
    } else {
        printf("\nd) Lista nu are cel putin 3 studenti.\n");
    }

    printf("Primele 4 componente ale listei:\n");
    crt = cap;
    k = 0;
    while (crt != NULL && k < 4) {
        printf("%d. %s (nr matricol: %d)\n", k + 1, crt->nume, crt->nr_matricol);
        crt = crt->next;
        k++;
    }

    while (cap != NULL) {
        aux = cap;
        cap = cap->next;
        free(aux);
    }

    return 0;
}
