#include "finance.h"
#include "limits.h"
#include <stdio.h>

void print_category_summary(const Expense expenses[], int count) {
    const char *categories[] = {
        "еда",
        "транспорт",
        "развлечения"
    };

    const double limits[] = {
        FOOD_LIMIT,
        TRANSPORT_LIMIT,
        ENTERTAINMENT_LIMIT
    };

    int category_count = 3;

    printf("\n=== Расходы по категориям ===\n");

    for (int i = 0; i < category_count; i++) {
        double spent = category_total(expenses, count, categories[i]);

        double remaining = limits[i] - spent;
        double percent = spent / limits[i] * 100;

        int filled = (int)(percent / 5);

        if (filled > 20) {
            filled = 20;
        }

        if (filled < 0) {
            filled = 0;
        }

        printf("\n%s: %.2f / %.2f (%.0f%%)\n",
               categories[i], spent, limits[i], percent);

        printf("[");

        for (int j = 0; j < 20; j++) {
            if (j < filled) {
                printf("#");
            } else {
                printf(" ");
            }
        }

        printf("]\n");

        if (remaining < 0) {
            printf("ВНИМАНИЕ! Превышение лимита на %.2f\n",
                   -remaining);
        } else {
            printf("Осталось: %.2f\n", remaining);
        }
    }

       printf("\nВсего расходов: %.2f\n",
           total_expenses(expenses, count));

    int max_index = -1;
    double max_spent = 0;

    for (int i = 0; i < category_count; i++) {
        double spent = category_total(expenses, count, categories[i]);

        if (spent > max_spent) {
            max_spent = spent;
            max_index = i;
        }
    }

    if (max_index >= 0) {
        printf("Больше всего потрачено на: %s (%.2f)\n",
               categories[max_index], max_spent);
    } else {
        printf("Пока нет расходов по указанным категориям.\n");
    }
    double total_limit = 0;

for (int i = 0; i < category_count; i++) {
    total_limit += limits[i];
}

double balance = total_limit - total_expenses(expenses, count);

printf("Остаток общего бюджета: %.2f\n", balance);
}