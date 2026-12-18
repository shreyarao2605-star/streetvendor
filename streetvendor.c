#include <stdio.h>
#include <string.h>

#define MAX 100

struct Sale {
    char item[30];
    int qty;
    float price;
};

struct Expense {
    char reason[30];
    float amount;
};

struct Credit {
    char name[30];
    float due;
};

struct Sale sales[MAX];
struct Expense expenses[MAX];
struct Credit credits[MAX];
int saleCount = 0, expenseCount = 0, creditCount = 0;

/* ---------- file handling: keep data after the program closes ---------- */

void loadData() {
    FILE *fp;

    fp = fopen("sales.txt", "r");
    if (fp != NULL) {
        while (saleCount < MAX &&
               fscanf(fp, "%29s %d %f", sales[saleCount].item,
                      &sales[saleCount].qty, &sales[saleCount].price) == 3)
            saleCount++;
        fclose(fp);
    }

    fp = fopen("expenses.txt", "r");
    if (fp != NULL) {
        while (expenseCount < MAX &&
               fscanf(fp, "%29s %f", expenses[expenseCount].reason,
                      &expenses[expenseCount].amount) == 2)
            expenseCount++;
        fclose(fp);
    }

    fp = fopen("credits.txt", "r");
    if (fp != NULL) {
        while (creditCount < MAX &&
               fscanf(fp, "%29s %f", credits[creditCount].name,
                      &credits[creditCount].due) == 2)
            creditCount++;
        fclose(fp);
    }
}

void saveData() {
    FILE *fp;
    int i;

    fp = fopen("sales.txt", "w");
    for (i = 0; i < saleCount; i++)
        fprintf(fp, "%s %d %.2f\n", sales[i].item, sales[i].qty, sales[i].price);
    fclose(fp);

    fp = fopen("expenses.txt", "w");
    for (i = 0; i < expenseCount; i++)
        fprintf(fp, "%s %.2f\n", expenses[i].reason, expenses[i].amount);
    fclose(fp);

    fp = fopen("credits.txt", "w");
    for (i = 0; i < creditCount; i++)
        fprintf(fp, "%s %.2f\n", credits[i].name, credits[i].due);
    fclose(fp);
}

/* ---------- features ---------- */

void addSale() {
    if (saleCount >= MAX) {
        printf("Sales list is full!\n");
        return;
    }
    printf("Item name (one word, e.g. Tea): ");
    scanf("%29s", sales[saleCount].item);
    printf("Quantity: ");
    scanf("%d", &sales[saleCount].qty);
    printf("Price per unit: ");
    scanf("%f", &sales[saleCount].price);

    if (sales[saleCount].qty <= 0 || sales[saleCount].price <= 0) {
        printf("Quantity and price must be more than 0. Sale not saved.\n");
        return;
    }
    printf("Sale saved: Rs. %.2f\n", sales[saleCount].qty * sales[saleCount].price);
    saleCount++;
}

void addExpense() {
    if (expenseCount >= MAX) {
        printf("Expense list is full!\n");
        return;
    }
    printf("Reason (one word, e.g. Milk): ");
    scanf("%29s", expenses[expenseCount].reason);
    printf("Amount: ");
    scanf("%f", &expenses[expenseCount].amount);

    if (expenses[expenseCount].amount <= 0) {
        printf("Amount must be more than 0. Expense not saved.\n");
        return;
    }
    printf("Expense saved.\n");
    expenseCount++;
}

void showSummary() {
    int i;
    float totalSales = 0, totalExpenses = 0, profit, pending = 0;

    for (i = 0; i < saleCount; i++)
        totalSales = totalSales + sales[i].qty * sales[i].price;
    for (i = 0; i < expenseCount; i++)
        totalExpenses = totalExpenses + expenses[i].amount;
    for (i = 0; i < creditCount; i++)
        pending = pending + credits[i].due;

    profit = totalSales - totalExpenses;

    printf("\n===== SUMMARY =====\n");
    printf("Total sales    : Rs. %.2f\n", totalSales);
    printf("Total expenses : Rs. %.2f\n", totalExpenses);
    if (profit >= 0)
        printf("PROFIT         : Rs. %.2f\n", profit);
    else
        printf("LOSS           : Rs. %.2f\n", -profit);
    printf("Credit pending : Rs. %.2f\n", pending);
}

