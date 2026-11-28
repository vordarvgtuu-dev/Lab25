#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#define K 10   
#define N 100  
#define R 30   



int rand10(int mmax) {
    return 1 + rand() % mmax;
}


double rand_double(double dmin, double dmax) {
    return dmin + ((double)rand() / RAND_MAX) * (dmax - dmin);
}

int* rand10_arr(int n, int mmax) {
    int* arr = (int*)malloc(n * sizeof(int));
    if (arr == NULL) return NULL;
    for (int i = 0; i < n; i++) {
        arr[i] = rand10(mmax);
    }
    return arr;
}

double* rand_double_arr(int n, double dm) {
    double* arr = (double*)malloc(n * sizeof(double));
    if (arr == NULL) return NULL;
    for (int i = 0; i < n; i++) {
        arr[i] = rand_double(-dm, dm);
    }
    return arr;
}



void build_histogram(void) {
    int counter[K] = { 0 };
    int* array = rand10_arr(N, K); 
    if (array == NULL) return;

    for (int i = 0; i < N; i++) {
        counter[array[i] - 1]++;
    }




    int nmax = 0;
    for (int i = 1; i < K; i++) {
        if (counter[i] > counter[nmax]) {
            nmax = i;
        }
    }

    printf("\nЗАДАНИЕ 3: Гистограмма частоты выпадения чисел от 1 до %d (всего %d чисел)\n", K, N);
    for (int i = 0; i < K; i++) {
        // Формула из методички: x = counter[i] / counter[nmax] * R
        int stars = 0;
        if (counter[nmax] > 0) {
            stars = (int)((double)counter[i] / counter[nmax] * R + 0.5);
        }

        printf("%2d (%2d раз): ", i + 1, counter[i]);
        for (int s = 0; s < stars; s++) {
            putchar('*');
        }
        putchar('\n');
    }

    free(array); 
}




void swap_even_max_odd_min(int* arr, int n) {
    if (n < 2) return;


    int even_max_idx = 0;
    int odd_min_idx = 1;

    for (int i = 0; i < n; i++) {
        if (i % 2 == 0) {
            if (arr[i] > arr[even_max_idx]) {
                even_max_idx = i;
            }
        }
        else {
            if (arr[i] < arr[odd_min_idx]) {
                odd_min_idx = i;
            }
        }
    }

    printf("Максимум на четной позиции [%d] = %d, минимум на нечетной [%d] = %d\n",
        even_max_idx, arr[even_max_idx], odd_min_idx, arr[odd_min_idx]);


    int temp = arr[even_max_idx];
    arr[even_max_idx] = arr[odd_min_idx];
    arr[odd_min_idx] = temp;
}

int main(void) {
    SetConsoleOutputCP(65001);


    srand((unsigned int)time(NULL));


    printf("ЗАДАНИЕ 1: Игра 'Угадай число'\n");
    int m = 1 + rand() % 10;
    int k;
    printf("Компьютер загадал число от 1 до 10. Попробуйте угадать: ");
    scanf("%d", &k);

    if (k == m) {
        printf("Поздравляю! Вы угадали число %d!\n", m);
    }
    else {
        printf("Не угадали. Было загадано число %d.\n", m);
    }

    printf("\nЗАДАНИЕ 2: Генерация случайных чисел\n");
    printf("Одно целое (1..50): %d\n", rand10(50));
    printf("Одно вещественное (-5.0..5.0): %.3lf\n", rand_double(-5.0, 5.0));

    int n_test = 6;
    int* int_seq = rand10_arr(n_test, 20);
    printf("Массив из %d целых (1..20): ", n_test);
    for (int i = 0; i < n_test; i++) printf("%d ", int_seq[i]);
    printf("\n");

    double* dbl_seq = rand_double_arr(n_test, 10.0);
    printf("Массив из %d вещественных (-10..10): ", n_test);
    for (int i = 0; i < n_test; i++) printf("%.2lf ", dbl_seq[i]);
    printf("\n");

    //  Гистограмма
    build_histogram();

    printf("\nДЗ (Вариант 6): Обмен max на четных и min на нечетных позициях\n");
    printf("Исходный массив: ");
    for (int i = 0; i < n_test; i++) printf("%d ", int_seq[i]);
    printf("\n");

    swap_even_max_odd_min(int_seq, n_test);

    printf("Массив после обмена: ");
    for (int i = 0; i < n_test; i++) printf("%d ", int_seq[i]);
    printf("\n");

    free(int_seq);
    free(dbl_seq);

    return 0;

}

