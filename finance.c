
#include "finance.h"
#include <stdio.h>
#include <string.h>
#include <math.h>

static int valid_date(const char *date) {
    if (date == NULL || strlen(date) != 10 ||
        date[4] != '-' || date[7] != '-') {
        return 0;
    }

    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) {
            continue;
        }

        if (date[i] < '0' || date[i] > '9') {
            return 0;
        }
    }

    int month = (date[5] - '0') * 10 + date[6] - '0';
    int day = (date[8] - '0') * 10 + date[9] - '0';

    return month >= 1 && month <= 12 &&
           day >= 1 && day <= 31;
}

int add_expense(Expense expenses[], int *count, int capacity,
                double amount, const char *date,
                const char *category, const char *description) {

    if (expenses == NULL || count == NULL ||
        *count < 0 || *count >= capacity ||
        !isfinite(amount) || amount < 0 ||
        !valid_date(date) ||
        category == NULL || description == NULL) {
        return 0;
    }

    if (strlen(category) == 0 ||
        strlen(description) == 0 ||
        strlen(category) >= CATEGORY_LEN ||
        strlen(description) >= DESCRIPTION_LEN) {
        return 0;
    }

    Expense *item = &expenses[*count];

    item->id = *count + 1;
    item->amount = amount;

    snprintf(item->date, DATE_LEN, "%s", date);
    snprintf(item->category, CATEGORY_LEN, "%s", category);
    snprintf(item->description, DESCRIPTION_LEN, "%s", description);

    (*count)++;

    return 1;
}

double total_expenses(const Expense expenses[], int count) {
    if (expenses == NULL || count <= 0) {
        return 0;
    }

    double total = 0;

    for (int i = 0; i < count; i++) {
        total += expenses[i].amount;
    }

    return total;
}

double category_total(const Expense expenses[], int count,
                      const char *category) {
    if (expenses == NULL || category == NULL || count <= 0) {
        return 0;
    }

    double total = 0;

    for (int i = 0; i < count; i++) {
        if (strcmp(expenses[i].category, category) == 0) {
            total += expenses[i].amount;
        }
    }

    return total;
}

int largest_expense_index(const Expense expenses[], int count) {
    if (expenses == NULL || count <= 0) {
        return -1;
    }

    int best = 0;

    for (int i = 1; i < count; i++) {
        if (expenses[i].amount > expenses[best].amount) {
            best = i;
        }
    }

    return best;
}
