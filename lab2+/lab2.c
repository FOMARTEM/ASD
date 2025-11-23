#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10
#define R 50

typedef struct numbers {
    int mass[N];
    int first;
    int last;
}numbers;

void printArrayF(numbers fifo) {
    //проверка на пустую очередь
    if (fifo.first == -1 || fifo.last == -1) {
        printf("Очередь пустая\n");
        return;
    }

    //вывод 1 элемента если длина равна 1
    if (fifo.first == fifo.last) {
        printf("%d \n", fifo.mass[fifo.first]);
        return;
    }


    if (fifo.first < fifo.last) {
        for (int i = fifo.first; i < fifo.last; i++) {
            printf("%d ", fifo.mass[i]);
        }
    }

    if (fifo.first > fifo.last) {
        for (int i = fifo.first; i < N; i++) {
            printf("%d ", fifo.mass[i]);
        }
        // Затем от начала до j
        for (int i = 0; i < fifo.last; i++) {
            printf("%d ", fifo.mass[i]);
        }
    }

    printf("\n");
}

void printArrayL(numbers lifo) {
    if (lifo.first == -1 && lifo.last == -1) {
        printf("Стек пустой\n");
        return;
    }
    //вывод 1 элемента если длина равна 1
    if (lifo.first == lifo.last) {
        printf("%d \n", lifo.mass[lifo.first]);
        return;
    }

    if (lifo.last > lifo.first) {
        for (int i = lifo.last; i > lifo.first - 1; i--) {
            printf("%d ", lifo.mass[i]);
        }
    }
    
    //вот бы кто то починил эту штуку...
    //printf("%d > %d = %d",lifo.last, lifo.first, lifo.last > lifo.first);
    if (lifo.last < lifo.first) {
        for (int i = lifo.last; i > -1; i--) {
            printf("%d ", lifo.mass[i]);
        }
        // Затем от начала до j
        for (int i = N-1; i <= lifo.first; i--) {
            printf("%d ", lifo.mass[i]);
        }
    }
    
    printf("\n");
}

