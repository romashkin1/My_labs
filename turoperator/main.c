#include <stdio.h>
#include "tours.h"

int main(){
    TourList list;
    list.first = NULL;
    list.last = NULL;
    list.count = 0;

    if (!load_tours(&list)) {
        printf("Не удалось загрузить");
        free_tours(&list);
        return 1;
    }

    int changed = 0;
    while (1) {
        printf("\n    Туроператор (туров: %i)     \n", list.count);
        printf("1. Показать все туры\n");
        printf("2. Поиск туров\n");
        printf("3. Добавить тур\n");
        printf("4. Удалить тур\n");
        printf("5. Редактировать тур\n");
        printf("0. Выход\n");
        printf("Введите номер: ");

        int choice;
        if (!read_number(stdin, &choice)) {
            if (feof(stdin) || ferror(stdin)) {
                break;
            }
            printf("Введите номер от 0 до 5.\n");
            continue;
        }
        if (choice == 0) {
            break;
        }

        switch (choice) {
            case 1:
                print_tours(&list);
                break;
            case 2:
                search_tours(&list);
                break;
            case 3:
                if (add_tour(&list)) {
                    changed = 1;
                }
                break;
            case 4:
                if (delete_tour(&list)) {
                    changed = 1;
                }
                break;
            case 5:
                if (edit_tour(&list)) {
                    changed = 1;
                }
                break;
            default:
                printf("Введите номер от 0 до 5.\n");
        }
    }

    if (changed == 1) {
        if (save_tours(&list) == 0) {
            printf("Не удалось сохранить %s.\n", TOURS_FILE);
            free_tours(&list);
            return 1;
        }
    }

    free_tours(&list);
    return 0;
}