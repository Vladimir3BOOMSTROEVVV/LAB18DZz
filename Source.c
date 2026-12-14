#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include "functions.h"

int main(void) {
    setlocale(LC_CTYPE, "RUS");

    Train trains[MAX_TRAINS];
    int n = readfile("input.txt", trains, MAX_TRAINS);

    if (n <= 0) {
        printf("Не удалось прочитать данные из файла.\n");
        return 1;
    }

    printf("Прочитано поездов: %d\n\n", n);
    printf("Поезда в пути больше 7 часов 20 минут:\n");

    int found = 0;
    for (int i = 0; i < n; i++) {
        if (check(trains[i])) {
            print_train(trains[i]);
            found = 1;
        }
    }

    if (!found) {
        printf("Таких поездов не найдено.\n");
    }

    if (writefile("trains.txt", trains, n) == 1) {
        printf("\nДанные успешно записаны в файл trains.txt\n");
    }
    else {
        printf("\nОшибка записи в файл!\n");
    }

    return 0;
}
