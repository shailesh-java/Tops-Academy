
#include <stdio.h>

// FUNCTION PROTOTYPES

int fare_for(int stops);

void show_fare_chart(void);
void count_passengers(void);
void daily_collection(void);
void show_seat_map(void);
void show_fare_ladder(void);
void print_ticket_border(void);

void print_discounted(int fare);

int highest_of_three(int a, int b, int c);


int main()
{
    int choice;

    // PASS-BY-VALUE DEMONSTRATION
    int fare = 86;

    printf("\n--- PASS BY VALUE DEMO ---\n");

    print_discounted(fare);

    printf("Main fare after function call: %d\n", fare);

    // MAIN MENU

    do
    {
        printf("\n================================\n");
        printf("          BUS FARE SYSTEM\n");
        printf("================================\n");
        printf("1. Fare chart\n");
        printf("2. Count passengers\n");
        printf("3. Exit\n");
        printf("4. Daily collection\n");
        printf("5. Bus seat map\n");
        printf("6. Fare ladder\n");
        printf("7. Hollow ticket border\n");
        printf("8. Highest of three fares\n");
        printf("================================\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                show_fare_chart();
                break;

            case 2:
                count_passengers();
                break;

            case 3:
                printf("\nThank you! Exiting program.\n");
                break;

            case 4:
                daily_collection();
                break;

            case 5:
                show_seat_map();
                break;

            case 6:
                show_fare_ladder();
                break;

            case 7:
                print_ticket_border();
                break;

            case 8:
            {
                int a, b, c, highest;

                printf("\nEnter three fares: ");
                scanf("%d %d %d", &a, &b, &c);

                highest = highest_of_three(a, b, c);

                printf("Highest fare: Rs. %d\n", highest);

                break;
            }

            default:
                printf("\nTry again\n");
                break;
        }

    } while (choice != 3);

    return 0;
}


// FUNCTION DEFINITIONS


// Task 1: Fare calculation
int fare_for(int stops)
{
    return 10 + (stops - 1) * 4;
}


// Task 2: Fare chart
void show_fare_chart(void)
{
    int stops;

    printf("\n--- BUS FARE CHART ---\n");
    printf("Stops\tFare\n");

    for (stops = 1; stops <= 20; stops++)
    {
        printf("%d\tRs. %d\n", stops, fare_for(stops));
    }
}


// Task 2: Count passengers
void count_passengers(void)
{
    int passengers;
    int total_passengers = 0;

    printf("\nEnter passengers boarding at each stop.\n");
    printf("Enter 0 to finish.\n");

    printf("Passengers: ");
    scanf("%d", &passengers);

    while (passengers != 0)
    {
        total_passengers += passengers;

        printf("Passengers: ");
        scanf("%d", &passengers);
    }

    printf("Total passengers: %d\n", total_passengers);
}


// Task 2: Daily collection
void daily_collection(void)
{
    int tickets;
    int ticket_fare;
    int total_collection = 0;
    int highest_fare = 0;
    int i;

    printf("\nHow many tickets were sold? ");
    scanf("%d", &tickets);

    if (tickets <= 0)
    {
        printf("No tickets sold.\n");
        return;
    }

    for (i = 1; i <= tickets; i++)
    {
        printf("Enter fare for ticket %d: ", i);
        scanf("%d", &ticket_fare);

        total_collection += ticket_fare;

        if (ticket_fare > highest_fare)
        {
            highest_fare = ticket_fare;
        }
    }

    printf("\n--- DAILY COLLECTION ---\n");
    printf("Total collection: Rs. %d\n", total_collection);
    printf("Highest fare: Rs. %d\n", highest_fare);
}


// Task 2: Bus seat map
void show_seat_map(void)
{
    int row;
    int seat;

    printf("\n--- BUS SEAT MAP ---\n");
    printf("XX = Booked Seat\n\n");

    for (row = 1; row <= 10; row++)
    {
        for (seat = 1; seat <= 4; seat++)
        {
            if ((row == 1 && seat == 2) ||
                (row == 3 && seat == 3) ||
                (row == 5 && seat == 1) ||
                (row == 10 && seat == 4))
            {
                printf("XX\t");
            }
            else
            {
                printf("%d%c\t", row, 'A' + seat - 1);
            }

            if (seat == 2)
            {
                printf("\t");
            }
        }

        printf("\n");
    }
}


// Task 2: Fare ladder
void show_fare_ladder(void)
{
    int row;
    int stops;

    printf("\n--- FARE LADDER ---\n");

    for (row = 1; row <= 6; row++)
    {
        for (stops = 1; stops <= row; stops++)
        {
            printf("%d\t", fare_for(stops));
        }

        printf("\n");
    }
}


// Task 2: Hollow ticket border
void print_ticket_border(void)
{
    int row;
    int column;

    printf("\n--- HOLLOW TICKET BORDER ---\n");

    for (row = 1; row <= 5; row++)
    {
        for (column = 1; column <= 24; column++)
        {
            if (row == 1 || row == 5 ||
                column == 1 || column == 24)
            {
                printf("#");
            }
            else
            {
                printf(" ");
            }
        }

        printf("\n");
    }
}


// Task 3: Pass-by-value
void print_discounted(int fare)
{
    fare = fare * 75 / 100;

    printf("Discounted fare: %d\n", fare);
}


// Task 4: Highest of three fares
int highest_of_three(int a, int b, int c)
{
    if (a >= b && a >= c)
    {
        return a;
    }

    if (b >= a && b >= c)
    {
        return b;
    }

    return c;
}
