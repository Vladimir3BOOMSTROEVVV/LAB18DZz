#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include "functions.h"

int readfile(const char* fname, Train trains[], int max_n) {
    FILE* f = fopen(fname, "rt");
    if (f == NULL) {
        printf("Ошибка открытия файла %s для чтения!\n", fname);
        return -1;
    }

    int count = 0;
    while (count < max_n &&
        fscanf(f, "%d %29s %d %d %29s %d %d",
            &trains[count].num,
            trains[count].punkt_otb, &trains[count].h_otb, &trains[count].m_otb,
            trains[count].punkt_prib, &trains[count].h_prib, &trains[count].m_prib) == 7) {
        count++;
    }

    fclose(f);
    return count; // возвращаем, сколько поездов удалось прочитать
}

Train input_train(void) {
    Train t;
    printf("Номер поезда: ");
    scanf("%d", &t.num);
    printf("Пункт отбытия: ");
    scanf("%29s", t.punkt_otb);
    printf("Время отбытия (часы минуты): ");
    scanf("%d %d", &t.h_otb, &t.m_otb);
    printf("Пункт прибытия: ");
    scanf("%29s", t.punkt_prib);
    printf("Время прибытия (часы минуты): ");
    scanf("%d %d", &t.h_prib, &t.m_prib);
    printf("\n");
    return t;
}

void print_train(Train t) {
    printf("Поезд %d: %s (%02d:%02d) -> %s (%02d:%02d)\n",
        t.num, t.punkt_otb, t.h_otb, t.m_otb,
        t.punkt_prib, t.h_prib, t.m_prib);
}

int check(Train t) {
    int t_otb = t.h_otb * 60 + t.m_otb;
    int t_prib = t.h_prib * 60 + t.m_prib;
    if (t_prib < t_otb) {
        t_prib += 24 * 60;
    }
    return (t_prib - t_otb) > 440; // 7 ч 20 мин = 440 мин
}

int writefile(const char* fname, Train trains[], int n) {
    FILE* f = fopen(fname, "wt");
    if (f == NULL) {
        printf("Ошибка открытия файла для записи\n");
        return 0;
    }

    int found = 0;
    for (int i = 0; i < n; i++) {
        if (check(trains[i])) {
            fprintf(f, "Поезд %d: %s (%02d:%02d) -> %s (%02d:%02d)\n",
                trains[i].num, trains[i].punkt_otb, trains[i].h_otb, trains[i].m_otb,
                trains[i].punkt_prib, trains[i].h_prib, trains[i].m_prib);
            found = 1;
        }
    }

    if (!found) {
        fprintf(f, "Поездов со временем в пути более 7 часов 20 минут не найдено.\n");
    }

    fclose(f);
    return 1;
}
