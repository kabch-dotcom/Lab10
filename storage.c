
#include "finance.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <math.h>

// Простая проверка даты
static int check_date(const char *date) {
    if (date == NULL || strlen(date) != 10 ||
        date[4] != '-' || date[7] != '-') {
        return 0;
    }

    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) continue;

        if (date[i] < '0' || date[i] > '9') {
            return 0;
        }
    }

    int month = (date[5] - '0') * 10 + date[6] - '0';
    int day = (date[8] - '0') * 10 + date[9] - '0';

    return month >= 1 && month <= 12 && day >= 1 && day <= 31;
}


// Проверка и разбор одной строки
static int parse_expense_line(char *line, Expense *item) {
    char *first = strchr(line, ';');

    if (first == NULL) return 0;
    *first = '\0';

    char *second = strchr(first + 1, ';');

    if (second == NULL) return 0;
    *second = '\0';

    char *third = strchr(second + 1, ';');

    if (third == NULL) return 0;
    *third = '\0';

    char *date = line;
    char *category = first + 1;
    char *amount_text = second + 1;
    char *description = third + 1;

    if (!check_date(date) ||
        strlen(category) == 0 ||
        strlen(category) >= CATEGORY_LEN ||
        strlen(description) == 0 ||
        strlen(description) >= DESCRIPTION_LEN) {
        return 0;
    }

    errno = 0;
    char *end;
    double amount = strtod(amount_text, &end);

    if (errno != 0 || end == amount_text ||
        *end != '\0' || !isfinite(amount) || amount < 0) {
        return 0;
    }

    item->amount = amount;

    strcpy(item->date, date);
    strcpy(item->category, category);
    strcpy(item->description, description);

    return 1;
}


// Загрузка расходов из файла
int load_expenses(const char *filename, Expense expenses[], int capacity) {
    if (filename == NULL || expenses == NULL || capacity <= 0) {
        return 0;
    }

    FILE *file = fopen(filename, "r");

    if (file == NULL) {
        return 0;
    }

    int count = 0;
    char line[512];

    while (count < capacity && fgets(line, sizeof(line), file) != NULL) {
        size_t len = strlen(line);

        // Пропускаем слишком длинные строки
        if (len > 0 && line[len - 1] != '\n' && !feof(file)) {
            int ch;
            while ((ch = fgetc(file)) != '\n' && ch != EOF) {}
            continue;
        }

        // Удаляем перенос строки
        line[strcspn(line, "\r\n")] = '\0';

        Expense item;

        if (!parse_expense_line(line, &item)) {
            continue;
        }

        item.id = count + 1;
        expenses[count] = item;
        count++;
    }

    fclose(file);

    return count;
}


// Сохранение расходов в файл
int save_expenses(const char *filename, const Expense expenses[], int count) {
    if (filename == NULL || expenses == NULL ||
        count < 0 || count > MAX_EXPENSES) {
        return 0;
    }

    FILE *file = fopen(filename, "w");

    if (file == NULL) {
        return 0;
    }

    for (int i = 0; i < count; i++) {
        if (fprintf(file, "%s;%s;%.2f;%s\n",
                    expenses[i].date,
                    expenses[i].category,
                    expenses[i].amount,
                    expenses[i].description) < 0) {
            fclose(file);
            return 0;
        }
    }

    return fclose(file) == 0;
}

