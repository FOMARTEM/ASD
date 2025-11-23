#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

#define TABLE_SIZE 20
#define MAX_STRING_LENGTH 50
#define HASHNUMBER 16

// Структура для элемента хэш-таблицы
typedef struct {
    char key[MAX_STRING_LENGTH];
    bool is_occupied;
    bool is_deleted; // для пометки удаленных элементов
} HashItem;

// Структура хэш-таблицы
typedef struct {
    HashItem* items;
    int size;
    int count;
} HashTable;

// Функция хэширования - метод деления
unsigned int hash_function(const char* key, int table_size) {
    unsigned int hash = 0;
    
    // Суммируем ASCII коды всех символов строки
    for (int i = 0; key[i] != '\0'; i++) {
        hash = hash * HASHNUMBER + key[i]; // HASHNUMBER - простое число для лучшего распределения
    }
    
    // Применяем метод деления
    return hash % table_size;
}

// Функция создания хэш-таблицы
HashTable* create_hash_table(int size) {
    HashTable* table = (HashTable*)malloc(sizeof(HashTable));
    table->size = size;
    table->count = 0;
    table->items = (HashItem*)calloc(size, sizeof(HashItem));
    
    // Инициализация всех элементов как пустых
    for (int i = 0; i < size; i++) {
        table->items[i].is_occupied = false;
        table->items[i].is_deleted = false;
        table->items[i].key[0] = '\0';
    }
    
    return table;
}

// Функция для поиска следующего доступного слота (открытая адресация)
int probe(HashTable* table, const char* key, int attempt) {
    return (hash_function(key, table->size) + attempt) % table->size;
}

// Функция вставки элемента в хэш-таблицу
bool hash_insert(HashTable* table, const char* key) {
    if (table->count >= table->size) {
        printf("Хэш-таблица переполнена!\n");
        return false;
    }
    
    int attempt = 0;
    int index;
    
    do {
        index = probe(table, key, attempt);
        
        // Если нашли пустой слот или удаленный элемент
        if (!table->items[index].is_occupied || table->items[index].is_deleted) {
            strcpy(table->items[index].key, key);
            table->items[index].is_occupied = true;
            table->items[index].is_deleted = false;
            table->count++;
            return true;
        }
        
        // Если ключ уже существует
        if (strcmp(table->items[index].key, key) == 0) {
            printf("Ключ '%s' уже существует в таблице\n", key);
            return false;
        }
        
        attempt++;
    } while (attempt < table->size);
    
    printf("Не удалось найти свободный слот для ключа '%s'\n", key);
    return false;
}

// Функция поиска элемента в хэш-таблице
int hash_search(HashTable* table, const char* key) {
    int attempt = 0;
    int index;
    
    do {
        index = probe(table, key, attempt);
        
        // Если нашли элемент и он не удален
        if (table->items[index].is_occupied && !table->items[index].is_deleted) {
            if (strcmp(table->items[index].key, key) == 0) {
                return index; // Найден
            }
        }
        
        // Если нашли пустой слот, который никогда не использовался
        if (!table->items[index].is_occupied && !table->items[index].is_deleted) {
            return -1; // Не найден
        }
        
        attempt++;
    } while (attempt < table->size);
    
    return -1; // Не найден
}

// Функция удаления элемента из хэш-таблицы
bool hash_delete(HashTable* table, const char* key) {
    int index = hash_search(table, key);
    
    if (index == -1) {
        printf("Ключ '%s' не найден для удаления\n", key);
        return false;
    }
    
    // Помечаем как удаленный (ленивое удаление)
    table->items[index].is_deleted = true;
    table->items[index].is_occupied = false;
    table->count--;
    
    return true;
}

// Функция вывода хэш-таблицы
void print_hash_table(HashTable* table) {
    printf("\n=== ХЭШ-ТАБЛИЦА (размер: %d, элементов: %d) ===\n", 
           table->size, table->count);
    printf("Индекс | Состояние     | Ключ\n");
    printf("-------+---------------+-----------------\n");
    
    for (int i = 0; i < table->size; i++) {
        printf("%6d | ", i);
        
        if (table->items[i].is_occupied && !table->items[i].is_deleted) {
            printf("занят       | %s\n", table->items[i].key);
        } else if (table->items[i].is_deleted) {
            printf("удален      | %s\n", table->items[i].key);
        } else {
            printf("свободен    | \n");
        }
    }
    printf("==========================================\n\n");
}

