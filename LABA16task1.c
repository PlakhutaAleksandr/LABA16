#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <locale.h>

double* full_elements(double* ptr_array, int size);
double* calc_elements(const double* ptr_array, int size);
int put_elements(const double* ptr_array, int size);

int main() {
    setlocale(LC_ALL, "Russian");

    double* ptr_array = NULL;
    double* res_array = NULL;
    int size;

    printf("Введите размер массива: ");
    if (scanf("%d", &size) != 1 || size <= 0) {
        return -1;
    }

    ptr_array = (double*)malloc((size_t)size * sizeof(double));
    if (ptr_array == NULL) {
        puts("error");
        return -1;
    }

    full_elements(ptr_array, size);

    res_array = calc_elements(ptr_array, size);
    if (res_array == NULL) {
        puts("error");
        free(ptr_array);
        return -1;
    }

    printf("\nПервый массив:\n");
    put_elements(ptr_array, size);

    printf("\nВторой массив:\n");
    put_elements(res_array, size);

    free(ptr_array);
    free(res_array);

    return 0;
}

double* full_elements(double* ptr_array, int size) {
    for (int i = 0; i < size; i++) {
        double x = (double)i;
        ptr_array[i] = pow(x, 3) - 4.0 * pow(x, 2) + 2.0;
    }
    return ptr_array;
}

double* calc_elements(const double* ptr_array, int size) {
    double* new_arr = (double*)malloc((size_t)size * sizeof(double));
    if (new_arr == NULL) {
        return NULL;
    }
    for (int i = 0; i < size; i++) {
        if (ptr_array[i] < 0.0) {
            new_arr[i] = fabs(ptr_array[i]);
        }
        else {
            new_arr[i] = ptr_array[i] * 2.0;
        }
    }
    return new_arr;
}

int put_elements(const double* ptr_array, int size) {
    for (int i = 0; i < size; i++) {
        printf("a[%d] = %.3lf\n", i, ptr_array[i]);
    }
    return size;
}