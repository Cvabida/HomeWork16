#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <locale.h>

double* full_elements(double* ptr_array, int size);
int put_elements(double* ptr_array, int size);
int delete_k(double* ptr_arr, int size, int k);

double* generate_random_array(int* size);
double* create_d_array(double* a, int a_size, double* b, int b_size, int* d_size);

int main() {
    setlocale(LC_CTYPE, "RUS");
    printf("=== ГЕНЕРАЦИЯ ТРЕХ СЛУЧАЙНЫХ МАССИВОВ ===\n");

    int a_size, b_size, c_size;
    double* a = generate_random_array(&a_size);
    double* b = generate_random_array(&b_size);
    double* c = generate_random_array(&c_size);

    printf("\nМассив a:\n");
    put_elements(a, a_size);

    printf("\nМассив b:\n");
    put_elements(b, b_size);

    printf("\nМассив c:\n");
    put_elements(c, c_size);

    printf("\n=== СОЗДАНИЕ НОВОГО МАССИВА d ===\n");
    printf("Массив d: четные элементы a чередуются с нечетными элементами b\n");

    int d_size;
    double* d = create_d_array(a, a_size, b, b_size, &d_size);

    printf("\nМассив d:\n");
    put_elements(d, d_size);

    printf("\n=== ДЕМОНСТРАЦИЯ ФУНКЦИИ DELETE_K ===\n");
    printf("Удалим элемент с индексом 2 из массива d:\n");

    if (d_size > 2) {
        d_size = delete_k(d, d_size, 2);
        printf("Массив d после удаления элемента с индексом 2:\n");
        put_elements(d, d_size);
    }

    printf("\n=== ОСВОБОЖДЕНИЕ ПАМЯТИ ===\n");
    free(a);
    free(b);
    free(c);
    free(d);
    printf("Память успешно освобождена.\n");

    return 0;
}

double* full_elements(double* ptr_array, int size) {
    for (int i = 0; i < size; i++) {
        ptr_array[i] = (rand() / (double)RAND_MAX) * 200.0 - 100.0;
    }
    return ptr_array;
}

int put_elements(double* ptr_array, int size) {
    if (size <= 0) {
        printf("Массив пуст\n");
        return 0;
    }

    printf("Элементы массива (%d элементов):\n", size);
    for (int i = 0; i < size; i++) {
        printf("  [%2d] = %10.4f", i, ptr_array[i]);
        if ((i + 1) % 3 == 0 || i == size - 1) {
            printf("\n");
        }
    }
    return 1;
}

int delete_k(double* ptr_arr, int size, int k) {
    if (k < 0 || k >= size) {
        printf("Ошибка: индекс %d выходит за границы массива [0, %d]\n", k, size - 1);
        return size;
    }

    for (int i = k; i < (size - 1); i++) {
        ptr_arr[i] = ptr_arr[i + 1];
    }

    return size - 1;
}

double* generate_random_array(int* size) {
    *size = rand() % 41 + 10;

    double* array = (double*)malloc(*size * sizeof(double));

    if (array == NULL) {
        printf("Ошибка выделения памяти!\n");
        exit(1);
    }

    array = full_elements(array, *size);

    return array;
}

double* create_d_array(double* a, int a_size, double* b, int b_size, int* d_size) {
    int max_elements = ((a_size + 1) / 2) * 2;

    double* d = (double*)malloc(max_elements * sizeof(double));

    if (d == NULL) {
        printf("Ошибка выделения памяти для массива d!\n");
        *d_size = 0;
        return NULL;
    }

    int d_index = 0;
    int b_index = 1;

    for (int a_index = 0; a_index < a_size; a_index += 2) {
        d[d_index++] = a[a_index];

        if (b_index < b_size) {
            d[d_index++] = b[b_index];
            b_index += 2;
        }
        else {

            break;
        }
    }

    if (d_index > 0 && (d_index % 2 == 1)) {

        d_index--;
    }

    *d_size = d_index;

    if (d_index == 0) {
        free(d);
        return NULL;
    }

    return d;


}