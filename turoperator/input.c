#include <limits.h>
#include "tours.h"

int read_line(FILE *file, char *text, int size) {
    /*
    успешно считана строка 1, конец потока или ошибка чтения первого символа 0, 
    слишком длинная строка или наличие нулевого байта -1.
    */
    int ch = fgetc(file);
    if (ch == EOF) {
        return 0;
    }

    int i = 0;
    int result = 1;
    while (ch != '\n' && ch != EOF) {
        if(ch== "\r") {
          ch=fgetc(file);
          continue;
        }
        if (i == size - 1 || ch == '\0') {
            result = -1;
        } else {
            text[i] = (char)ch;
            i++;
        }
        ch = fgetc(file);
    }

    text[i] = '\0';
    return result;
}

int has_text(const char *text) {
    /*
    строка содержит текст 1, строка пустая или состоит только из пробелов и табуляций 0.
    */
    for (int i = 0; text[i] != '\0'; i++) {
        if (text[i] != ' ' && text[i] != '\t') {
            return 1;
        }
    }
    return 0;
}

int read_number(FILE *file, int *number) {
    /*
    число успешно считано 1, некорректный ввод или переполнение 0.
    */
    char text[11];
    int value = 0;

    if (read_line(file, text, sizeof(text)) != 1) {
        return 0;
    }

    if (text[0] == '\0') {
        return 0;
    }

    for (int i = 0; text[i] != '\0'; i++) {
        if (text[i] < '0' || text[i] > '9') {
            return 0;
        }

        int digit = text[i] - '0';  //в таблице ASCII символ '0' имеет код 48. 

        if (value > (INT_MAX - digit) / 10) {
            return 0;
        }

        value = value * 10 + digit;
    }

    *number = value;
    return 1;
}
