/*
 * AOCL link/run smoke test.
 *
 * Exercises one BLAS routine (cblas_dgemm) and one LAPACK routine (dgesv_)
 * from the installed AOCL library and validates the numerical result.  This
 * is deliberately small: its job is to prove that the packaged library links
 * and executes without crashing, not to be a correctness test suite.
 */
#include <cblas.h>

#include <math.h>
#include <stdio.h>

/* LAPACK, Fortran calling convention, LP64 (32-bit) integers. */
extern void dgesv_(const int *n, const int *nrhs, double *a, const int *lda,
                   int *ipiv, double *b, const int *ldb, int *info);

static int check_gemm(void)
{
    enum { N = 64 };
    static double a[N * N], b[N * N], c[N * N];
    double maxerr = 0.0;
    int i, j, k;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            a[i * N + j] = (double)((i * 7 + j * 3) % 11) - 5.0;
            b[i * N + j] = (double)((i * 5 + j * 2) % 13) - 6.0;
            c[i * N + j] = 0.0;
        }
    }

    cblas_dgemm(CblasRowMajor, CblasNoTrans, CblasNoTrans, N, N, N, 1.0, a, N,
                b, N, 0.0, c, N);

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            double ref = 0.0;
            for (k = 0; k < N; k++)
                ref += a[i * N + k] * b[k * N + j];
            if (fabs(c[i * N + j] - ref) > maxerr)
                maxerr = fabs(c[i * N + j] - ref);
        }
    }

    printf("cblas_dgemm max error: %.3e\n", maxerr);
    return maxerr < 1e-10;
}

static int check_lapack(void)
{
    int n = 3, nrhs = 1, lda = 3, ldb = 3, info = 0;
    int ipiv[3];
    /* LAPACK is column-major; this is
     *   A = [ 2  1 -1; -3 -1  2; -2  1  2 ] */
    double a[9] = {2, -3, -2, 1, -1, 1, -1, 2, 2};
    double b[3] = {8, -11, -3};

    dgesv_(&n, &nrhs, a, &lda, ipiv, b, &ldb, &info);

    printf("dgesv info: %d, x = (%.6f, %.6f, %.6f)\n", info, b[0], b[1], b[2]);
    return info == 0 && fabs(b[0] - 2.0) < 1e-9 && fabs(b[1] - 3.0) < 1e-9 &&
           fabs(b[2] + 1.0) < 1e-9;
}

int main(void)
{
    int ok_gemm = check_gemm();
    int ok_lapack = check_lapack();

    if (!ok_gemm || !ok_lapack) {
        fprintf(stderr, "SMOKE TEST FAILED\n");
        return 1;
    }
    printf("SMOKE TEST OK\n");
    return 0;
}
