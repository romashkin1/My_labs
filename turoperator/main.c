#include "tours.h"

int main() {
    TourList list;
    list.first = NULL;
    list.last = NULL;
    list.count = 0;

    if (!load_tours(&list)) { //Передаём именно адрес чтобы функция могла изменять оригинальный список
        printf("Не удалось загрузить %s.\n", "tours.txt");
        free_tours(&list);
        return 1;
    }

    int changed = 0;
    int choice = -1;
    while (choice != 0) {
        printf("\nТуроператор (туров: %d)\n", list.count);
        printf("1. Показать туры\n");
        printf("2. Добавить тур\n");
        printf("3. Удалить тур\n");
        printf("4. Редактировать тур\n");
        printf("5. Найти туры по стране и цене\n");
        printf("6. Сохранить\n");
        printf("0. Выйти\n");
        printf("Введите номер: ");

        if (!read_number(stdin, &choice)) {
            if (feof(stdin) || ferror(stdin)) {
                break;
            }
            printf("Введите номер от 0 до 6.\n");
            continue;
        }

        switch (choice) {
            case 1:
                print_tours(&list);
                break;
            case 2: {
                Tour tour = {0};
                if (!read_tour(&tour)) {
                    printf("Некорректный ввод.\n");
                } else if (!append_tour(&list, &tour)) {
                    printf("Не удалось добавить тур.\n");
                } else {
                    changed = 1;
                    printf("Тур добавлен.\n");
                }
                break;
            }
            case 3: {
                int number = choose_tour(&list);
                if (number > 0 && delete_tour(&list, number)) {
                    changed = 1;
                    printf("Тур удалён.\n");
                }
                break;
            }
            case 4: {
                int number = choose_tour(&list);
                if (number > 0) {
                    if (edit_tour(&list, number)) {
                        changed = 1;
                        printf("Тур изменён.\n");
                    } else {
                        printf("Некорректный ввод.\n");
                    }
                }
                break;
            }
            case 5:
                search_tours(&list);
                break;
            case 6:
                if (save_tours(&list)) {
                    changed = 0;
                    printf("База сохранена.\n");
                } else {
                    printf("Не удалось сохранить %s.\n", "tours.txt");
                }
                break;
            case 0:
                break;
            default:
                printf("Введите номер от 0 до 6.\n");
        }
    }

    if (changed && !save_tours(&list)) {
        printf("Не удалось сохранить %s.\n", "tours.txt");
        free_tours(&list);
        return 1;
    }
    free_tours(&list);
    return 0;
}
