#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h>

int matrixChainOrder(int r[], int n) {
    int m[n][n];

    for (int i = 1; i < n; i++)
        m[i][i] = 0;

    for (int d = 1; d < n - 1; d++) {
        for (int i = 1; i < n - d; i++) {
            int j = i + d;
            m[i][j] = INT_MAX;

            for (int k = i; k < j; k++) {
                int cost = m[i][k] + m[k + 1][j] + r[i - 1] * r[k] * r[j];
                if (cost < m[i][j])
                    m[i][j] = cost;
            }
        }
    }
    return m[1][n - 1];
}

int main() {
    srand(time(0));

    int n;
    printf("enter number of matrices: ");
    scanf("%d", &n);

    int r[n + 1];
    printf("randomly generated dimensions:\n");

    for (int i = 0; i <= n; i++) {
        r[i] = (rand() % 46) + 5;
        printf("%d ", r[i]);
    }
    printf("\n\n");

    printf("matrices:\n");
    for (int i = 1; i <= n; i++)
        printf("A%d = %d x %d\n", i, r[i - 1], r[i]);


    int min = matrixChainOrder(r, n + 1);

    printf("\minimum scalar multiplications = %d\n", min);
    printf("resultant dimension = %d x %d\n", r[0], r[n]);

    return 0;
}
