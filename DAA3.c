#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void print(int r, int c, int mat[r][c]) {
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            printf("%d ", mat[i][j]);
        }
        printf("\n");
    }
}

void divide(int n, int p[n][n], int a[n/2][n/2], int b[n/2][n/2], int c[n/2][n/2], int d[n/2][n/2]) {
    for (int i = 0; i < n/2; i++) {
        for (int j = 0; j < n/2; j++) {
            a[i][j] = p[i][j];
            b[i][j] = p[i][j + n/2];
            c[i][j] = p[i + n/2][j];
            d[i][j] = p[i + n/2][j + n/2];
        }
    }
}

void combine(int n, int a[n/2][n/2], int b[n/2][n/2], int c[n/2][n/2], int d[n/2][n/2], int p[n][n]) {
    for (int i = 0; i < n/2; i++) {
        for (int j = 0; j < n/2; j++) {
            p[i][j] = a[i][j];
            p[i][j + n/2] = b[i][j];
            p[i + n/2][j] = c[i][j];
            p[i + n/2][j + n/2] = d[i][j];
        }
    }
}

void add(int n, int a[n][n], int b[n][n], int c[n][n]) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            c[i][j] = a[i][j] + b[i][j];
}

void subtract(int n, int a[n][n], int b[n][n], int c[n][n]) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            c[i][j] = a[i][j] - b[i][j];
}

void strassensAlgo(int n, int p[n][n], int q[n][n], int r[n][n]) {
    if (n == 1) {
        r[0][0] = p[0][0] * q[0][0];
        return;
    }

    int a[n/2][n/2], b[n/2][n/2], c[n/2][n/2], d[n/2][n/2];
    int e[n/2][n/2], f[n/2][n/2], g[n/2][n/2], h[n/2][n/2];

    divide(n, p, a, b, c, d);
    divide(n, q, e, f, g, h);

    int m1[n/2][n/2], m2[n/2][n/2], m3[n/2][n/2], m4[n/2][n/2], m5[n/2][n/2], m6[n/2][n/2], m7[n/2][n/2];
    int t1[n/2][n/2], t2[n/2][n/2];

    add(n/2, a, d, t1);
    add(n/2, e, h, t2);
    strassensAlgo(n/2, t1, t2, m1);

    add(n/2, c, d, t1);
    strassensAlgo(n/2, t1, e, m2);

    subtract(n/2, f, h, t1);
    strassensAlgo(n/2, a, t1, m3);

    subtract(n/2, g, e, t1);
    strassensAlgo(n/2, d, t1, m4);

    add(n/2, a, b, t1);
    strassensAlgo(n/2, t1, h, m5);

    subtract(n/2, c, a, t1);
    add(n/2, e, f, t2);
    strassensAlgo(n/2, t1, t2, m6);

    subtract(n/2, b, d, t1);
    add(n/2, g, h, t2);
    strassensAlgo(n/2, t1, t2, m7);

    int c11[n/2][n/2], c12[n/2][n/2], c21[n/2][n/2], c22[n/2][n/2];

    add(n/2, m1, m4, t1);
    subtract(n/2, t1, m5, t2);
    add(n/2, t2, m7, c11);
    add(n/2, m3, m5, c12);
    add(n/2, m2, m4, c21);
    subtract(n/2, m1, m2, t1);
    add(n/2, t1, m3, t2);
    add(n/2, t2, m6, c22);

    combine(n, c11, c12, c21, c22, r);
}

int main() {
    printf("enter the value of n for n*n matrix: ");
    int n;
    scanf("%d", &n);
    if (n <= 0) exit(1);
    int m1[n][n], m2[n][n], result[n][n];
    srand(time(0));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            m1[i][j] = rand() % 10;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            m2[i][j] = rand() % 10;
    printf("\ninput matrix 1:\n");
    print(n, n, m1);
    printf("\ninput matrix 2:\n");
    print(n, n, m2);
    clock_t start = clock();
    strassensAlgo(n, m1, m2, result);
    clock_t end = clock();
    printf("\noutput matrix:\n");
    print(n, n, result);
    double t = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("\ntime taken is %lf seconds\n", t);

    return 0;
}
