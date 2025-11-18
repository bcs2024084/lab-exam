#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int knapSackRec(int W, int wt[], int val[], int n) {
    if (n == 0 || W == 0) return 0;

    if (wt[n - 1] > W) return knapSackRec(W, wt, val, n - 1);

    int include = val[n - 1] + knapSackRec(W - wt[n - 1], wt, val, n - 1);
    int exclude = knapSackRec(W, wt, val, n - 1);

    return (include > exclude) ? include : exclude;
}

int knapSackDP(int W, int wt[], int val[], int n, int selected[]) {
    int i, w;
    int **K = (int **)malloc((n + 1) * sizeof(int *));
    for (i = 0; i <= n; i++)
        K[i] = (int *)malloc((W + 1) * sizeof(int));

    for (i = 0; i <= n; i++) {
        for (w = 0; w <= W; w++) {
            if (i == 0 || w == 0)
                K[i][w] = 0;
            else if (wt[i - 1] <= w)
                K[i][w] = (val[i - 1] + K[i - 1][w - wt[i - 1]] > K[i - 1][w]) ? ( val[i - 1] + K[i - 1][w - wt[i - 1]] ) : ( K[i - 1][w] ) ;
            else
                K[i][w] = K[i - 1][w];
        }
    }

    int res = K[n][W];
    w = W;

    for (i = n; i > 0 && res > 0; i--) {
        if (res == K[i - 1][w])
            continue;
        else {
            selected[i - 1] = 1;
            res -= val[i - 1];
            w -= wt[i - 1];
        }
    }

    int ans = K[n][W];

    for (i = 0; i <= n; i++)
        free(K[i]);
    free(K);

    return ans;
}

void generateItems(int wt[], int val[], int n, int W) {
    for (int i = 0; i < n; i++) {
        wt[i] = rand() % (W / 2) + 1;
        val[i] = rand() % 100 + 1;
    }
}

int main() {
    int n, W;

    printf("Enter number of items: ");
    scanf("%d", &n);
    printf("Enter knapsack capacity: ");
    scanf("%d", &W);

    int wt[n], val[n];
    printf("Enter weights of items: ");
    for (int i = 0; i < n; i++) scanf("%d", &wt[i]);
    printf("Enter values of items: ");
    for (int i = 0; i < n; i++) scanf("%d", &val[i]);

    clock_t start1 = clock();
    int maxValRec = knapSackRec(W, wt, val, n);
    clock_t end1 = clock();

    int selected[n];
    for (int i = 0; i < n; i++) selected[i] = 0;

    clock_t start2 = clock();
    int maxValDP = knapSackDP(W, wt, val, n, selected);
    clock_t end2 = clock();

    printf("\ndivide & conquer: max value = %d, time = %.6f sec\n",
           maxValRec, (double)(end1 - start1) / CLOCKS_PER_SEC);
    printf("dynamic programming: max value = %d, time = %.6f sec\n",
           maxValDP, (double)(end2 - start2) / CLOCKS_PER_SEC);

    printf("items selected in DP: ");
    for (int i = 0; i < n; i++)
        if (selected[i]) printf("%d ", i + 1);
    printf("\n");

    int n1 = 20, n2 = 50, Wtest = 100;
    int wt1[n1], val1[n1], wt2[n2], val2[n2];
    srand(time(NULL));

    generateItems(wt1, val1, n1, Wtest);
    generateItems(wt2, val2, n2, Wtest);

    clock_t s1 = clock();
    knapSackRec(Wtest, wt1, val1, n1);
    clock_t e1 = clock();

    clock_t s2 = clock();
    int sel1[n1];
    for (int i = 0; i < n1; i++) sel1[i] = 0;
    knapSackDP(Wtest, wt1, val1, n1, sel1);
    clock_t e2 = clock();

    printf("\n--- Performance for n=20 ---\n");
    printf("Recursive Time: %.6f sec\n", (double)(e1 - s1) / CLOCKS_PER_SEC);
    printf("DP Time: %.6f sec\n", (double)(e2 - s2) / CLOCKS_PER_SEC);

    s1 = clock();
    knapSackRec(Wtest, wt2, val2, n2);
    e1 = clock();

    s2 = clock();
    int sel2[n2];
    for (int i = 0; i < n2; i++) sel2[i] = 0;
    knapSackDP(Wtest, wt2, val2, n2, sel2);
    e2 = clock();

    printf("\n--- Performance for n=50 ---\n");
    printf("Recursive Time: %.6f sec\n", (double)(e1 - s1) / CLOCKS_PER_SEC);
    printf("DP Time: %.6f sec\n", (double)(e2 - s2) / CLOCKS_PER_SEC);

    return 0;
}
