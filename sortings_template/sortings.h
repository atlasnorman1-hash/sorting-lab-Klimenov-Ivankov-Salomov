#pragma once
#include <time.h>
#include <stdio.h>
#include <stdlib.h>


int* generateArray(int arraySize) {
    srand((unsigned int)time(NULL));          
    int* arrTemp = (int*)malloc(arraySize * sizeof(int));
    if (arrTemp == NULL) return NULL;         
    for (int i = 0; i < arraySize; i++) {
        arrTemp[i] = rand() % 100;
    }
    return arrTemp;
}

void copyArray(int* baseArray, int* currentArray, int size) {
    for (int i = 0; i < size; i++) {
        currentArray[i] = baseArray[i];
    }
}


void printArray(int* array, int arraySize) {
    for (int i = 0; i < arraySize; i++) {
        printf("%d: %d\n", i, array[i]);
    }
}

void printTable(char** names, double* times) {
    printf("\n==================== RESULTS ====================\n");
    printf("%-25s | %-15s\n", "Sorting algorithm", "Time (seconds)");
    printf("------------------------------------------------\n");
    for (int i = 0; i < 5; i++) {               
        printf("%-25s | %.6f\n", names[i], times[i]);
    }
    printf("================================================\n\n");
}


void saveResults(char** names, double* times, const char* fileName) {
    FILE* file = fopen(fileName, "w");           
    if (file == NULL) {                          
        printf("Error: cannot open file %s\n", fileName);
        return;
    }
    fprintf(file, "%-25s | %-15s\n", "Sorting algorithm", "Time (seconds)");
    fprintf(file, "------------------------------------------------\n");
    for (int i = 0; i < 5; i++) {
        fprintf(file, "%-25s | %.6f\n", names[i], times[i]);
    }
    fclose(file);                              
    printf("Results saved to %s\n", fileName);
}




void bubbleSort(int* array, int arraySize) {
    for (int i = 0; i < arraySize - 1; i++) {           
        int swapped = 0;                                  
        for (int j = 0; j < arraySize - 1 - i; j++) {    
            if (array[j] > array[j + 1]) {               
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
                swapped = 1;
            }
        }
        if (!swapped) break;                           
    }
}


void merge(int* arr, int left, int mid, int right) {
    int n1 = mid - left + 1;                 
    int n2 = right - mid;                     
    int* L = (int*)malloc(n1 * sizeof(int));  
    int* R = (int*)malloc(n2 * sizeof(int));  

    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];
	int i = 0, j = 0, k = left;               
    while (i < n1 && j < n2) {                
        if (L[i] <= R[j]) {                  
            arr[k] = L[i]; i++;
        }
        else {
            arr[k] = R[j]; j++;
        }
        k++;
    }
    while (i < n1) { arr[k] = L[i]; i++; k++; }  
    while (j < n2) { arr[k] = R[j]; j++; k++; }  

    free(L); free(R);                        
}

void mergeSortRecHelper(int* array, int left, int right) {
    if (left < right) {                                 
        int mid = left + (right - left) / 2;              
        mergeSortRecHelper(array, left, mid);             
        mergeSortRecHelper(array, mid + 1, right);       
        merge(array, left, mid, right);                   
    }
}


void mergeSortRec(int* array, int arraySize) {
    if (arraySize > 1) {
        mergeSortRecHelper(array, 0, arraySize - 1);
    }
}


void mergeSort(int* array, int arraySize) {
    for (int width = 1; width < arraySize; width *= 2) {  
        for (int left = 0; left < arraySize - width; left += 2 * width) {
            int mid = left + width - 1;                   
            int right = left + 2 * width - 1;            
            if (right >= arraySize) right = arraySize - 1; 
            merge(array, left, mid, right);               
        }
    }
}


int partition(int* array, int low, int high) {
    int pivot = array[high];                  
    int i = low - 1;                         
    for (int j = low; j < high; j++) {
        if (array[j] <= pivot) {             
            i++;
            int temp = array[i];              
            array[i] = array[j];
            array[j] = temp;
        }
    }
    int temp = array[i + 1];                 
    array[i + 1] = array[high];
    array[high] = temp;
    return i + 1;                            
}

void quickSortHelper(int* array, int low, int high) {
    if (low < high) {
        int pi = partition(array, low, high);       
        quickSortHelper(array, low, pi - 1);         
        quickSortHelper(array, pi + 1, high);        
    }
}


void quickSort(int* array, int arraySize) {
    if (arraySize > 1) {
        quickSortHelper(array, 0, arraySize - 1);
    }
}
void shellSort(int* arr, int n) {
    for (int step = n / 2; step > 0; step /= 2) {
        for (int i = step; i < n; i++) {
            int cur = arr[i], j = i;
            for (; j >= step && arr[j - step] > cur; j -= step) arr[j] = arr[j - step];
            arr[j] = cur;
        }
    }
}
