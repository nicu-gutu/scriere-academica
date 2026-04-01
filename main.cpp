#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <chrono> 

using namespace std;

typedef void (*SortFunction)(int[], int);

void bubble_sort(int arr[], int n) {
  int temp;
  bool sorted;
  for (int i = 0; i < n - 1; i++) {
    sorted = false;
    for (int j = 0; j < n - i - 1; j++) {
      if (arr[j] > arr[j + 1]) {
        temp = arr[j];
        arr[j] = arr[j + 1];
        arr[j + 1] = temp;
        sorted = true;
      }
    }
    if (!sorted) {
      break;
    }
  }
}

void insertion_sort(int arr[], int n) {
  for (int i = 1; i < n; i++) {
    int key = arr[i];
    int j = i - 1;
    while (j >= 0 && arr[j] > key) {
      arr[j + 1] = arr[j];
      j = j - 1;
    }
    arr[j + 1] = key;
  }
}


void selection_sort(int arr[], int n) {
  for (int i = 0; i < n - 1; i++) {
    int min_idx = i;
    for (int j = i + 1; j < n; j++) {
      if (arr[j] < arr[min_idx]) {
        min_idx = j;
      }
    }
    
    if (min_idx != i) {
      int temp = arr[min_idx];
      arr[min_idx] = arr[i];
      arr[i] = temp;
    }
  }
}


void quick_sort_recursive(int arr[], int low, int high) {
  if (low >= high) {
    return;
  }

  int pivot = arr[low + (high - low) / 2];
  int i = low - 1;
  int j = high + 1;

  while (true) {
    do { i++; } while (arr[i] < pivot);
    do { j--; } while (arr[j] > pivot);
    
    if (i >= j) {
      break;
    }
    
    int temp = arr[i];
    arr[i] = arr[j];
    arr[j] = temp;
  }

  quick_sort_recursive(arr, low, j);
  quick_sort_recursive(arr, j + 1, high);
}

void quick_sort(int arr[], int n) {
  if (n > 1) {
    quick_sort_recursive(arr, 0, n - 1);
  }
}

void merge(int arr[], int temp[], int left, int mid, int right) {
  int i = left;
  int j = mid + 1;
  int k = left;

  while (i <= mid && j <= right) {
    if (arr[i] <= arr[j]) {
      temp[k++] = arr[i++];
    } else {
      temp[k++] = arr[j++];
    }
  }

  while (i <= mid) {
    temp[k++] = arr[i++];
  }

  while (j <= right) {
    temp[k++] = arr[j++];
  }

  for (i = left; i <= right; i++) {
    arr[i] = temp[i];
  }
}

void merge_sort_recursive(int arr[], int temp[], int left, int right) {
  if (left < right) {
    int mid = left + (right - left) / 2;
    merge_sort_recursive(arr, temp, left, mid);
    merge_sort_recursive(arr, temp, mid + 1, right);

    merge(arr, temp, left, mid, right);
  }
}

void merge_sort(int arr[], int n) {
  if (n <= 1) return;
  
  int *temp = (int *)malloc(n * sizeof(int));
  if (temp != NULL) {
    merge_sort_recursive(arr, temp, 0, n - 1);
    free(temp);
  }
}

void heapify(int arr[], int n, int i) {
  int largest = i;
  int left = 2 * i + 1;
  int right = 2 * i + 2;

  if (left < n && arr[left] > arr[largest]) {
    largest = left;
  }

  if (right < n && arr[right] > arr[largest]) {
    largest = right;
  }

  if (largest != i) {
    int temp = arr[i];
    arr[i] = arr[largest];
    arr[largest] = temp;
    heapify(arr, n, largest);
  }
}

void heap_sort(int arr[], int n) {
  for (int i = n / 2 - 1; i >= 0; i--) {
    heapify(arr, n, i);
  }

  for (int i = n - 1; i > 0; i--) {
    int temp = arr[0];
    arr[0] = arr[i];
    arr[i] = temp;

    heapify(arr, i, 0);
  }
}


void run_benchmark(const char* algo_name, SortFunction sort_func, const char* filename) {
  FILE *f = fopen(filename, "r");

  printf("=== %s ===\n\n", algo_name);
  printf("%-10s | %-10s | %-12s | %s\n", "Tip Lista", "Dimensiune", "Numar Liste", "Timp Total Bloc");
  printf("--------------------------------------------------------------\n");

  char type[20];
  int n, list_count;

  
  while (fscanf(f, "%19s %d %d", type, &n, &list_count) == 3) {
    int **lists = (int **)malloc(list_count * sizeof(int *));
    for (int l = 0; l < list_count; l++) {
      lists[l] = (int *)malloc(n * sizeof(int));
      for (int i = 0; i < n; i++) {
        fscanf(f, "%d", &lists[l][i]);
      }
    }
    
    auto start = chrono::high_resolution_clock::now();
    
    for (int l = 0; l < list_count; l++) {
      sort_func(lists[l], n); 
    }
    
    auto end = chrono::high_resolution_clock::now();
    
    chrono::duration<double> diff = end - start;
    double total_time = diff.count();
    
    if (total_time >= 1.0) {
      printf("%-10s | %10d | %12d | %.4f s\n", type, n, list_count, total_time);
    } 
    else if (total_time >= 0.001) {
      printf("%-10s | %10d | %12d | %.2f ms\n", type, n, list_count, total_time * 1e3);
    } 
    else if (total_time >= 0.000001) {
      printf("%-10s | %10d | %12d | %.2f us\n", type, n, list_count, total_time * 1e6);
    } 
    else {
      printf("%-10s | %10d | %12d | %.0f ns\n", type, n, list_count, total_time * 1e9);
    }

    for (int l = 0; l < list_count; l++) {
      free(lists[l]);
    }
    free(lists);
  }

  fclose(f);
  printf("\n");
}

int main() {
  const char* data_file = "date_test.txt";

  run_benchmark("BUBBLE SORT", bubble_sort, data_file);
  run_benchmark("INSERTION SORT", insertion_sort, data_file);
  run_benchmark("SELECTION SORT", selection_sort, data_file);
  run_benchmark("QUICK SORT", quick_sort, data_file);
  run_benchmark("MERGE SORT", merge_sort, data_file);
  run_benchmark("HEAP SORT", heap_sort, data_file);


  printf("\n\n========================================================\n");
  printf("Benchmarkul a fost rulat");
  return 0;
}