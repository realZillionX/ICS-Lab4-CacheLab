/*
 * mul.c - Matrix multiply C = A * B
 *
 * Each multiply function must have a prototype of the form:
 * void mul(int M, int N, int A[N][M], int B[M][N], int C[N][N]);
 *
 * A multiply function is evaluated by counting the number of misses
 * on a 1KB direct mapped cache with a block size of 32 bytes.
 */
#include <stdio.h>
#include "cachelab.h"

int is_mul(int M, int N, int A[N][M], int B[M][N], int C[N][N]);

/*
 * mul_submit - This is the solution multiply function that you will be
 *     graded on for Part C of the assignment. Do not change the
 *     description string "Multiply submission", as the driver searches
 *     for that string to identify the multiply function to be graded.
 *     C starts out holding garbage, so every element of C must be written.
 */
char mul_submit_desc[] = "Multiply submission";
void mul_submit(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int j, kk, i, k;
    int s0, s1, s2, s3, s4, s5, s6, s7, a0, kc;

    if (M == 32 && N == 32) {
        for (j = 0; j < 32; j += 8) {
            for (kk = 0; kk < 32; kk += 8) {
                for (i = 0; i < 32; i++) {
                    kc = kk + (i & 7);
                    s0 = B[kc][j];
                    s1 = B[kc][j + 1];
                    s2 = B[kc][j + 2];
                    s3 = B[kc][j + 3];
                    s4 = B[kc][j + 4];
                    s5 = B[kc][j + 5];
                    s6 = B[kc][j + 6];
                    s7 = B[kc][j + 7];
                    a0 = A[i][kc];
                    s0 *= a0;
                    s1 *= a0;
                    s2 *= a0;
                    s3 *= a0;
                    s4 *= a0;
                    s5 *= a0;
                    s6 *= a0;
                    s7 *= a0;
                    for (k = kk; k < kk + 8; k++) {
                        if (k == kc)
                            continue;
                        a0 = A[i][k];
                        s0 += a0 * B[k][j];
                        s1 += a0 * B[k][j + 1];
                        s2 += a0 * B[k][j + 2];
                        s3 += a0 * B[k][j + 3];
                        s4 += a0 * B[k][j + 4];
                        s5 += a0 * B[k][j + 5];
                        s6 += a0 * B[k][j + 6];
                        s7 += a0 * B[k][j + 7];
                    }
                    if (kk > 0) {
                        s0 += C[i][j];
                        s1 += C[i][j + 1];
                        s2 += C[i][j + 2];
                        s3 += C[i][j + 3];
                        s4 += C[i][j + 4];
                        s5 += C[i][j + 5];
                        s6 += C[i][j + 6];
                        s7 += C[i][j + 7];
                    }
                    C[i][j] = s0;
                    C[i][j + 1] = s1;
                    C[i][j + 2] = s2;
                    C[i][j + 3] = s3;
                    C[i][j + 4] = s4;
                    C[i][j + 5] = s5;
                    C[i][j + 6] = s6;
                    C[i][j + 7] = s7;
                }
            }
        }
    } else {
        for (i = 0; i < N; i++) {
            for (j = 0; j < N; j++) {
                s0 = 0;
                for (k = 0; k < M; k++)
                    s0 += A[i][k] * B[k][j];
                C[i][j] = s0;
            }
        }
    }
}

/*
 * mul - A simple baseline multiply function, not optimized for the cache.
 */
char mul_desc[] = "Simple i-j-k multiply";
void mul(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, tmp;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            tmp = 0;
            for (k = 0; k < M; k++)
                tmp += A[i][k] * B[k][j];
            C[i][j] = tmp;
        }
    }
}

/*
 * registerFunctions - This function registers your multiply functions
 *     with the driver. At runtime, the driver will evaluate each of the
 *     registered functions and summarize their performance. This is a
 *     handy way to experiment with different multiply strategies.
 */
void registerFunctions()
{
    /* Register your solution function */
    registerMulFunction(mul_submit, mul_submit_desc);

    /* Register any additional multiply functions */
    registerMulFunction(mul, mul_desc);
}

/*
 * is_mul - This helper function checks if C is the product of A and B.
 *     You can check the correctness of your multiply by calling it
 *     before returning from the multiply function.
 */
int is_mul(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, num;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            num = 0;
            for (k = 0; k < M; k++)
                num += A[i][k] * B[k][j];
            if (num != C[i][j])
                return 0;
        }
    }
    return 1;
}
