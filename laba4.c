#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void bubble_sort(int *a, int n) {
    for (int end = n - 1; end > 0; end--) {
        int s = 0;

        for (int j = 0; j < end; j++) {
            if (a[j] > a[j + 1]) {
                int temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
                s = 1;
            }
        }

        if (!s) {
            break;
        }
    }
}

void insertion_sort(int *a, int n) {
    for (int i = 1; i < n; i++) {
        int v= a[i];
        int j = i - 1;

        while (j >= 0 && a[j] > v) {
            a[j + 1] = a[j];
            j--;
        }

        a[j + 1] = v;
    }
}

void merge_sort(int *a, int *temp, int left, int right) {
    if (right - left <= 1) {
        return;
    }

    int mid = left + (right - left) / 2;

    merge_sort(a, temp, left, mid);
    merge_sort(a, temp, mid, right);

    int i = left;
    int j = mid;
    int k = left;

    while (i < mid && j < right) {
        if (a[i] <= a[j]) {
            temp[k++] = a[i++];
        } else {
            temp[k++] = a[j++];
        }
    }

    while (i < mid) {
        temp[k++] = a[i++];
    }

    while (j < right) {
        temp[k++] = a[j++];
    }

    for (i = left; i < right; i++) {
        a[i] = temp[i];
    }
}

int is_sorted(int *a, int n) {
    for (int i = 1; i < n; i++) {
        if (a[i - 1] > a[i]) {
            return 0;
        }
    }

    return 1;
}

int main() {
    int sizes[] = {10, 1000, 10000, 100000};

    printf("N   Bubble sort  Insert sort   Merge sort\n");

    for (int t = 0; t < 4; t++) {
        int n = sizes[t];
        int bytes = n * 4;

        int *source = malloc(bytes);
        int *a = malloc(bytes);
        int *temp = malloc(bytes);

        for (int i = 0; i < n; i++) {
            source[i] = rand();
        }

        double seconds[3];

        for (int method = 0; method < 3; method++) {
            memcpy(a, source, bytes);

            clock_t start = clock();

            if (method == 0) {
                bubble_sort(a, n);

            } else if (method == 1) {
                insertion_sort(a, n);
            } else {
                merge_sort(a, temp, 0, n);
  
            }

            clock_t end = clock();

            seconds[method] = (double)(end - start) / CLOCKS_PER_SEC;

        }

        printf("%d  %f  %f  %f\n", n, seconds[0], seconds[1], seconds[2]);

        free(source);
        free(a);
        free(temp);
    }

    return 0;
}
