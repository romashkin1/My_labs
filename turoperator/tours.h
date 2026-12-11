#ifndef TOURS_H
#define TOURS_H

#include <stdio.h>

#define NAME_SIZE 100
#define COUNTRY_SIZE 100
#define TOURS_FILE "tours.txt"

typedef struct Tour {
    char name[NAME_SIZE];
    char country[COUNTRY_SIZE];
    int days;
    int price;
    struct Tour *next;
} Tour;

typedef struct {
    Tour *first;
    Tour *last;
    int count;
} TourList;

int read_line(FILE *file, char *text, int size);
int read_number(FILE *file, int *number);
int has_text(const char *text);
int read_tour(Tour *tour);
int choose_tour(const TourList *list);

Tour *get_tour(TourList *list, int number);
int append_tour(TourList *list, const Tour *tour);
int delete_tour(TourList *list, int number);
int edit_tour(TourList *list, int number);
void free_tours(TourList *list);

void print_tour(const Tour *tour, int number);
void print_tours(const TourList *list);
void search_tours(const TourList *list);

int load_tours(TourList *list);
int save_tours(const TourList *list);

#endif
