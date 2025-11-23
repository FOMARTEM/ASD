#include <stdio.h>
#include <limits.h>
#include <time.h>

#define MAX_AMOUNT 1000
#define MAX_COINS 100

//Просто отдаёт 
int minCoinsLimited(int coins[], int counts[], int n, int amount) {
    // dp[i] будет хранить минимальное количество монет для суммы i
    int dp[MAX_AMOUNT + 1];
    int used[MAX_AMOUNT + 1][MAX_COINS] = {0};
    
    // Инициализация
    for (int i = 0; i <= amount; i++) {
        dp[i] = INT_MAX;
    }
    dp[0] = 0;
    
    for (int i = 0; i < n; i++) {
        // Временный массив для отслеживания использования монет
        int temp[MAX_AMOUNT + 1];
        for (int j = 0; j <= amount; j++) {
            temp[j] = 0;
        }
        
        for (int j = coins[i]; j <= amount; j++) {
            if (dp[j - coins[i]] != INT_MAX && 
                dp[j] > dp[j - coins[i]] + 1 &&
                temp[j - coins[i]] < counts[i]) {
                
                dp[j] = dp[j - coins[i]] + 1;
                temp[j] = temp[j - coins[i]] + 1;
                
                // Копируем информацию об использовании монет
                for (int k = 0; k < n; k++) {
                    used[j][k] = used[j - coins[i]][k];
                }
                used[j][i] = used[j - coins[i]][i] + 1;
            }
        }
    }
    
    return dp[amount];
}

// Отдаёт сначала большие потом мелкие
int minCoinsLimitedGreedy(int coins[], int counts[], int n, int amount) {
    int total = 0;
    int used[MAX_COINS] = {0};

    // Жадный выбор
    for (int i = n-1; i > -1 && amount > 0; i--) {
        int maxUse = counts[i] < amount / coins[i] ? counts[i] : amount / coins[i];
        used[i] = maxUse;
        total += maxUse;
        amount -= maxUse * coins[i];
        /*
        if (amount == 0) {
            return total;
        }
        */
    }
    
    if (amount != 0) {
        return -1; // Невозможно набрать сумму
    }
    
    return total;
}

int main() {
    clock_t start, end;
    double cpu_time_used_ns;

    //test1
    int coins[] = {1,3,4};
    int counts[] = {10,10,10};
    int n = sizeof(coins) / sizeof(coins[0]);
    int amount = 30;

    //test2
    /*
    int coins[] = {1, 5, 10, 25};
    int counts[] = {10, 5, 3, 2};
    int n = sizeof(coins) / sizeof(coins[0]);
    int amount = 47;
    */

    int result;
    
    printf("Номиналы монет: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", coins[i]);
    }
    printf("\n");
    
    printf("Количество монет: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", counts[i]);
    }
    printf("\n");
    
    printf("Целевая сумма: %d\n", amount);

    start = clock();

    result = minCoinsLimited(coins, counts, n, amount);
    
    if (result != -1) {
        printf("Минимальное количество монет: %d\n", result);
    } else {
        printf("Невозможно набрать сумму с заданными монетами\n");
    }

    end = clock();

    cpu_time_used_ns = ((double)(end - start)) / CLOCKS_PER_SEC * 1e9;
    printf("Время выполнения: %.0f наносекунд\n", cpu_time_used_ns);
    printf("Время выполнения: %.3f миллисекунд\n", cpu_time_used_ns / 1e6);
    printf("Время выполнения: %.6f секунд\n", cpu_time_used_ns / 1e9);
    
    start = clock();

    result = minCoinsLimitedGreedy(coins, counts, n, amount);
    
    if (result != -1) {
        printf("Минимальное количество монет: %d\n", result);
    } else {
        printf("Невозможно набрать сумму с заданными монетами\n");
    }

    end = clock();

    cpu_time_used_ns = ((double)(end - start)) / CLOCKS_PER_SEC * 1e9;
    printf("Время выполнения: %.0f наносекунд\n", cpu_time_used_ns);
    printf("Время выполнения: %.3f миллисекунд\n", cpu_time_used_ns / 1e6);
    printf("Время выполнения: %.6f секунд\n", cpu_time_used_ns / 1e9);
    

    
    return 0;
}