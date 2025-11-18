#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void swap(int *a, int *b){
    int temp = *a;
    *a = *b;
    *b = temp;
}

int partition(int arr[], int low, int high){
    int pivot = arr[low];
    int i = low;
    int j = high;

    while(i<j){
        while(arr[i] <= pivot && i<high)
            i++;

        while(arr[j] > pivot && j>low)
            j--;

        if (i<j) swap(&arr[i], &arr[j]);
    }

    swap(&arr[j], &arr[low]);
    return j;
}

int kthSmallestUtil(int arr[], int low, int high, int k) {
    if (low == high) {
        return arr[low];
    }
    int pi = partition(arr, low, high);
    int rank = pi - low + 1;
    if (k == rank) {
        return arr[pi];
    }else if (k < rank) {
        return kthSmallestUtil(arr, low, pi - 1, k);
    }else {
        return kthSmallestUtil(arr, pi + 1, high, k - rank);
    }
}

int kthSmallest(int arr[], int n, int k) {
    return kthSmallestUtil(arr, 0, n - 1, k);
}

int main(){

    int n = 100;
    int full[101];
    srand(time(0));
    for(int i = 0; i<=n; i++)
        full[i]=i;

    for(int i = n; i>=1; i--){
        int j = rand() % (i+1);
        swap(&full[i], &full[j]);
    }

    int arr[n];

    printf("generated array: \n");
    for(int i = 0; i<n; i++){
        arr[i] = full[i];
        printf("%d ", arr[i]);
    }
    printf("\n");


    clock_t start = clock();            int temp[100];

    for (int i = 0; i < n; i++) temp[i] = arr[i];
    int k5 = kthSmallest(temp, n, 5);

    for (int i = 0; i < n; i++) temp[i] = arr[i];
    int k10 = kthSmallest(temp, n, 10);

    for (int i = 0; i < n; i++) temp[i] = arr[i];
    int k15 = kthSmallest(temp, n, 15);

    clock_t end = clock();
    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;


    printf("5th smallest: %d\n", k5);
    printf("10th smallest: %d\n", k10);
    printf("15th smallest: %d\n", k15);
    printf("running time: %lf seconds\n", time_taken);

    return 0;
}
