#include "tours.h"

int load_tours(TourList *list) { 
    /*
    успешная загрузка или невозможность открыть файл 1, некорректные данные, 
    ошибка чтения или выделения памяти 0.
    */
    FILE *file = fopen(TOURS_FILE, "r");
    if (file == NULL) {
        return 1;
    }

    Tour tour;
    tour.name[0] = '\0';
    tour.country[0] = '\0';
    tour.days = 0;
    tour.price = 0;

    while (1) {
        int result = read_line(file, tour.name, sizeof(tour.name));
        if (result == 0) {
            break;
        }

        if (result == -1 || tour.name[0] == '\0') {
            fclose(file); 
            return 0;
        }
        if(read_line(file, tour.country, sizeof(tour.country)) != 1 || tour.country[0] == '\0'){ 
            //проверка страны
            fclose(file); 
            return 0;
        }
        if(!read_number(file, &tour.days) || tour.days == 0){ 
            fclose(file); 
            return 0;
        }
        if(!read_number(file, &tour.price) || tour.price == 0){
            fclose(file); 
            return 0;
        }
        if(!append_tour(list, &tour)){ 
            fclose(file); 
            return 0;
        }
    }

    if (ferror(file)) {
        fclose(file);
        return 0;
    }

    fclose(file);
    return 1;
}

int save_tours(const TourList *list) {
    /*
    успешное сохранение 1, ошибка сохранения 0.
    */
    const char *temp = TOURS_FILE ".tmp";
    FILE *file = fopen(temp, "wx");
    if (file == NULL) {
        return 0;
    }

    for (const TourNode *node = list->first; node != NULL; node = node->next) {
        const Tour *tour = &node->tour;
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