#include <limits.h>
#include <stdlib.h>
#include <string.h>
#include "tours.h"

// 1 — строка прочитана, 0 — конец ввода, -1 — строка не помещается в буфер.
int read_line(FILE *file, char *text, int size) {
    int ch = fgetc(file);
    if (ch == EOF) {
        return 0;
    }

    int i = 0;
    int result = 1;
    while (ch != '\n' && ch != EOF) {
        if (ch != '\r') {
            if (i == size - 1 || ch == '\0') {
                result = -1;
            } else {
                text[i] = (char)ch;
                i++;
            }
        }
        ch = fgetc(file);
    }
    text[i] = '\0';
    return result;
}

int read_number(FILE *file, int *number) {
    char text[32];
    if (read_line(file, text, sizeof(text)) != 1 || text[0] == '\0') {
        return 0;
    }

    int value = 0;
    for (int i = 0; text[i] != '\0'; i++) {
        if (text[i] < '0' || text[i] > '9') {
            return 0;
        }
        int digit = text[i] - '0';
        if (value > (INT_MAX - digit) / 10) {
            return 0;
        }
        value = value * 10 + digit;
    }
    *number = value;
    return 1;
}

int has_text(const char *text) {
    for (int i = 0; text[i] != '\0'; i++) {
        if (text[i] != ' ' && text[i] != '\t') {
            return 1;
        }
    }
    return 0;
}

int read_tour(Tour *tour) {
    printf("Название тура: ");
    if (read_line(stdin, tour->name, sizeof(tour->name)) != 1 || !has_text(tour->name)) {
        return 0;
    }
    printf("Страна: ");
    if (read_line(stdin, tour->country, sizeof(tour->country)) != 1 ||
        !has_text(tour->country)) {
        return 0;
    }
    printf("Количество дней: ");
    if (!read_number(stdin, &tour->days) || tour->days == 0) {
        return 0;
    }
    printf("Цена в рублях: ");
    if (!read_number(stdin, &tour->price) || tour->price == 0) {
        return 0;
    }
    return 1;
}

int choose_tour(const TourList *list) {
    print_tours(list);
    if (list->count == 0) {
        return 0;
    }

    int number;
    printf("Номер тура (0 для отмены): ");
    if (!read_number(stdin, &number) || number > list->count) {
        printf("Такого номера тура нет.\n");
        return 0;
    }
    return number;
}

Tour *get_tour(TourList *list, int number) {
    if (number < 1 || number > list->count) {
        return NULL;
    }

    Tour *tour = list->first;
    for (int i = 1; i < number; i++) {
        tour = tour->next;
    }
    return tour;
}

int append_tour(TourList *list, const Tour *tour) {
    if (list->count == INT_MAX) {
        return 0;
    }
    Tour *node = malloc(sizeof(Tour));
    if (node == NULL) {
        return 0;
    }

    *node = *tour;
    node->next = NULL;
    if (list->last == NULL) {
        list->first = node;
    } else {
        list->last->next = node;
    }
    list->last = node;
    list->count++;
    return 1;
}

int delete_tour(TourList *list, int number) {
    if (number < 1 || number > list->count) {
        return 0;
    }
    Tour *node;
    Tour *previous = get_tour(list, number - 1);
    if (previous == NULL) {
        node = list->first;
        list->first = node->next;
    } else {
        node = previous->next;
        previous->next = node->next;
    }
    if (node == list->last) {
        list->last = previous;
    }
    free(node);
    list->count--;
    return 1;
}

int edit_tour(TourList *list, int number) {
    Tour *tour = get_tour(list, number);
    Tour updated = {0};
    if (tour == NULL || !read_tour(&updated)) {
        return 0;
    }
    updated.next = tour->next;
    *tour = updated;
    return 1;
}

void free_tours(TourList *list) {
    Tour *tour = list->first;
    while (tour != NULL) {
        Tour *next = tour->next;
        free(tour);
        tour = next;
    }
    list->first = NULL;
    list->last = NULL;
    list->count = 0;
}

void print_tour(const Tour *tour, int number) {
    printf("%d. %s | %s | %d дн. | %d руб.\n",
           number, tour->name, tour->country, tour->days, tour->price);
}

void print_tours(const TourList *list) {
    if (list->first == NULL) {
        printf("В базе пока нет туров.\n");
    }
    int number = 0;
    for (const Tour *tour = list->first; tour != NULL; tour = tour->next) {
        number++;
        print_tour(tour, number);
    }
}

void search_tours(const TourList *list) {
    char country[COUNTRY_SIZE];
    int max_price;
    printf("Страна (Enter для пропуска): ");
    if (read_line(stdin, country, sizeof(country)) != 1) {
        printf("Некорректное название страны.\n");
        return;
    }
    printf("Максимальная цена (0 для пропуска): ");
    if (!read_number(stdin, &max_price)) {
        printf("Некорректная цена.\n");
        return;
    }

    int found = 0;
    int number = 0;
    for (const Tour *tour = list->first; tour != NULL; tour = tour->next) {
        number++;
        if (country[0] != '\0' && strcmp(tour->country, country) != 0) {
            continue;
        }
        if (max_price > 0 && tour->price > max_price) {
            continue;
        }
        print_tour(tour, number);
        found = 1;
    }
    if (!found) {
        printf("Туры не найдены.\n");
    }
}

int load_tours(TourList *list) {
    // Режим a+ создаёт пустой файл, если базы ещё нет.
    FILE *file = fopen(TOURS_FILE, "a+");
    if (file == NULL) {
        return 0;
    }
    rewind(file);

    Tour tour = {0};
    int result;
    // Каждый тур занимает четыре строки.
    while ((result = read_line(file, tour.name, sizeof(tour.name))) == 1) {
        if (!has_text(tour.name) ||
            read_line(file, tour.country, sizeof(tour.country)) != 1 ||
            !has_text(tour.country) ||
            !read_number(file, &tour.days) || tour.days == 0 ||
            !read_number(file, &tour.price) || tour.price == 0 ||
            !append_tour(list, &tour)) {
            fclose(file);
            return 0;
        }
    }
    int ok = result == 0 && !ferror(file);
    fclose(file);
    return ok;
}

int save_tours(const TourList *list) {
    const char *temp = TOURS_FILE ".tmp";
    FILE *file = fopen(temp, "wx");
    if (file == NULL) {
        return 0;
    }

    for (const Tour *tour = list->first; tour != NULL; tour = tour->next) {
        if (fprintf(file, "%s\n%s\n%d\n%d\n", tour->name, tour->country,
                    tour->days, tour->price) < 0) {
            fclose(file);
            remove(temp);
            return 0;
        }
    }
    if (fclose(file) != 0) {
        remove(temp);
        return 0;
    }
    if (rename(temp, TOURS_FILE) != 0) {
        remove(temp);
        return 0;
    }
    return 1;
}
