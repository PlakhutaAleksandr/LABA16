# Домашнее задание к работе 16

## Условие задач

<img width="1032" height="243" alt="image" src="https://github.com/user-attachments/assets/03aea6a4-0b05-433e-8a57-a24a979d4533" />
<img width="1047" height="144" alt="image" src="https://github.com/user-attachments/assets/bd374f35-f9a6-4476-8771-8c0af725c370" />


## 1. Алгоритм и блок-схема.

### Алгоритм

1. **Начало**
2. **Инициализация и выделение памяти под исходные массивы:**
   - Настроить русскую локаль (`setlocale(LC_ALL, "Russian")`) и генератор случайных чисел (`srand((unsigned)time(NULL))`).
   - Сгенерировать случайные размеры массивов `n`, `m`, `l` в диапазоне `[10; 50]` (`10 + rand() % 41`).
   - Выделить динамическую память с помощью `malloc` для массивов `a`, `b`, `c` и проверить успешность выделения (при ошибке освободить память и завершить работу с кодом `-1`).
3. **Заполнение исходных массивов (`full_elements`):**
   - Заполнить массивы `a`, `b`, `c` случайными вещественными числами из диапазона `[-25.0; 25.0]`.
4. **Формирование результирующего массива `d` (`build_d`):**
   - Подсчитать количество отрицательных элементов в массиве `a` (`neg_cnt`) и количество каждых пятых элементов в массиве `c` (`fifth_cnt = l / 5`).
   - Выделить память под массив `d` размером `neg_cnt + m + fifth_cnt` элементов.
   - Записать в `d` отрицательные элементы `a` (проход с конца к началу), затем все элементы `b`, затем элементы `c` с шагом 5 начиная с индекса `4`.
   - Записать итоговый размер в `*out_size` (`h`) и вернуть указатель на `d`.
5. **Вывод массивов и очистка памяти:**
   - Вывести массивы `a`, `b`, `c` и `d` с помощью функции `put_elements`.
   - Освободить динамическую память (`free`) для всех четырёх массивов.
6. **Конец**

### Блок-схема

<img width="719" height="3632" alt="Диаграмма без названия-Страница-8 drawio" src="https://github.com/user-attachments/assets/ed0d8f4f-dd22-413d-b2a9-bc7247fd6225" />


## 2. Реализация программы

```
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
```
## 3. Результаты работы программы

<img width="547" height="1365" alt="image" src="https://github.com/user-attachments/assets/10df9f31-6083-46d5-9ada-fd4ac9c0ed3d" />
<img width="531" height="612" alt="image" src="https://github.com/user-attachments/assets/9eec8bef-9012-4a19-ab75-9344b157faf4" />
<img width="515" height="1652" alt="image" src="https://github.com/user-attachments/assets/ab22c757-e028-4b46-807d-26294e24eeb5" />
<img width="513" height="1486" alt="image" src="https://github.com/user-attachments/assets/97faf5a6-8f56-4c79-834f-ffa5334e9619" />





## 4. Информация о разработчике

Плахута Александр Андреевич, бТИИ-262