void showSales() {
    int i;
    printf("\n%-15s %5s %8s %10s\n", "Item", "Qty", "Price", "Amount");
    for (i = 0; i < saleCount; i++)
        printf("%-15s %5d %8.2f %10.2f\n", sales[i].item, sales[i].qty,
               sales[i].price, sales[i].qty * sales[i].price);
    if (saleCount == 0)
        printf("No sales yet.\n");
}

/* returns the position of a customer, or -1 if not found */
int findCustomer(char name[]) {
    int i;
    for (i = 0; i < creditCount; i++)
        if (strcmp(credits[i].name, name) == 0)
            return i;
    return -1;
}

void addCredit() {
    char name[30];
    float amount;
    int pos;

    printf("Customer name (one word): ");
    scanf("%29s", name);
    printf("Amount given on credit: ");
    scanf("%f", &amount);

    if (amount <= 0) {
        printf("Amount must be more than 0.\n");
        return;
    }
    pos = findCustomer(name);
    if (pos == -1) {
        if (creditCount >= MAX) {
            printf("Customer list is full!\n");
            return;
        }
        strcpy(credits[creditCount].name, name);
        credits[creditCount].due = amount;
        creditCount++;
    } else {
        credits[pos].due = credits[pos].due + amount;
    }
    printf("Credit saved.\n");
}

void receivePayment() {
    char name[30];
    float amount;
    int pos;

    printf("Customer name: ");
    scanf("%29s", name);
    pos = findCustomer(name);
    if (pos == -1) {
        printf("No such customer.\n");
        return;
    }
    printf("%s owes Rs. %.2f\n", credits[pos].name, credits[pos].due);
    printf("Amount received: ");
    scanf("%f", &amount);

    if (amount <= 0 || amount > credits[pos].due) {
        printf("Invalid amount.\n");
        return;
    }
    credits[pos].due = credits[pos].due - amount;
    printf("Done. Now owes Rs. %.2f\n", credits[pos].due);
}

void showCredits() {
    int i;
    printf("\n%-15s %10s\n", "Customer", "Owes");
    for (i = 0; i < creditCount; i++)
        if (credits[i].due > 0)
            printf("%-15s %10.2f\n", credits[i].name, credits[i].due);
}

void newDay() {
    saleCount = 0;
    expenseCount = 0;
    printf("Sales and expenses cleared. Credit list is kept.\n");
}

int main() {
    int choice;

    loadData();

    do {
        printf("\n===== STREET VENDOR ACCOUNTING =====\n");
        printf("1. Add sale\n");
        printf("2. Add expense\n");
        printf("3. Show summary (profit)\n");
        printf("4. Show all sales\n");
        printf("5. Give credit (udhaar)\n");
        printf("6. Receive credit payment\n");
        printf("7. Show who owes money\n");
        printf("8. Start new day\n");
        printf("0. Save and exit\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {   /* user typed letters, not a number */
            printf("Please type a number.\n");
            while (getchar() != '\n');     /* throw away the wrong input */
            choice = -1;
            continue;
        }

        switch (choice) {
            case 1: addSale(); break;
            case 2: addExpense(); break;
            case 3: showSummary(); break;
            case 4: showSales(); break;
            case 5: addCredit(); break;
            case 6: receivePayment(); break;
            case 7: showCredits(); break;
            case 8: newDay(); break;
            case 0: saveData(); printf("Saved. Goodbye!\n"); break;
            default: printf("Invalid choice, try again.\n");
        }
    } while (choice != 0);

    return 0;
}
