#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <locale.h>

double* full_elements(double* ptr_array, int size);
int put_elements(const double* ptr_array, int size);
int delete_k(double* ptr_arr, int size, int k);
double* insert(double* ptr_arr, int* size, int index, double num);

int main() {
    setlocale(LC_ALL, "Russian");

    double* ptr_array = NULL;
    int size;

    printf("Введите размер массива: ");
    if (scanf("%d", &size) != 1 || size < 2) {
        return -1;
    }

    ptr_array = (double*)malloc((size_t)size * sizeof(double));
    if (ptr_array == NULL) {
        puts("error");
        return -1;
    }

    full_elements(ptr_array, size);

    printf("\nИсходный массив:\n");
    put_elements(ptr_array, size);

    int min_idx = 0;
    int max_idx = 0;
    for (int i = 1; i < size; i++) {
        if (ptr_array[i] < ptr_array[min_idx]) {
            min_idx = i;
        }
        if (ptr_array[i] > ptr_array[max_idx]) {
            max_idx = i;
        }
    }

    if (min_idx == max_idx) {
        size = delete_k(ptr_array, size, min_idx);
    }
    else if (min_idx > max_idx) {
        size = delete_k(ptr_array, size, min_idx);
        size = delete_k(ptr_array, size, max_idx);
    }
    else {
        size = delete_k(ptr_array, size, max_idx);
        size = delete_k(ptr_array, size, min_idx);
    }

    if (size > 0) {
        double* tmp = (double*)realloc(ptr_array, (size_t)size * sizeof(double));
        if (tmp != NULL) {
            ptr_array = tmp;
        }
    }

    printf("\nМассив после удаления максимального и минимального элементов:\n");
    put_elements(ptr_array, size);

    if (size > 0) {
        min_idx = 0;
        for (int i = 1; i < size; i++) {
            if (ptr_array[i] < ptr_array[min_idx]) {
                min_idx = i;
            }
        }

        ptr_array = insert(ptr_array, &size, min_idx, -999.0);
        ptr_array = insert(ptr_array, &size, min_idx + 2, -999.0);
    }

    printf("\nМассив после вставки -999 до и после минимального элемента:\n");
    put_elements(ptr_array, size);

    free(ptr_array);

    return 0;
}

double* full_elements(double* ptr_array, int size) {
    for (int i = 0; i < size; i++) {
        double x = (double)i;
        ptr_array[i] = pow(x, 3) - 4.0 * pow(x, 2) + 2.0;
    }
    return ptr_array;
}

int put_elements(const double* ptr_array, int size) {
    for (int i = 0; i < size; i++) {
        printf("a[%d] = %.3lf\n", i, ptr_array[i]);
    }
    return size;
}

int delete_k(double* ptr_arr, int size, int k) {
    int n = size - 1;
    for (int i = k; i < (size - 1); i++) {
        ptr_arr[i] = ptr_arr[i + 1];
    }
    return n;
}

double* insert(double* ptr_arr, int* size, int index, double num) {
    int size_n = (*size) + 1;
    if (ptr_arr == NULL) return NULL;
    double* ptr_arr_n = (double*)realloc(ptr_arr, (size_t)size_n * sizeof(double));
    if (ptr_arr_n == NULL) return ptr_arr;
    ptr_arr = ptr_arr_n;
    for (int i = size_n - 1; i > index; i--) {
        ptr_arr[i] = ptr_arr[i - 1];
    }
    ptr_arr[index] = num;
    *size = size_n;
    return ptr_arr;
}