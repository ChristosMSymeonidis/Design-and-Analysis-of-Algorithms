#include <stdio.h>
#include <stdlib.h> 
#include <time.h>
#include <limits.h>
#include <math.h>

int min_diff(int array[],int n);
int  best_min_diff(int array[],int n);

void mergesort(int arr[], int l, int r);
void merge(int arr[], int l, int m, int r);

int main(){
        srand(time(NULL));
clock_t totalstart,totalend,total_start,total_end;//,start,end;
double sum_min_diff = 0.0 ;
double sum_better_min_diff = 0.0;
double time_min_diff,time_best_min_diff;
// diastaseisfor()	
//start=clock();

	for(int size=60000;size<=100000;size+=10000){
        int *pinakas = malloc(size * sizeof(int));
        double median_better_min_diff=0.0;
        double median_min_diff=0.0; // epanalipsi for 20k ws 200k				
        for(int j=0;j<10;j++){
            for(int i=0;i<=size;i++){
            pinakas[i] = rand();
            }
            // xronometrw tin ylopoihsh me dyo for
            totalstart=clock();
            min_diff(pinakas,size);
            totalend=clock();
            time_min_diff+=((double)(totalend-totalstart))/CLOCKS_PER_SEC;

            // xronometrw tin ylopoihsh me mergesort

            total_start=clock();
            best_min_diff(pinakas,size);
            total_end=clock();
            time_best_min_diff+=((double)(total_end-total_start))/CLOCKS_PER_SEC;

    }
    median_better_min_diff=time_best_min_diff/(10.0);
    median_min_diff=time_min_diff/(10.0);
    printf("size pinaka : %d \t Xronos mi veltiwmenis  %lf sec \t Xronos veltiwmenis  %lf sec  \n",size,median_min_diff,median_better_min_diff);
    }
    system("PAUSE");
    return EXIT_SUCCESS;
} 
/*********************************************************************/

int min_diff(int array[],int n){
    int difference= INT_MAX;
    for (int i=0;i<= n-1;i++){
        for(int j=0;j<= n-1;j++){
        if (i != j && abs(array[i] -array[j]) < difference) 
        difference = abs(array[i] - array[j]);
    }
    }
return difference;
}


int  best_min_diff(int array[],int n){
        mergesort(array,0,n-1);   
    int difference= INT_MAX;
    for (int i=0;i< n-1;i++){
        if( difference > abs( array[i+1]-array[i])){
        difference = abs( array[i+1]-array[i]);}
    }
    return difference;
}


void merge(int arr[], int l, int m, int r) {
    int i, j, k;
    int n1 = m - l + 1;
    int n2 =  r - m;

    // Δημιουργία προσωρινών πινάκων
    int *L = malloc(n1 * sizeof(int));
    int *R = malloc(n2 * sizeof(int));
 
    // Αντιγραφή δεδομένων στους προσωρινούς πίνακες
    for (i = 0; i < n1; i++)
        L[i] = arr[l + i];
    for (j = 0; j < n2; j++)
        R[j] = arr[m + 1+ j];
 
    // Συγχώνευση των προσωρινών πινάκων
    i = 0; 
    j = 0; 
    k = l; 
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }
 
    // Αντιγραφή των υπολοίπων στοιχείων του L[] αν υπάρχουν
    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }
 
    // Αντιγραφή των υπολοίπων στοιχείων του R[] αν υπάρχουν
    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }
}

// Function to sort an array using merge sort
void mergesort(int arr[], int l, int r) {
    if (l < r) {
        int m = l+(r-l)/2;
        mergesort(arr, l, m);
        mergesort(arr, m+1, r);
        merge(arr, l, m, r);
    }
}