// Функция демонстрации процесса хэширования
void demonstrate_hashing_process(const char* key, int table_size) {
    printf("=== ДЕМОНСТРАЦИЯ ПРОЦЕССА ХЭШИРОВАНИЯ ===\n");
    printf("Ключ: '%s'\n", key);
    
    // Показываем вычисление хэша
    unsigned int hash = 0;
    printf("Вычисление хэша:\n");
    printf("hash = 0\n");
    
    for (int i = 0; key[i] != '\0'; i++) {
        printf("hash = hash * HASHNUMBER + '%c' (%d) = %d * HASHNUMBER + %d = %d\n", 
               key[i], key[i], hash, key[i], hash * HASHNUMBER + key[i]);
        hash = hash * HASHNUMBER + key[i];
    }
    
    unsigned int final_hash = hash % table_size;
    printf("Итоговый хэш: %d %% %d = %d\n", hash, table_size, final_hash);
    printf("==========================================\n\n");
}

// Функция освобождения памяти
void free_hash_table(HashTable* table) {
    free(table->items);
    free(table);
}

int main() {
    clock_t start, end;
    double cpu_time_used_ns;
    // Создаем хэш-таблицу
    HashTable* table = create_hash_table(TABLE_SIZE);
    
    // Демонстрируем процесс хэширования для нескольких ключей
    char* demo_keys[] = {"apple", "banana", "orange", "grape", NULL};
    
    for (int i = 0; demo_keys[i] != NULL; i++) {
        demonstrate_hashing_process(demo_keys[i], TABLE_SIZE);
    }
    
    // Вставляем элементы
    printf("=== ВСТАВКА ЭЛЕМЕНТОВ ===\n");
    char* keys_to_insert[] = {
        "apple", "banana", "orange", "grape", "kiwi", 
        "mango", "pear", "cherry", "apple", "melon"
    };
    
    for (int i = 0; i < 10; i++) {
        printf("Вставка ключа '%s': ", keys_to_insert[i]);
        if (hash_insert(table, keys_to_insert[i])) {
            printf("успешно\n");
        } else {
            printf("не удалось\n");
        }
    }
    
    print_hash_table(table);
    
    // Поиск элементов
    printf("=== ПОИСК ЭЛЕМЕНТОВ ===\n");
    char* keys_to_search[] = {"apple", "banana", "watermelon", "kiwi", "peach"};
    
    for (int i = 0; i < 5; i++) {
        start = clock();
        int index = hash_search(table, keys_to_search[i]);
        if (index != -1) {
            printf("Ключ '%s' найден по индексу %d\n", keys_to_search[i], index);
        } else {
            printf("Ключ '%s' не найден\n", keys_to_search[i]);
        }
        end = clock();
        cpu_time_used_ns = ((double)(end - start)) / CLOCKS_PER_SEC * 1e9;
    printf("Время выполнения: %.0f наносекунд\n", cpu_time_used_ns);
    printf("Время выполнения: %.3f миллисекунд\n", cpu_time_used_ns / 1e6);
    printf("Время выполнения: %.6f секунд\n", cpu_time_used_ns / 1e9);
    }
    printf("\n");
    
    // Демонстрация коллизий
    printf("=== ДЕМОНСТРАЦИЯ КОЛЛИЗИЙ ===\n");
    // Создаем небольшую таблицу для демонстрации коллизий
    HashTable* small_table = create_hash_table(5);
    
    char* collision_keys[] = {"abc", "bca", "cab", "xyz"};
    for (int i = 0; i < 4; i++) {
        printf("Вставка '%s': хэш = %d, ", 
               collision_keys[i], hash_function(collision_keys[i], 5));
        if (hash_insert(small_table, collision_keys[i])) {
            printf("успешно\n");
        } else {
            printf("коллизия - используется пробирование\n");
        }
    }
    
    print_hash_table(small_table);
    
    // Удаление элементов
    printf("=== УДАЛЕНИЕ ЭЛЕМЕНТОВ ===\n");
    char* keys_to_delete[] = {"banana", "grape", "nonexistent"};
    
    for (int i = 0; i < 3; i++) {
        printf("Удаление ключа '%s': ", keys_to_delete[i]);
        if (hash_delete(table, keys_to_delete[i])) {
            printf("успешно\n");
        } else {
            printf("не удалось\n");
        }
    }
    
    print_hash_table(table);
    
    // Попытка вставить элемент после удаления (демонстрация повторного использования)
    printf("=== ПОВТОРНАЯ ВСТАВКА ПОСЛЕ УДАЛЕНИЯ ===\n");
    printf("Вставка ключа 'grape' (ранее удален): ");
    hash_insert(table, "grape");
    printf("Вставка ключа 'berry' (новый): ");
    hash_insert(table, "berry");
    
    print_hash_table(table);
    
    // Статистика
    printf("=== СТАТИСТИКА ===\n");
    printf("Коэффициент заполнения: %.2f%%\n", 
           (float)table->count / table->size * 100);
    printf("Размер таблицы: %d\n", table->size);
    printf("Количество элементов: %d\n", table->count);
    printf("Свободных ячеек: %d\n", table->size - table->count);
    
    // Освобождение памяти
    free_hash_table(table);
    free_hash_table(small_table);
    
    return 0;
}