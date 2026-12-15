
#include <stdio.h>

#define DAYS 7
#define ITEMS 3

// Save all daily sales in a file.
void save_sales(int sold[DAYS][ITEMS]) {
    FILE *file;
    int day, item;

    file = fopen("sales.txt", "w");

    if (file == NULL) {
        printf("Error: Could not open sales.txt for saving.\n");
        return;
    }

    for (day = 0; day < DAYS; day++) {
        for (item = 0; item < ITEMS; item++) {
            fprintf(file, "%d ", sold[day][item]);
        }
        fprintf(file, "\n");
    }

    fclose(file);
    printf("Sales saved successfully.\n");
}

// Load saved sales when the program starts.
void load_sales(int sold[DAYS][ITEMS]) {
    FILE *file;
    int day, item;

    file = fopen("sales.txt", "r");

    if (file == NULL) {
        printf("No previous sales file found. Starting with zero sales.\n");
        return;
    }

    for (day = 0; day < DAYS; day++) {
        for (item = 0; item < ITEMS; item++) {
            if (fscanf(file, "%d", &sold[day][item]) != 1) {
                fclose(file);
                printf("Warning: Sales file is incomplete.\n");
                return;
            }
        }
    }

    fclose(file);
    printf("Previous sales loaded successfully.\n");
}

// Read and store sales for one day.
void add_sales(int sold[DAYS][ITEMS]) {
    int day, item;
    int quantities[ITEMS];

    printf("Enter day number (1 to %d): ", DAYS);
    if (scanf("%d", &day) != 1) {
        printf("Invalid day input.\n");
        return;
    }

    if (day < 1 || day > DAYS) {
        printf("Error: Day must be between 1 and %d.\n", DAYS);
        return;
    }

    printf("Enter Tea quantity: ");
    if (scanf("%d", &quantities[0]) != 1 || quantities[0] < 0) {
        printf("Invalid quantity. Enter zero or a positive number.\n");
        return;
    }

    printf("Enter Coffee quantity: ");
    if (scanf("%d", &quantities[1]) != 1 || quantities[1] < 0) {
        printf("Invalid quantity. Enter zero or a positive number.\n");
        return;
    }

    printf("Enter Samosa quantity: ");
    if (scanf("%d", &quantities[2]) != 1 || quantities[2] < 0) {
        printf("Invalid quantity. Enter zero or a positive number.\n");
        return;
    }

    for (item = 0; item < ITEMS; item++) {
        sold[day - 1][item] = quantities[item];
    }

    printf("Sales recorded for Day %d.\n", day);
}

// Display daily quantities, revenue and weekly summary.
void weekly_report(int sold[DAYS][ITEMS]) {
    int price[ITEMS] = {10, 15, 12};
    int day, item;
    int daily_revenue;
    int weekly_revenue = 0;
    int best_day = 1;
    int best_revenue = -1;

    printf("\n========== WEEKLY SALES REPORT ==========\n");
    printf("Day\tTea\tCoffee\tSamosa\tRevenue\n");

    for (day = 0; day < DAYS; day++) {
        daily_revenue = 0;

        for (item = 0; item < ITEMS; item++) {
            daily_revenue += sold[day][item] * price[item];
        }

        printf("%d\t%d\t%d\t%d\tRs. %d\n",
               day + 1,
               sold[day][0],
               sold[day][1],
               sold[day][2],
               daily_revenue);

        weekly_revenue += daily_revenue;

        if (daily_revenue > best_revenue) {
            best_revenue = daily_revenue;
            best_day = day + 1;
        }
    }

    printf("-----------------------------------------\n");
    printf("Weekly Revenue: Rs. %d\n", weekly_revenue);
    printf("Best Day: Day %d (Rs. %d)\n", best_day, best_revenue);
}

// Display one star for every Rs. 20 of daily revenue.
void show_bar_chart(int sold[DAYS][ITEMS]) {
    int price[ITEMS] = {10, 15, 12};
    int day, item;
    int daily_revenue;
    int stars, count;

    printf("\n========== DAILY REVENUE BAR CHART ==========\n");

    for (day = 0; day < DAYS; day++) {
        daily_revenue = 0;

        for (item = 0; item < ITEMS; item++) {
            daily_revenue += sold[day][item] * price[item];
        }

        stars = daily_revenue / 20;

        printf("Day %d | ", day + 1);

        for (count = 0; count < stars; count++) {
            printf("*");
        }

        printf(" (Rs. %d)\n", daily_revenue);
    }
}

// Display the menu and perform the selected operation.
int main(void) {
    int sold[DAYS][ITEMS] = {0};
    int choice;

    load_sales(sold);

    do {
        printf("\n========== CHAI SALES MENU ==========\n");
        printf("1. Add day's sales\n");
        printf("2. Weekly report\n");
        printf("3. Save\n");
        printf("4. Exit\n");
        printf("5. Bar chart\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid menu input. Please restart the program.\n");
            return 1;
        }

        switch (choice) {
            case 1:
                add_sales(sold);
                break;

            case 2:
                weekly_report(sold);
                break;

            case 3:
                save_sales(sold);
                break;

            case 4:
                printf("Thank you! Exiting Chai Sales Log.\n");
                break;

            case 5:
                show_bar_chart(sold);
                break;

            default:
                printf("Invalid choice. Please select 1 to 5.\n");
        }

    } while (choice != 4);

    return 0;
}
