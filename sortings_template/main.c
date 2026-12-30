#define _CRT_SECURE_NO_WARNINGS 
#include "sortings.h"
#include <string.h>   

int main() {
    const int* baseArray;      
    int* currentArray;         
    int arraySize = 0;        
    clock_t start, end;       

    double times[5];          
    char** names;              

    printf("Enter size of the array, please: ");
    scanf("%d", &arraySize); 

    
    baseArray = generateArray(arraySize); 
    if (baseArray == NULL) {              
        printf("Memory allocation error\n");
        return 1;
    }
    currentArray = (int*)malloc(arraySize * sizeof(int)); 
    copyArray((int*)baseArray, currentArray, arraySize);  

    names = (char**)malloc(5 * sizeof(char*));                       
    names[0] = (char*)malloc(strlen("Bubble sort") + 1);             
    names[1] = (char*)malloc(strlen("Recursive merge sort") + 1);    
    names[2] = (char*)malloc(strlen("Iterative merge sort") + 1);    
    names[3] = (char*)malloc(strlen("Quick sort") + 1); 
	names[4] = (char*)malloc(strlen("Shell sort") + 1);
	
    strcpy(names[0], "Bubble sort");             
    strcpy(names[1], "Recursive merge sort");    
    strcpy(names[2], "Iterative merge sort");    
    strcpy(names[3], "Quick sort");
	strcpy(names[4], "Shell sort");



   
    start = clock();                              
    bubbleSort(currentArray, arraySize);          
    end = clock();                                
    double timeBubble = ((double)(end - start)) / CLOCKS_PER_SEC; 
    printf("Bubble sort on %d elements took %.6f seconds\n", arraySize, timeBubble);
    times[0] = timeBubble;                        

    
    copyArray((int*)baseArray, currentArray, arraySize); 

    
    start = clock();
    mergeSortRec(currentArray, arraySize);        
    end = clock();
    double timemergeSortRec = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Recursive merge sort on %d elements took %.6f seconds\n", arraySize, timemergeSortRec);
    times[1] = timemergeSortRec;                  

    copyArray((int*)baseArray, currentArray, arraySize); 

   
    start = clock();
    mergeSort(currentArray, arraySize);           
    end = clock();
    double timemergeSort = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Iterative merge sort on %d elements took %.6f seconds\n", arraySize, timemergeSort);
    times[2] = timemergeSort;                    

    copyArray((int*)baseArray, currentArray, arraySize); 
	
    start = clock();
    quickSort(currentArray, arraySize);           
    end = clock();
    double timequickSort = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Quick sort on %d elements took %.6f seconds\n", arraySize, timequickSort);
    times[3] = timequickSort;  

	copyArray((int*)baseArray, currentArray, arraySize);
    start = clock();
    shellSort(currentArray, arraySize);
    end = clock();
    double timeShell = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Shell sort on %d elements took %.6f seconds\n", arraySize, timeShell);
    times[4] = timeShell;

    
    printTable(names, times); 
    saveResults(names, times, "result.txt");      

    
    for (int i = 0; i < 5; i++) free(names[i]);   
    free(names);                                  
    free(currentArray);                           
    free((void*)baseArray);                     

    return 0;
}
