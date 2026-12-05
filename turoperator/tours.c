#include <limits.h>
#include <stdlib.h>
#include <string.h>
#include "tours.h"

int append_tour(TourList *list, const Tour *tour) {
    /*
    тур успешно добавлен 1, ошибка выделения памяти или достигнут INT_MAX 0.
    */
    if (list->count == INT_MAX) {
        return 0;
    }
    Tour *tours = realloc(list->tours, (list->count + 1) * sizeof(Tour));
    if (tours == NULL) {
        return 0;
    }

    list->tours = tours;
    list->tours[list->count] = *tour;
    list->count++;
    return 1;
}

void print_tour(const Tour *tour, int number) {
    printf("%d:  %s  %s  %d дн  %d руб\n", number, tour->name,
           tour->country, tour->days, tour->price);
}

void print_tours(const TourList *list) {
    if (list->count == 0) {
        printf("В базе пока нет туров.\n");
    }
    for (int i = 0; i < list->count; i++) {
        print_tour(&list->tours[i], i + 1);
    }
}

void search_tours(const TourList *list) {
    char country[COUNTRY_SIZE];
    int max_price;

    printf("Страна: ");
    if (read_line(stdin, country, sizeof(country)) != 1) {
        printf("Проверьте название страны.\n");
        return;
    }
    printf("Максимальная цена: ");
    if (!read_number(stdin, &max_price)) {
        printf("Введите целую цену в рублях.\n");
        return;
    }

    int found = 0;
    for (int i = 0; i < list->count; i++) {
        const Tour *tour = &list->tours[i];
        if (country[0] != '\0' && strcmp(tour->country, country) != 0) {
            continue;
        }
        if (max_price > 0 && tour->price > max_price) {
            continue;
        }
        print_tour(tour, i + 1);
        found = 1;
    }
    if (!found) {
        printf("Туры не найдены.\n");
    }
}

int read_tour(Tour *tour) {
    /*
    данные тура успешно считаны 1, некорректный ввод 0.
    */
    printf("Название тура: ");
    if (read_line(stdin, tour->name, sizeof(tour->name)) != 1 ||
        has_text(tour->name) == 0) {
        return 0;
    }
    printf("Страна: ");
    if (read_line(stdin, tour->country, sizeof(tour->country)) != 1 ||
        has_text(tour->country) == 0) {
        return 0;
    }
    printf("Количество дней: ");
    if (!read_number(stdin, &tour->days) || tour->days == 0) {
        return 0;
    }
    printf("Цена за человека в рублях: ");
    if (read_number(stdin, &tour->price) == 0 || tour->price == 0) {
        return 0;
    }
    return 1;
}

int choose_tour(const TourList *list) {
    /*
    успешно return (number - 1), ошибка или отмена выбора: -1.
    */
    print_tours(list);
    if (list->count == 0) {
        return -1;
    }
    printf("Введите номер тура (0 для отмены): ");
    int number;
    if (!read_number(stdin, &number) || number > list->count) {
        printf("Такого номера тура нет.\n");
        return -1;
    }
    return number - 1;
}

int add_tour(TourList *list) {
    /*
    тур успешно добавлен 1, ошибка ввода или выделения памяти 0.
    */
    Tour tour = {0};
    if (!read_tour(&tour)) {
        printf("Некорректный ввод.\n");
        return 0;
    }
    if (!append_tour(list, &tour)) {
        printf("Недостаточно памяти.\n");
        return 0;
    }
    printf("Тур добавлен.\n");
    return 1;
}

int delete_tour(TourList *list) {
    /*
    тур успешно удалён 1, ошибка или отмена выбора 0.
    */
    int index = choose_tour(list);
    if (index < 0) {
        return 0;
    }
    // Сдвигаем оставшиеся туры на одну позицию влево.
    for (int i = index; i < list->count - 1; i++) {
        list->tours[i] = list->tours[i + 1];
    }
    list->count--;
    printf("Тур удалён.\n");
    return 1;
}

int edit_tour(TourList *list) {
    /*
    тур успешно изменён 1, ошибка ввода или отмена выбора 0.
    */
    int index = choose_tour(list);
    if (index < 0) {
        return 0;
    }

    Tour tour = {0};
    if (!read_tour(&tour)) {
        printf("Некорректный ввод.\n");
        return 0;
    }
    list->tours[index] = tour;
    printf("Тур изменён.\n");
    return 1;
}