int main(int argc, char const *argv[]) {
    int x, a, b, xa, xb;

    clock_t start, end;
    double cpu_time_used_ns;

    numbers fifo;
    numbers lifo;

    numbers fifoA;
    numbers lifoA;

    srand(time(NULL));

    x = 0;

    //заполнение очереди и стека
    for (int i = 0; i < N; i++) {
        int temp = rand()%R;
        //printf("%d ", temp);
        fifo.mass[i] = temp;
        lifo.mass[i] = temp;
        x+=temp; // для рассчёта среднего арифметического
    }

    printf("\n");
    
    fifo.first = 0;
    fifo.last = N;
    printf("%d -- %d \n", fifo.first, fifo.last);
    

    lifo.first = 0;
    lifo.last = N - 1;
    printf("%d -- %d \n", lifo.first, lifo.last);

    x/=N;

    printf("Вывод FIFO:\n");
    printArrayF(fifo);
    printf("Вывод LIFO:\n");
    printArrayL(lifo);

    // вывод среднего арифмитического
    printf("Среднее арифмитическое %d\n", x);

    //ввод чисел
    printf("Введите число A: ");
    scanf("%d", &a);
    printf("Введите число B: ");
    scanf("%d", &b);

    xa = x*a;
    xb = x*b;
    printf("xa -- %d\nxb -- %d\n", xa, xb);

    fifoA.first = 0;
    fifoA.last = 0;

    lifoA.first = 0;
    lifoA.last = 0;

    //алгоритм для FIFO
    start = clock();
    
    //иду с first в сторону end
    //если элемент не в промежутке [a*x;b*x] то записываю в очередь fifoA и увеличиваю end
    //если нет то пропускаю

    //вывод 1 элемента если длина равна 1
    if (fifo.first == fifo.last) {
        if (fifo.mass[fifo.first] < xa || fifo.mass[fifo.first] > xb)
            fifoA.mass[0] = fifo.mass[fifo.first];
    }

    if (fifo.first < fifo.last) {
        //printf("A\n");
        for (int i = fifo.first; i < fifo.last; i++) {
            //printf("%d - %d - %d * %d = %d\n", i, fifo.mass[i], fifo.mass[i] < xa, fifo.mass[i] > xb, fifo.mass[i] < xa || fifo.mass[i] > xb);
            if (fifo.mass[i] < xa || fifo.mass[i] > xb) {
               // printf("\t%d - %d\n", i, fifo.mass[i]);
                fifoA.mass[fifoA.last] = fifo.mass[i];
                //printf("\t%d\n",fifoA.mass[fifoA.last]);
                fifoA.last++;
            }
        }
    }

    if (fifo.first > fifo.last) {
        for (int i = fifo.first; i < N; i++) {
            if (fifo.mass[i] < xa || fifo.mass[i] > xb) {
                fifoA.mass[fifoA.last] = fifo.mass[i];
                fifoA.last++;
            }
        }
        // Затем от начала до j
        for (int i = 0; i < fifo.last; i++) {
            if (fifo.mass[i] < xa || fifo.mass[i] > xb) {
                fifoA.mass[fifoA.last] = fifo.mass[i];
                fifoA.last++;
            }
        }
    }
    
    end = clock();

    cpu_time_used_ns = ((double)(end - start)) / CLOCKS_PER_SEC * 1e9;
    printf("fAf - %d\nfAe - %d\n", fifoA.first, fifoA.last);
    printf("Итоговая очередь:\n");
   // printArrayF(fifoA);
    printf("Время выполнения: %.0f наносекунд\n", cpu_time_used_ns);
    printf("Время выполнения: %.3f миллисекунд\n", cpu_time_used_ns / 1e6);
    printf("Время выполнения: %.6f секунд\n", cpu_time_used_ns / 1e9);

    //алгоритм для FILO
    start = clock();
    
    if (lifo.first == lifo.last) {
        if (lifo.mass[lifo.first] < xa || lifo.mass[lifo.first] > xb)
            lifoA.mass[0] = lifo.mass[lifo.first];
    }

    if (lifo.last > lifo.first) {
        //printf("или тут\n");
        for (int i = lifo.last + 1; i > lifo.first - 1; i--) {
            //printf("%d\t", i);
            if (lifo.mass[i] < xa || lifo.mass[i] > xb) {
                lifoA.mass[lifoA.last] = lifo.mass[i];
                lifoA.last++;
            }
        }
    }

    if (lifo.last < lifo.first) {
        printf("Я тут\n");
        for (int i = lifo.last; i > -1; i--) {
            if (lifo.mass[i] < xa || lifo.mass[i] > xb) {
                lifoA.mass[lifoA.last] = lifo.mass[i];
                lifoA.last++;
            }
        }
        // Затем от начала до j
        for (int i = N-1; i <= lifo.first; i--) {
            if (lifo.mass[i] < xa || lifo.mass[i] > xb) {
                lifoA.mass[lifoA.last] = lifo.mass[i];
                lifoA.last++;
            }
        }
    }
    

    end = clock();

    cpu_time_used_ns = ((double)(end - start)) / CLOCKS_PER_SEC * 1e9;

    printf("Итоговый стек:\n");
    //printArrayL(lifoA);
    printf("Время выполнения: %.0f наносекунд\n", cpu_time_used_ns);
    printf("Время выполнения: %.3f миллисекунд\n", cpu_time_used_ns / 1e6);
    printf("Время выполнения: %.6f секунд\n", cpu_time_used_ns / 1e9);
   

    return 0;
}

/*
    Задание: разработать для решения поставленной задачи алгоритм;
     реализовать полученный алгоритм с использованием линейных структур данных заданных типов.
      Одна из заданных  структур должна быть реализована самостоятельно, без использования готовых библиотек;
       вторая структура может быть как реализована самостоятельно, так и взята из STL.
*/

/*
    Вариант 13
    Из числовой последовательности найти удалить все элементы, лежащие в промежутке [A*X; B*X],
     где X – среднее арифметическое элементов последовательности, A и B – задаваемые пользователем коэффициенты

    Очередь FIFO / Стек LIFO
*/
