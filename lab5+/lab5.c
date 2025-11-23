#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10000
#define RI 50

//вывод массива
void print_arr(int* m) {
    for (int i = 0; i < N; i++) {
        printf("%d, ", m[i]);
    }
    printf("\n");
}

//сортировка пузырьком
void bubbleSort(int m[]) {
    for (int i = 0; i < N - 1; i++) {
        for (int j = 0; j < N - i - 1; j++) {
            if (m[j] > m[j + 1]) {
                // Обмен элементов
                int temp = m[j];
                m[j] = m[j + 1];
                m[j + 1] = temp;
            }
        }
    }
}

//сортировка слиянием
void merge(int arr[], int left, int mid, int right) {
    int i, j, k;
    int n1 = mid - left + 1;
    int n2 = right - mid;
    
    // Создаем временные массивы
    int *L = (int*)malloc(n1 * sizeof(int));
    int *R = (int*)malloc(n2 * sizeof(int));
    
    // Копируем данные во временные массивы
    for (i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];
    
    // Слияние временных массивов обратно в arr[left..right]
    i = 0;  // Начальный индекс первого подмассива
    j = 0;  // Начальный индекс второго подмассива
    k = left;  // Начальный индекс merged подмассива
    
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }
    
    // Копируем оставшиеся элементы L[], если есть
    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }
    
    // Копируем оставшиеся элементы R[], если есть
    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }
    
    free(L);
    free(R);
}

void mergeSort(int m[], int left, int right) {
    if (left < right) {
        // Находим среднюю точку
        int mid = left + (right - left) / 2;
        
        // Сортируем первую и вторую половины
        mergeSort(m, left, mid);
        mergeSort(m, mid + 1, right);
        
        // Сливаем отсортированные половины
        merge(m, left, mid, right);
    }
}

int main(int argc, char const *argv[]) {
    int mass_b[N], mass_s[N];

    clock_t start, end;
    double cpu_time_used_ns;
    //зерно рандома
    srand(time(NULL));

    //заполнение массива 
    for (int i = 0; i < N; i++) {
        int temp = rand()%RI;
        printf("%d, ", temp);
        mass_b[i] = temp;
        mass_s[i] = temp;
    }
    printf("\n");

    printf("Сортировка пузырьком:\n");
    start = clock();
    //сортировка пузырьком
    bubbleSort(mass_b);

    end = clock();

    cpu_time_used_ns = ((double)(end - start)) / CLOCKS_PER_SEC * 1e9;
    printf("Отсортированный массив:\n");
    print_arr(mass_b);
    printf("Время выполнения: %.0f наносекунд\n", cpu_time_used_ns);
    printf("Время выполнения: %.3f миллисекунд\n", cpu_time_used_ns / 1e6);
    printf("Время выполнения: %.6f секунд\n", cpu_time_used_ns / 1e9);

    printf("Сортировка слиянием:\n");
    start = clock();
    //сортировка слиянием
    mergeSort(mass_s, 0, N);

    end = clock();

    cpu_time_used_ns = ((double)(end - start)) / CLOCKS_PER_SEC * 1e9;
    printf("Отсортированный массив:\n");
    print_arr(mass_s);
    printf("Время выполнения: %.0f наносекунд\n", cpu_time_used_ns);
    printf("Время выполнения: %.3f миллисекунд\n", cpu_time_used_ns / 1e6);
    printf("Время выполнения: %.6f секунд\n", cpu_time_used_ns / 1e9);
    

    return 0;
}
