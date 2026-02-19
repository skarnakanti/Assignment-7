// stats.c
#include <stdio.h>
#include <stdlib.h>

// Comparison function for qsort
int compare(const void * a, const void * b) {
    return ( *(int*)a - *(int*)b );
}

// Calculate Mean
double calculate_mean(int* arr, int size) {
    double sum = 0;
    for (int i = 0; i < size; i++) {
        sum += arr[i];
    }
    return sum / size;
}

// Calculate Median (Uses manual memory allocation to avoid mutating original array)
double calculate_median(int* arr, int size) {
    int* temp_arr = (int*)malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        temp_arr[i] = arr[i];
    }
    
    qsort(temp_arr, size, sizeof(int), compare);
    
    double median;
    if (size % 2 == 0) {
        median = (temp_arr[size / 2 - 1] + temp_arr[size / 2]) / 2.0;
    } else {
        median = temp_arr[size / 2];
    }
    
    free(temp_arr); // Managing memory manually
    return median;
}

// Calculate Mode
void print_mode(int* arr, int size) {
    int max_count = 0;
    
    // First pass: find the maximum frequency
    for (int i = 0; i < size; i++) {
        int count = 0;
        for (int j = 0; j < size; j++) {
            if (arr[j] == arr[i]) count++;
        }
        if (count > max_count) max_count = count;
    }
    
    // Second pass: print the modes (avoids duplicates using a simple check)
    printf("Mode: ");
    int* printed = (int*)calloc(size, sizeof(int));
    for (int i = 0; i < size; i++) {
        int count = 0;
        for (int j = 0; j < size; j++) {
            if (arr[j] == arr[i]) count++;
        }
        if (count == max_count && !printed[i]) {
            printf("%d ", arr[i]);
            // Mark all instances of this mode as printed
            for (int k = 0; k < size; k++) {
                if (arr[k] == arr[i]) printed[k] = 1;
            }
        }
    }
    printf("\n");
    free(printed);
}

int main() {
    int data[] = {4, 1, 2, 2, 3, 4, 4, 5};
    int size = sizeof(data) / sizeof(data[0]);

    printf("Data: ");
    for(int i = 0; i < size; i++) printf("%d ", data[i]);
    printf("\n");

    printf("Mean: %.2f\n", calculate_mean(data, size));
    printf("Median: %.2f\n", calculate_median(data, size));
    print_mode(data, size);

    return 0;
}