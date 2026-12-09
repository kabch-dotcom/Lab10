
#include "finance.h"
#include <stdio.h>
#include <string.h>

// Ввод текстовой строки
int read_line(const char *message, char *buffer, int size) {
    printf("%s", message);

    if (fgets(buffer, size, stdin) == NULL) {
        return 0;
    }

    size_t len = strcspn(buffer, "\r\n");

    if (buffer[len] != '\0') {
        buffer[len] = '\0';
    } else if (len == (size_t)(size - 1)) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {}
        return 0;
    }

    return 1;
}
void print_menu(void) {
    printf("\n=== Личные финансы ===\n");
    printf("1. Показать все расходы\n");
    printf("2. Добавить расход\n");
    printf("3. Показать общую сумму расходов\n");
    printf("4. Показать самую крупную трату\n");
    printf("5. Сводка по категориям и лимитам\n");
    printf("0. Сохранить и выйти\n");
    printf("Выберите пункт: ");
}
int main(void) {
    Expense expenses[MAX_EXPENSES];

    int count = load_expenses("budget.txt", expenses, MAX_EXPENSES);
    int choice;

    for (;;) {
        print_menu();

        if (scanf("%d", &choice) != 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            puts("Ошибка: введите число.");
            continue;
        }

        if (choice == 0) {
            if (save_expenses("budget.txt", expenses, count)) {
                puts("Данные сохранены.");
            } else {
                puts("Ошибка сохранения данных.");
            }
            break;
        }

        if (choice == 1) {
            for (int i = 0; i < count; i++) {
                printf("%d | %s | %.2f | %s | %s\n",
                       expenses[i].id,
                       expenses[i].date,
                       expenses[i].amount,
                       expenses[i].category,
                       expenses[i].description);
            }

            if (count == 0) {
                puts("Расходов пока нет.");
            }
        }

        else if (choice == 2) {
            double amount;
            char date[32];
            char category[CATEGORY_LEN];
            char description[DESCRIPTION_LEN];

            printf("Сумма: ");

            if (scanf("%lf", &amount) != 1) {
                int ch;
                while ((ch = getchar()) != '\n' && ch != EOF) {}
                puts("Некорректная сумма.");
                continue;
            }

            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}

            if (!read_line("Дата (ГГГГ-ММ-ДД): ", date, sizeof date) ||
                !read_line("Категория: ", category, sizeof category) ||
                !read_line("Описание: ", description, sizeof description)) {
                puts("Ошибка ввода.");
                continue;
            }

            if (add_expense(expenses, &count, MAX_EXPENSES,
                            amount, date, category, description) &&
                save_expenses("budget.txt", expenses, count)) {
                puts("Расход сохранён.");
            } else {
                puts("Не удалось добавить или сохранить расход.");
            }
        }

        else if (choice == 3) {
            printf("Всего расходов: %.2f\n",
                   total_expenses(expenses, count));
        }

        else if (choice == 4) {
            int index = largest_expense_index(expenses, count);

            if (index < 0) {
                puts("Расходов пока нет.");
            } else {
                printf("Самая крупная трата: %.2f — %s (%s)\n",
                       expenses[index].amount,
                       expenses[index].category,
                       expenses[index].description);
            }
        }
        else if (choice == 5) {
    print_category_summary(expenses, count);
}
        else {
            puts("Нет такого пункта меню.");
        }
    }

    return 0;
}