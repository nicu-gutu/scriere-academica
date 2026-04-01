#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>


#define BIG_RAND() (((rand() << 15) | rand()))

void generate_data(FILE *f, const char *tip, int n, int list_count) {
    fprintf(f, "%s %d %d\n", tip, n, list_count);

    int *arr = (int *)malloc(n * sizeof(int));
    if (arr == NULL) {
        return;
    }

    for (int l = 0; l < list_count; l++) {
        if (strcmp(tip, "RANDOM") == 0) {
            for (int i = 0; i < n; i++) arr[i] = BIG_RAND() % 1000001;
        } 
        else if (strcmp(tip, "SORTAT") == 0) {
            for (int i = 0; i < n; i++) arr[i] = i + 1;
        } 
        else if (strcmp(tip, "INVERS") == 0) {
            for (int i = 0; i < n; i++) arr[i] = n - i;
        } 
        else if (strcmp(tip, "APROAPE") == 0) {
            for (int i = 0; i < n; i++) arr[i] = i + 1;
        
            int swap_count = (n * 5) / 100; 
            for (int i = 0; i < swap_count; i++) {
                
                int idx1 = BIG_RAND() % n;
                int idx2 = BIG_RAND() % n;
                int temp = arr[idx1];
                arr[idx1] = arr[idx2];
                arr[idx2] = temp;
            }
        } 
        else if (strcmp(tip, "PLAT") == 0) {
            for (int i = 0; i < n; i++) arr[i] = rand() % 5;
        }

        
        for (int i = 0; i < n; i++) {
            fprintf(f, "%d ", arr[i]);
        }
        fprintf(f, "\n");
    }

    free(arr);
}

int main() {
    FILE *f = fopen("date_test.txt", "w");
    if (f == NULL) {
        return 1;
    }

    srand((unsigned int)time(NULL));

    
    int small_dim[] = {10, 20, 50, 100};
    for (int i = 0; i < 4; i++) {
        int n = small_dim[i];
        int list_count = 10000;

        generate_data(f, "RANDOM", n, list_count);
        generate_data(f, "SORTAT", n, list_count);
        generate_data(f, "INVERS", n, list_count);
        generate_data(f, "APROAPE", n, list_count);
        generate_data(f, "PLAT", n, list_count);
    }

    
    int big_dim[] = {1000, 10000, 100000}; 
    for (int i = 0; i < 3; i++) {
        int n = big_dim[i];
        int list_count = 1;

        generate_data(f, "RANDOM", n, list_count);
        generate_data(f, "SORTAT", n, list_count);
        generate_data(f, "INVERS", n, list_count);
        generate_data(f, "APROAPE", n, list_count);
        generate_data(f, "PLAT", n, list_count);
    }

    fclose(f);
    printf("Data generated\n");
    return 0;
}