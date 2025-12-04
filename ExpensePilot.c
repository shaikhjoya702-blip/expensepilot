#include <stdio.h>
#include <string.h>
#include <stdbool.h>

// ------------------------------
// Convert month name → number
// ------------------------------
int monthToNumber(char *m) {
    if (strcasecmp(m, "Jan") == 0) return 1;
    if (strcasecmp(m, "Feb") == 0) return 2;
    if (strcasecmp(m, "Mar") == 0) return 3;
    if (strcasecmp(m, "Apr") == 0) return 4;
    if (strcasecmp(m, "May") == 0) return 5;
    if (strcasecmp(m, "Jun") == 0) return 6;
    if (strcasecmp(m, "Jul") == 0) return 7;
    if (strcasecmp(m, "Aug") == 0) return 8;
    if (strcasecmp(m, "Sep") == 0) return 9;
    if (strcasecmp(m, "Oct") == 0) return 10;
    if (strcasecmp(m, "Nov") == 0) return 11;
    if (strcasecmp(m, "Dec") == 0) return 12;
    return -1;
}

// ------------------------------
// Convert month number → name
// ------------------------------
char* numberToMonth(int month) {
    static char* names[] = {
        "", "Jan", "Feb", "Mar", "Apr", "May", "Jun",
        "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"
    };
    return names[month];
}

struct User {
    char userid[20];
    char password[20];
    char month[15];
    int year;
    float income;
    float limitPercent;
    float budget;
};

// ------------------------------
// Check if month section already exists
// ------------------------------
int checkMonthExists(char month[], int year) {
    FILE *fp = fopen("expenses.txt", "r");
    if (fp == NULL) return 0;

    char line[200];
    char search[50];
    sprintf(search, "Month: %s Year: %d", month, year);

    while (fgets(line, sizeof(line), fp)) {
        if (strstr(line, search) != NULL) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

int main() {
    struct User u;
    char id[20], pass[20];
    FILE *file;

    float totalExpense = 0, itemCost;
    float cashTotal = 0, onlineTotal = 0;
    int itemCount = 0;

    char itemName[50], mode[20], date[15], category[30];
    char choice;

    int day, monthNumber;

    // ------------------------------
    // REGISTER
    // ------------------------------
    printf("\n     REGISTER \n");
    printf("Create User ID: ");
    scanf("%s", u.userid);
    printf("Create Password: ");
    scanf("%s", u.password);

    // ------------------------------
    // LOGIN
    // ------------------------------
    printf("\n      LOGIN \n");
    printf("Enter User ID: ");
    scanf("%s", id);
    printf("Enter Password: ");
    scanf("%s", pass);

    if (strcmp(id, u.userid) != 0 || strcmp(pass, u.password) != 0) {
        printf("\nLogin failed!\n");
        return 0;
    }

    printf("\nLogin Successful!\n");

    // ------------------------------
    // MONTH & YEAR
    // ------------------------------
    printf("\nEnter Month (e.g., Jan): ");
    scanf("%s", u.month);
    printf("Enter Year: ");
    scanf("%d", &u.year);

    int currentMonth = monthToNumber(u.month);

    // ------------------------------
    // INCOME & LIMIT
    // ------------------------------
    printf("Enter Total Monthly Income: ");
    scanf("%f", &u.income);

    printf("Enter Spending Limit (percentage): ");
    scanf("%f", &u.limitPercent);

    u.budget = (u.income * u.limitPercent) / 100;

    // ------------------------------
    // OPEN FILE
    // ------------------------------
    file = fopen("expenses.txt", "a");
    if (file == NULL) {
        printf("Error opening file!\n");
        return 0;
    }

    // ------------------------------
    // PRINT INITIAL MONTH HEADER
    // ------------------------------
    int exists = checkMonthExists(u.month, u.year);
    if (!exists) {
        fprintf(file, "\n                  MONTHLY REPORT \n");
        fprintf(file, "USER: %s\n", u.userid);
        fprintf(file, "Month: %s Year: %d\n", u.month, u.year);
        fprintf(file, "Income: %.2f\n", u.income);
        fprintf(file, "Limit: %.2f%% Budget: %.2f\n", u.limitPercent, u.budget);
        fprintf(file, "                                                 \n");
        fprintf(file, "Date | Category | Item | Cost | Mode \n");
        fprintf(file, "                                                 \n");
    }

    // ------------------------------
    // EXPENSE ENTRY LOOP
    // ------------------------------
    do {
        printf("\nEnter Date (DD/MM): ");
        scanf("%s", date);

        // extract month number from input date
        sscanf(date, "%d/%d", &day, &monthNumber);

        // -----------------------------------------
        // CHECK FOR MONTH CHANGE
        // -----------------------------------------
        if (monthNumber != currentMonth) {

            // Print summary for previous month
            fprintf(file, "                                                   \n");
            fprintf(file, "Total Expense: %.2f\n", totalExpense);
            fprintf(file, " - Cash: %.2f\n", cashTotal);
            fprintf(file, " - Online: %.2f\n", onlineTotal);

            if (totalExpense > u.budget)
                fprintf(file, "WARNING: Expense limit exceeded! Limit: %.2f | Spent: %.2f\n",
                        u.budget, totalExpense);
            else
                fprintf(file, "Within limit. Remaining Budget: %.2f\n",
                        u.budget - totalExpense);

            // Reset counters
            totalExpense = 0;
            cashTotal = 0;
            onlineTotal = 0;
            itemCount = 0;

            // Start new month section
            currentMonth = monthNumber;

            fprintf(file, "\n\n                 MONTHLY REPORT \n");
            fprintf(file, "USER: %s\n", u.userid);
            fprintf(file, "Month: %s Year: %d\n", numberToMonth(monthNumber), u.year);
            fprintf(file, "Income: %.2f\n", u.income);
            fprintf(file, "Limit: %.2f%% Budget: %.2f\n", u.limitPercent, u.budget);
            fprintf(file, "                                                 \n");
            fprintf(file, "Date | Category | Item | Cost | Mode \n");
            fprintf(file, "                                                 \n");
        }

        printf("Enter Category: ");
        scanf("%s", category);

        printf("Enter Item Name: ");
        scanf("%s", itemName);

        printf("Enter Item Cost: ");
        scanf("%f", &itemCost);

        printf("Enter Mode of Payment (cash/online): ");
        scanf("%s", mode);

        totalExpense += itemCost;

        if (strcmp(mode, "cash") == 0)
            cashTotal += itemCost;
        else
            onlineTotal += itemCost;

        fprintf(file, "%-6s | %-8s | %-8s | %.2f | %-6s\n",
                date, category, itemName, itemCost, mode);

        printf("\nAdd another item? (y/n): ");
        scanf(" %c", &choice);

    } while (choice == 'y' || choice == 'Y');

    // ------------------------------
    // FINAL SUMMARY FOR LAST MONTH
    // ------------------------------
    fprintf(file, "                                                   \n");
    fprintf(file, "Total Expense: %.2f\n", totalExpense);
    fprintf(file, " - Cash: %.2f\n", cashTotal);
    fprintf(file, " - Online: %.2f\n", onlineTotal);

    if (totalExpense > u.budget)
        fprintf(file, "WARNING: Expense limit exceeded! Limit: %.2f | Spent: %.2f\n",
                u.budget, totalExpense);
    else
        fprintf(file, "Within limit. Remaining Budget: %.2f\n",
                u.budget - totalExpense);

    fclose(file);

    printf("\nEntries saved successfully.\n");
    return 0;
}

