#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// ==========================================
// 1. FUNCȚIILE DE GENERARE A DATELOR
// ==========================================
void genereazaAleator(int arr[], int n) {
    for (int i = 0; i < n; i++) arr[i] = rand() % 1000000;
}

void genereazaSortat(int arr[], int n) {
    for (int i = 0; i < n; i++) arr[i] = i;
}

void genereazaInversSortat(int arr[], int n) {
    for (int i = 0; i < n; i++) arr[i] = n - i;
}

void genereazaAproapeSortat(int arr[], int n) {
    // Întâi o sortăm perfect
    for (int i = 0; i < n; i++) arr[i] = i;
    
    // Inversăm ~5% din elemente
    int amestecari = (n * 5) / 100;
    if (amestecari == 0) amestecari = 1;
    
    for (int k = 0; k < amestecari; k++) {
        int i = rand() % n;
        int j = rand() % n;
        int temp = arr[i]; arr[i] = arr[j]; arr[j] = temp;
    }
}

void genereazaPlat(int arr[], int n) {
    // Listă lungă, dar cu doar 5 valori distincte (0, 1, 2, 3 sau 4)
    for (int i = 0; i < n; i++) arr[i] = rand() % 5;
}

// ==========================================
// 2. FUNCȚIA DE SCRIERE ÎN FIȘIER
// ==========================================
void scrieInFisier(FILE *f, const char* tip, int n, int id, int arr[]) {
    // Scriem un antet (header) ca să știm ce citim mai târziu
    // Format: TIP_LISTA NUMAR_ELEMENTE ID_REPETARE
    fprintf(f, "%s %d %d\n", tip, n, id);
    
    // Scriem elementele pe un singur rând, separate de spațiu
    for (int i = 0; i < n; i++) {
        fprintf(f, "%d ", arr[i]);
    }
    fprintf(f, "\n"); // Trecem la rândul următor pentru următoarea listă
}

// ==========================================
// 3. MAIN - MOTORUL DE GENERARE
// ==========================================
int main() {
    srand(time(NULL));

    // Deschidem fișierul uriaș în care vom pune toate datele
    FILE *f = fopen("date_test_complete.txt", "w");
    if (f == NULL) {
        printf("Eroare la crearea fisierului!\n");
        return 1;
    }

    printf("Se genereaza fisierul... Acest proces poate dura cateva minute!\n");

    // Definim mărimile dorite
    int marimi[] = {10, 20, 50, 100, 1000, 10000, 100000};
    int nr_marimi = 7; // CORECRAT: Sunt 7 elemente in vector, nu 8!

    for (int m = 0; m < nr_marimi; m++) {
        int n = marimi[m];
        
        // --- LOGICA NOUĂ PENTRU REPETĂRI ---
        int repetari;
        if (n <= 50) repetari = 100000;       // Liste foarte mici: 100.000 repetări
        else if (n == 100) repetari = 10000;  // Liste mici: 10.000 repetări
        else if (n == 1000) repetari = 100;   // Liste medii: 100 repetări
        else repetari = 1;                    // Liste mari (>= 10.000): O singură dată
        // -----------------------------------
        
        printf("-> Generez liste pentru N = %d (repetari: %d)...\n", n, repetari);

        // Alocăm memoria O SINGURĂ DATĂ pentru mărimea curentă
        int *buffer = (int *)malloc(n * sizeof(int));
        if (buffer == NULL) {
            printf("Eroare de alocare memorie pt N = %d!\n", n);
            break;
        }

        // Generăm și scriem pe rând toate cele 5 tipuri
        for (int r = 1; r <= repetari; r++) {
            
            genereazaAleator(buffer, n);
            scrieInFisier(f, "ALEATOR", n, r, buffer);

            genereazaSortat(buffer, n);
            scrieInFisier(f, "SORTAT", n, r, buffer);

            genereazaInversSortat(buffer, n);
            scrieInFisier(f, "INVERS", n, r, buffer);

            genereazaAproapeSortat(buffer, n);
            scrieInFisier(f, "APROAPE", n, r, buffer);

            genereazaPlat(buffer, n);
            scrieInFisier(f, "PLAT", n, r, buffer);
        }

        free(buffer); // Eliberăm memoria înainte să trecem la o dimensiune mai mare
    }

    fclose(f);
    printf("\nSUCCES! Toate datele au fost generate in 'date_test_complete.txt'.\n");

    return 0;
}