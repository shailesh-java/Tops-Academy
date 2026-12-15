
#include <stdio.h>

#define MONTHS 12
#define HOUSEHOLDS 3

int main()
{
    // TASK 1: 1D ARRAY - MONTHLY ELECTRICITY READINGS

    int units[MONTHS] = {
        120, 280, 350, 190,
        420, 310, 275, 330,
        150, 400, 290, 360
    };

    int total = 0;
    float average;

    int i;

    printf("====================================\n");
    printf("       YEARLY ELECTRICITY REPORT\n");
    printf("====================================\n");

    printf("\n--- MONTHLY READINGS ---\n");

    for (i = 0; i < MONTHS; i++)
    {
        printf("Month %d: %d units\n", i + 1, units[i]);

        total += units[i];
    }

    average = (float) total / MONTHS;

    printf("\nYearly total: %d units\n", total);
    printf("Monthly average: %.2f units\n", average);


    // TASK 2: HIGHEST, LOWEST AND MONTHS ABOVE 300

    int highest = units[0];
    int lowest = units[0];

    int highest_month = 1;
    int lowest_month = 1;

    int above_300 = 0;

    for (i = 0; i < MONTHS; i++)
    {
        if (units[i] > highest)
        {
            highest = units[i];
            highest_month = i + 1;
        }

        if (units[i] < lowest)
        {
            lowest = units[i];
            lowest_month = i + 1;
        }

        if (units[i] > 300)
        {
            above_300++;
        }
    }

    printf("\n--- READING ANALYSIS ---\n");

    printf("Highest: Month %d = %d units\n",
           highest_month, highest);

    printf("Lowest: Month %d = %d units\n",
           lowest_month, lowest);

    printf("Months above 300 units: %d\n", above_300);


    // TASK 3: 2D ARRAY - THREE HOUSEHOLDS

    int society[HOUSEHOLDS][MONTHS] = {
        {100, 200, 300, 150, 400, 250,
         180, 320, 120, 350, 280, 410},

        {150, 180, 250, 200, 300, 350,
         220, 280, 160, 400, 310, 390},

        {120, 220, 280, 180, 350, 300,
         200, 300, 140, 380, 290, 420}
    };

    int row;
    int col;
    int row_total;

    printf("\n--- SOCIETY HOUSEHOLD TABLE ---\n");

    printf("House\t");

    for (col = 0; col < MONTHS; col++)
    {
        printf("M%d\t", col + 1);
    }

    printf("Total\n");

    for (row = 0; row < HOUSEHOLDS; row++)
    {
        row_total = 0;

        printf("H%d\t", row + 1);

        for (col = 0; col < MONTHS; col++)
        {
            printf("%d\t", society[row][col]);

            row_total += society[row][col];
        }

        printf("%d\n", row_total);
    }


    // TASK 4: MONTHLY SOCIETY TOTALS

    int monthly_total;
    int highest_month_total = 0;
    int highest_society_month = 1;

    printf("\n--- SOCIETY MONTHLY TOTALS ---\n");

    for (col = 0; col < MONTHS; col++)
    {
        monthly_total = 0;

        for (row = 0; row < HOUSEHOLDS; row++)
        {
            monthly_total += society[row][col];
        }

        printf("Month %d: %d units\n",
               col + 1, monthly_total);

        if (monthly_total > highest_month_total)
        {
            highest_month_total = monthly_total;
            highest_society_month = col + 1;
        }
    }

    printf("\nHighest society usage:\n");

    printf("Month %d = %d units\n",
           highest_society_month, highest_month_total);


    /*
       MANUAL ARITHMETIC CHECK:

       Month 1 = 100 + 150 + 120 = 370 units
       Month 12 = 410 + 390 + 420 = 1220 units

       Month 12 has the highest society usage.
    */

    return 0;
}
