#include <stdio.h>
#include <stdlib.h>
#include <time.h>


void bubbleSort(int m[], int N) {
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

// Функция последовательного поиска наиболее близкого элемента
int sequential_search_closest(int arr[], int n, int target) {
    if (n <= 0) return -1;
    
    int closest = arr[0];
    int min_diff = abs(arr[0] - target);
    
    for (int i = 1; i < n; i++) {
        int diff = abs(arr[i] - target);
        if (diff < min_diff) {
            min_diff = diff;
            closest = arr[i];
        }
        if (min_diff == 0) {
            return closest;
        }
    }
    
    return closest;
}

// Функция интерполирующего поиска наиболее близкого элемента
int interpolation_search_closest(int arr[], int n, int target) {
    if (n <= 0) return -1;
    
    int low = 0;
    int high = n - 1;
    
    // Если target за пределами массива, возвращаем крайний элемент
    if (target <= arr[low]) return arr[low];
    if (target >= arr[high]) return arr[high];
    
    // Интерполирующий поиск
    while (low <= high && target >= arr[low] && target <= arr[high]) {
        if (low == high) {
            return arr[low];
        }
        
        // Формула интерполяции для определения позиции
        int pos = low + ((double)(high - low) / (arr[high] - arr[low])) * (target - arr[low]);
        
        // Защита от выхода за границы
        if (pos < low) pos = low;
        if (pos > high) pos = high;
        
        if (arr[pos] == target) {
            return arr[pos];
        }
        
        if (arr[pos] < target) {
            low = pos + 1;
        } else {
            high = pos - 1;
        }
    }
    
    // После завершения поиска находим наиболее близкий элемент среди arr[low] и arr[high]
    int diff_low = abs(arr[low] - target);
    int diff_high = abs(arr[high] - target);
    
    return (diff_low <= diff_high) ? arr[low] : arr[high];
}

// Функция для чтения массива из файла
int* read_array_from_file(const char* filename, int* n) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Ошибка: невозможно открыть файл %s\n", filename);
        return NULL;
    }
    
    if (fscanf(file, "%d", n) != 1) {
        printf("Ошибка: не удалось прочитать размер массива\n");
        fclose(file);
        return NULL;
    }
    
    if (*n <= 0) {
        printf("Ошибка: неверный размер массива %d\n", *n);
        fclose(file);
        return NULL;
    }
    
    int* arr = (int*)malloc(*n * sizeof(int));
    if (arr == NULL) {
        printf("Ошибка: не удалось выделить память\n");
        fclose(file);
        return NULL;
    }
    
    for (int i = 0; i < *n; i++) {
        if (fscanf(file, "%d", &arr[i]) != 1) {
            printf("Ошибка: не удалось прочитать элемент %d\n", i);
            free(arr);
            fclose(file);
            return NULL;
        }
    }
    
    fclose(file);
    return arr;
}

// Функция для проверки отсортированности массива
int is_sorted(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        if (arr[i] < arr[i-1]) {
            return 0;
        }
    }
    return 1;
}

int main(int argc, char* argv[]) {
    clock_t start, end;
    double cpu_time_used_ns;

    if (argc != 2) {
        printf("Использование: %s <имя_файла>\n", argv[0]);
        return 1;
    }
    
    int n;
    int* arr = read_array_from_file(argv[1], &n);
    if (arr == NULL) {
        return 1;
    }

    
    // Проверяем, отсортирован ли массив
    if (!is_sorted(arr, n)) {
        printf("Предупреждение: массив не отсортирован. Сортирумся.\n");
        bubbleSort(arr, n);
    }
    
    printf("Массив из %d элементов успешно загружен из файла %s\n", n, argv[1]);
    printf("Первые 10 элементов: ");
    for (int i = 0; i < (n < 10 ? n : 10); i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    
    int target;
    printf("Введите целевое значение для поиска: ");
    if (scanf("%d", &target) != 1) {
        printf("Ошибка: неверный ввод\n");
        free(arr);
        return 1;
    }
    
    // Последовательный поиск
    printf("\n=== ПОСЛЕДОВАТЕЛЬНЫЙ ПОИСК ===\n");

    start = clock();

    int seq_result = sequential_search_closest(arr, n, target);

    end = clock();

    cpu_time_used_ns = ((double)(end - start)) / CLOCKS_PER_SEC * 1e9;
    printf("%ld\n", start);
    printf("%ld\n", end);
    printf("Наиболее близкий элемент: %d\n", seq_result);
    printf("Разница: %d\n", abs(seq_result - target));
    printf("Время выполнения: %.0f наносекунд\n", cpu_time_used_ns);
    printf("Время выполнения: %.3f миллисекунд\n", cpu_time_used_ns / 1e6);
    printf("Время выполнения: %.6f секунд\n", cpu_time_used_ns / 1e9);
    
    
    // Интерполирующий поиск
    printf("\n=== ИНТЕРПОЛИРУЮЩИЙ ПОИСК ===\n");
    
    start = clock();
    
    int interp_result = interpolation_search_closest(arr, n, target);
    
    end = clock();
    
    cpu_time_used_ns = ((double)(end - start)) / CLOCKS_PER_SEC * 1e9;
    printf("%ld\n", start);
    printf("%ld\n", end);
    printf("Наиболее близкий элемент: %d\n", interp_result);
    printf("Разница: %d\n", abs(interp_result - target));
    printf("Время выполнения: %.0f наносекунд\n", cpu_time_used_ns);
    printf("Время выполнения: %.3f миллисекунд\n", cpu_time_used_ns / 1e6);
    printf("Время выполнения: %.6f секунд\n", cpu_time_used_ns / 1e9);
    
    /*
    // Сравнение результатов
    printf("\n=== СРАВНЕНИЕ РЕЗУЛЬТАТОВ ===\n");
    if (seq_result == interp_result) {
        printf("Оба алгоритма дали одинаковый результат: %d\n", seq_result);
    } else {
        printf("Алгоритмы дали разные результаты:\n");
        printf("Последовательный поиск: %d (разница: %d)\n", seq_result, abs(seq_result - target));
        printf("Интерполирующий поиск: %d (разница: %d)\n", interp_result, abs(interp_result - target));
        
        // Определяем, какой результат лучше
        int diff_seq = abs(seq_result - target);
        int diff_interp = abs(interp_result - target);
        
        if (diff_seq < diff_interp) {
            printf("Последовательный поиск дал лучший результат\n");
        } else if (diff_interp < diff_seq) {
            printf("Интерполирующий поиск дал лучший результат\n");
        } else {
            printf("Оба результата одинаково близки к целевому значению\n");
        }
    }
    */
    
    free(arr);
    return 0;
}