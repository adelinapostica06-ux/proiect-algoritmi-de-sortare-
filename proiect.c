#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

void bubbleSort(int arr[], int n) {
    int temp, swapped;
    for (int i = 0; i < n - 1; i++) {
        swapped = 0;
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                temp = arr[j]; arr[j] = arr[j + 1]; arr[j + 1] = temp;
                swapped = 1;
            }
        }
        if (swapped == 0) break;
    }
}

void selectionSort(int arr[], int n) {
    int min_idx, temp;
    for (int i = 0; i < n - 1; i++) {
        min_idx = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[min_idx]) min_idx = j;
        }
        if (min_idx != i) {
            temp = arr[min_idx]; arr[min_idx] = arr[i]; arr[i] = temp;
        }
    }
}

void insertionSort(int arr[], int n) {
    int key, j;
    for (int i = 1; i < n; i++) {
        key = arr[i]; j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j]; j = j - 1;
        }
        arr[j + 1] = key;
    }
}

void merge(int arr[], int left, int mid, int right) {
    int i, j, k;
    int n1 = mid - left + 1; int n2 = right - mid;
    int *L = (int *)malloc(n1 * sizeof(int)); int *R = (int *)malloc(n2 * sizeof(int));
    for (i = 0; i < n1; i++) L[i] = arr[left + i];
    for (j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];
    i = 0; j = 0; k = left;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) { arr[k] = L[i]; i++; } else { arr[k] = R[j]; j++; }
        k++;
    }
    while (i < n1) { arr[k] = L[i]; i++; k++; }
    while (j < n2) { arr[k] = R[j]; j++; k++; }
    free(L); free(R);
}

void mergeSort(int arr[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSort(arr, left, mid); mergeSort(arr, mid + 1, right); merge(arr, left, mid, right);
    }
}


double testeaza_algoritm(int id_alg, int n, int original[]) {
    int *copie = (int *)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) copie[i] = original[i];

    struct timespec start, end;
    
    clock_gettime(CLOCK_MONOTONIC, &start);
    
    if (id_alg == 0) bubbleSort(copie, n);
    else if (id_alg == 1) selectionSort(copie, n);
    else if (id_alg == 2) insertionSort(copie, n);
    else if (id_alg == 3) mergeSort(copie, 0, n - 1);
    
    clock_gettime(CLOCK_MONOTONIC, &end);

    free(copie);

    double durata = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
    
      if (durata <= 0.0) durata = 1e-9; 
    
    return durata;
}

int get_type_index(const char* tip) {
    if (strcmp(tip, "ALEATOR") == 0) return 0;
    if (strcmp(tip, "SORTAT") == 0) return 1;
    if (strcmp(tip, "INVERS") == 0) return 2;
    if (strcmp(tip, "APROAPE") == 0) return 3;
    if (strcmp(tip, "PLAT") == 0) return 4;
    return 0;
}

const char* nume_algoritmi[] = {"Bubble Sort", "Selection Sort", "Insertion Sort", "Merge Sort"};
const char* nume_tipuri[] = {"ALEATOR", "SORTAT", "INVERS", "APROAPE", "PLAT"};

double sum_time[4][5] = {0};
int count_liste[4][5] = {0};

void afiseaza_si_salveaza_raport_algoritm(int id_alg, int n, FILE *f_csv) {
    for (int t = 0; t < 5; t++) {
        if (count_liste[id_alg][t] > 0) {
            double timp_mediu = sum_time[id_alg][t] / count_liste[id_alg][t];
            printf("Dimensiune: %-7d | Tip: %-8s | Testate: %-7d | Timp mediu: %.10f sec\n", 
                   n, nume_tipuri[t], count_liste[id_alg][t], timp_mediu);
            
            if (f_csv != NULL)
                fprintf(f_csv, "%s,%s,%d,%d,%.10f\n", nume_algoritmi[id_alg], nume_tipuri[t], n, count_liste[id_alg][t], timp_mediu);
        }
    }
    for(int t = 0; t < 5; t++) {
        sum_time[id_alg][t] = 0;
        count_liste[id_alg][t] = 0;
    }
}

int main() {
    FILE *f_out = fopen("rezultate_finale.csv", "w");
    if (f_out != NULL) {
        fprintf(f_out, "Algoritm,Tip Lista,Dimensiune,Liste Testate,Timp Mediu\n");
    }

    printf(" Calcularea timpului de executie \n");

    for (int alg_idx = 0; alg_idx < 4; alg_idx++) {
        
        FILE *f_in = fopen("date_test_complete.txt", "r");
        if (f_in == NULL) {
            printf(" Fisierul 'date_test_complete.txt' nu poate fi gasit. \n");
            return 1;
        }

        printf("\n=================================================================\n");
        printf(" Rezultatul algoritmului: %s\n", nume_algoritmi[alg_idx]);
        printf("=================================================================\n");

        char tip_lista[50];
        int n, id_lista;
        int last_n = -1;

        while (fscanf(f_in, "%s %d %d", tip_lista, &n, &id_lista) == 3) {
            if (n != last_n && last_n != -1) {
                afiseaza_si_salveaza_raport_algoritm(alg_idx, last_n, f_out);
            }
            last_n = n;

            int *lista_test = (int *)malloc(n * sizeof(int));
            for (int i = 0; i < n; i++) fscanf(f_in, "%d", &lista_test[i]);

            double durata = testeaza_algoritm(alg_idx, n, lista_test);
            int t_idx = get_type_index(tip_lista);
            sum_time[alg_idx][t_idx] += durata;
            count_liste[alg_idx][t_idx]++;

            free(lista_test);
        }

        if (last_n != -1) {
            afiseaza_si_salveaza_raport_algoritm(alg_idx, last_n, f_out);
        }

        fclose(f_in);
    }

    if (f_out != NULL) fclose(f_out);
    printf("\n=================================================================\n");
    printf(" program finalizat \n");

    return 0;
}