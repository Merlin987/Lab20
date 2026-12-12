/*
    Студент: Сорокин Максим Олегович
    Группа : ПИ 1-1
*/

#include <stdio.h>

int main(void) {
    FILE *file = fopen("numbers.txt", "r");
    if (file == NULL) {
        puts("Open error");
        return 1;
    }

    int value, status;
    int count = 0;
    int has_value = 0;
    int maximum = 0;

    while ((status = fscanf(file, "%d", &value)) == 1) {
        if (value < -1000 || value > 1000 || count == 100) {
            puts("Range or size error");
            fclose(file);
            return 1;
        }
        if (!has_value || value > maximum) {
            maximum = value;
            has_value = 1;
        }
        count++;
    }

    int bad = (status != EOF || ferror(file));
    if (fclose(file) != 0) bad = 1;
    if (bad) {
        puts("Read error");
        return 1;
    }

    if (!has_value) {
        puts("No data");
        return 0;
    }

    printf("Max=%d\n", maximum);
    return 0;
}
