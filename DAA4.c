#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 500

typedef struct {
    int min;
    int max;
    int compare;
} Result;

Result Naive(int arr[], int n) {
    Result res;
    res.min = res.max = arr[0];
    res.compare = 0;

    for (int i = 1; i < n; i++) {
        res.compare++;
        if (arr[i] > res.max)
            res.max = arr[i];
        else {
            res.compare++;
            if (arr[i] < res.min)
                res.min = arr[i];
        }
    }

    return res;
}

Result DivAndCon(int arr[], int low, int high) {
    Result res, left, right;
    res.compare = 0;

    if (low == high) {
        res.min = res.max = arr[low];
        return res;
    }

    if (high == low + 1) {
        res.compare = 1;
        if (arr[low] > arr[high]) {
            res.max = arr[low];
            res.min = arr[high];
        } else {
            res.max = arr[high];
            res.min = arr[low];
        }
        return res;
    }

    int mid = (low + high) / 2;
    left = DivAndCon(arr, low, mid);
    right = DivAndCon(arr, mid + 1, high);

    res.compare = left.compare + right.compare + 2;

    res.max = (left.max > right.max) ? left.max : right.max;
    res.min = (left.min < right.min) ? left.min : right.min;

    return res;
}

void print(int arr[], int n) {
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

int main() {
    int sizes[] = {15, 100, 500};
    int arr[MAX_SIZE];
    srand(time(NULL));

    for (int s = 0; s < 3; s++) {
        int n = sizes[s];

        for (int i = 0; i < n; i++)
            arr[i] = rand() % 1000;

        if (n == 15) {
            printf("\narray (n = %d):\n", n);
            print(arr, n);
        } else {
            printf("\ngenerated array of size %d\n", n);
        }

        Result naive = Naive(arr, n);
        printf("naive min = %d, max = %d, comparisons = %d\n",
               naive.min, naive.max, naive.compare);

        Result dc = DivAndCon(arr, 0, n - 1);
        printf("divide and conqer min = %d, max = %d, comparisons = %d\n",
               dc.min, dc.max, dc.compare);
    }

    return 0;
}
