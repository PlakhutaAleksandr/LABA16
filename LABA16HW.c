#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

double* full_elements(double* ptr_array, int size);
int put_elements(const double* ptr_array, int size, const char* name);
double* build_d(const double* a, int n, const double* b, int m, const double* c, int l, int* out_size);

int main() {
    setlocale(LC_ALL, "Russian");
    srand((unsigned)time(NULL));

    int n = 10 + rand() % 41;
    int m = 10 + rand() % 41;
    int l = 10 + rand() % 41;
    int h = 0;

    double* a = (double*)malloc((size_t)n * sizeof(double));
    double* b = (double*)malloc((size_t)m * sizeof(double));
    double* c = (double*)malloc((size_t)l * sizeof(double));
    if (a == NULL || b == NULL || c == NULL) {
        free(a);
        free(b);
        free(c);
        return -1;
    }

    full_elements(a, n);
    full_elements(b, m);
    full_elements(c, l);

    double* d = build_d(a, n, b, m, c, l, &h);
    if (d == NULL) {
        free(a);
        free(b);
        free(c);
        return -1;
    }

    put_elements(a, n, "a");
    put_elements(b, m, "b");
    put_elements(c, l, "c");
    put_elements(d, h, "d");

    free(a);
    free(b);
    free(c);
    free(d);

    return 0;
}

double* full_elements(double* ptr_array, int size) {
    for (int i = 0; i < size; i++) {
        ptr_array[i] = -25.0 + ((double)rand() / RAND_MAX) * 50.0;
    }
    return ptr_array;
}

int put_elements(const double* ptr_array, int size, const char* name) {
    printf("\nМассив %s (элементов: %d):\n", name, size);
    for (int i = 0; i < size; i++) {
        printf("%s[%d] = %.3lf\n", name, i, ptr_array[i]);
    }
    return size;
}

double* build_d(const double* a, int n, const double* b, int m, const double* c, int l, int* out_size) {
    int neg_cnt = 0;
    for (int i = 0; i < n; i++) {
        if (a[i] < 0.0) {
            neg_cnt++;
        }
    }

    int fifth_cnt = l / 5;
    int total = neg_cnt + m + fifth_cnt;

    double* d = (double*)malloc((size_t)(total > 0 ? total : 1) * sizeof(double));
    if (d == NULL) {
        return NULL;
    }

    int idx = 0;
    for (int i = n - 1; i >= 0; i--) {
        if (a[i] < 0.0) {
            d[idx++] = a[i];
        }
    }

    for (int i = 0; i < m; i++) {
        d[idx++] = b[i];
    }

    for (int i = 4; i < l; i += 5) {
        d[idx++] = c[i];
    }

    *out_size = idx;
    return d;
}