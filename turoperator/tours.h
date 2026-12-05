// Защитный макрос
#ifndef TOURS_H
#define TOURS_H

#include <stdio.h>

#define NAME_SIZE 100
#define COUNTRY_SIZE 100
#define TOURS_FILE "tours.txt"

typedef struct {
    char name[NAME_SIZE];
    char country[COUNTRY_SIZE];
    int days;
    int price;
} Tour;

typedef struct TourNode {
    Tour tour;
    struct TourNode *next;
} TourNode;

typedef struct {
    TourNode *first;
    TourNode *last;
    int count;
} TourList;

int read_line(FILE *file, char *text, int size); //Считывает строку из файла или с клавиатуры.
int has_text(const char *text); //Проверяет, содержит ли строка что-нибудь кроме пробелов и табуляций.
int read_number(FILE *file, int *number); //Считывает и проверяет неотрицательное целое число.
int load_tours(TourList *list); //Загружает туры из файла в связный список.
int save_tours(const TourList *list); // Сохраняет список туров в файл.
int append_tour(TourList *list, const Tour *tour); //Создаёт узел и добавляет его в конец списка.
void free_tours(TourList *list); //Освобождает все узлы списка.
void print_tour(const Tour *tour, int number); //Выводит информацию об одном туре.
void print_tours(const TourList *list); //Выводит список всех туров.
void search_tours(const TourList *list); //Ищет и выводит туры по стране и максимальной цене.
int read_tour(Tour *tour); //Считывает и проверяет данные одного тура с клавиатуры.
int choose_tour(const TourList *list); //Предлагает выбрать тур и возвращает его индекс в списке.
int add_tour(TourList *list); //Запрашивает данные нового тура и добавляет его в список.
int delete_tour(TourList *list); //Удаляет выбранный узел из списка.
int edit_tour(TourList *list); //Заменяет данные выбранного тура новыми.

#endif

