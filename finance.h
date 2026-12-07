#ifndef FINANCE_H
#define FINANCE_H

#define MAX_EXPENSES 1000
#define CATEGORY_LEN 32
#define DESCRIPTION_LEN 128
#define DATE_LEN 11
typedef struct {
    int id;
    double amount;
    char date[DATE_LEN];
    char category[CATEGORY_LEN];
    char description[DESCRIPTION_LEN];
} Expense;

int load_expenses(const char *filename, Expense expenses[], int capacity);
int save_expenses(const char *filename, const Expense expenses[], int count);
int add_expense(Expense expenses[], int *count, int capacity, double amount,
                const char *date, const char *category,
                const char *description);
double total_expenses(const Expense expenses[], int count);
double category_total(const Expense expenses[], int count, const char *category);
void print_category_summary(const Expense expenses[], int count);
int largest_expense_index(const Expense expenses[], int count);
void print_menu(void);

#endif
