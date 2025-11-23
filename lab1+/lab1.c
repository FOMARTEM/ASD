#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>


#define K 3
#define R 100

/*
    Вариант 13
    1) Создаём массив при помощи рандома на K элементов
    2.1) Сортировка  
    2.2) Простой перебор всех значений
    3) Вывод элеммента
*/

// функция которая идёт по массиву и ищет самую большую разницу
int FindLongestElement(int* mass, int element) {
    int def = 0;
    int now = 0;

    for (int i = 0; i < K; i++) {
        int temp = abs(element - mass[i]);
        //printf("%d\n", temp); //лог
        if (temp > def) {
            now = mass[i];
            def = temp;
        }
    }

    return now;
}

int FindLongestElementNew(int* mass, int element) {
    int t1, t2;
    t1 = abs(mass[0] - element);
    t2 = abs(mass[K-1] - element);

    if (t1 > t2) 
        return mass[0];

    return mass[K-1];

}


void swap(int *xp, int *yp) {
    int temp = *xp;
    *xp = *yp;
    *yp = temp;
}

// Функция сортировки пузырьком
void bubbleSort(int arr[], int n) {
    int i, j;
    int swapped;
    for (i = 0; i < n - 1; i++) {
        swapped = 0; 
        for (j = 0; j < n - 1 - i; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(&arr[j], &arr[j + 1]);
                swapped = 1;
            }
        }
        if (swapped == 0) {
            break;
        }
    }
}

void printArray(int arr[], int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

//В последовательности чисел найти элемент, наиболее далекий от заданного
//В последовательности чисел найти элемент значение которого имеет наибольшую разницу
int main() {
    srand(time(NULL));
    clock_t start, end;
    double cpu_time_used_ns;

    int mass[K];
    int elem = 100;
    int otvet;

    for (int i = 0; i < K; i++) {
        mass[i] = rand()%R;
        //mass[i] = 1;
    }

    printArray(mass, K);

    start = clock();
    
    otvet = FindLongestElement(mass, elem);

    end = clock();

    cpu_time_used_ns = ((double)(end - start)) / CLOCKS_PER_SEC * 1e9;

    printf("Для числа %d, наиболее далёким по значению является число %d нашей последовательности \n", elem, otvet);
    printf("Время выполнения: %.0f наносекунд\n", cpu_time_used_ns);
    printf("Время выполнения: %.3f миллисекунд\n", cpu_time_used_ns / 1e6);
    printf("Время выполнения: %.6f секунд\n", cpu_time_used_ns / 1e9);


    //алкоритм №2

    start = clock();
   
    bubbleSort(mass, K);
   
    printArray(mass, K);
   
    otvet = FindLongestElementNew(mass, elem);

    end = clock();

    cpu_time_used_ns = ((double)(end - start)) / CLOCKS_PER_SEC * 1e9;

    printf("Для числа %d, наиболее далёким по значению является число %d нашей последовательности \n", elem, otvet);
    printf("Время выполнения: %.0f наносекунд\n", cpu_time_used_ns);
    printf("Время выполнения: %.3f миллисекунд\n", cpu_time_used_ns / 1e6);
    printf("Время выполнения: %.6f секунд\n", cpu_time_used_ns / 1e9);


    return 0;
}



/*
    В первом варианте сложность алгоритма O(n), где n количество элементов в массиве
    Во втором варианте сложность алгоритма O(n**2), в силу пузырьковой сортировки

    Пример отчёта
*/