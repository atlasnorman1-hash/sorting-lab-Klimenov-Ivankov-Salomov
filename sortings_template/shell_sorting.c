#include <stdio.h>


// Сортировка Шелла
void shell_sorting(int arr[], int n) {
    int gap, i, j, temp;
    
    
    for (gap = n / 2; gap > 0; gap /= 2) {
        
        
        for (i = gap; i < n; i++) {
            temp = arr[i]; 
            
            
            j = i;
            while (j >= gap && arr[j - gap] > temp) {
                arr[j] = arr[j - gap];
                j -= gap;
            }
            
            
            arr[j] = temp;
        }
    }
}


void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int arr[] = {64, 25, 12, 22, 11, 90, 45, 33, 78, 56};
    int n = sizeof(arr) / sizeof(arr[0]);
    
    printf("Исходный массив:\n");
    printArray(arr, n);
    
    shell_sorting(arr, n);
    
    printf("Отсортированный массив:\n");
    printArray(arr, n);
    
    return 0;
}