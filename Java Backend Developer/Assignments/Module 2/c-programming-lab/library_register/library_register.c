
#include <stdio.h>
#include <string.h>

// Structure for Date
struct Date
{
    int day;
    int month;
    int year;
};

// Structure for Book
struct Book
{
    int id;
    char title[30];
    char member[30];
    struct Date issue_date;
};

// Function declarations
void save_register(struct Book books[], int count);
void load_register(struct Book books[], int count);
void log_action(char action[], int id, int day, int month, int year);
void print_book(struct Book b);
void show_register(struct Book books[], int count);

int main()
{
    // Default eight books
    struct Book books[8] = {
        {101, "Ocean_Notes", "", {0, 0, 0}},
        {102, "Java_Basics", "", {0, 0, 0}},
        {103, "C_Programming", "", {0, 0, 0}},
        {104, "Web_Development", "", {0, 0, 0}},
        {105, "Database_Design", "", {0, 0, 0}},
        {106, "Python_Guide", "", {0, 0, 0}},
        {107, "Spring_Boot", "", {0, 0, 0}},
        {108, "Computer_Networks", "", {0, 0, 0}}
    };

    // Load saved register at program start
    load_register(books, 8);

    int choice;

    do
    {
        printf("\n===== LIBRARY REGISTER =====\n");
        printf("1. Issue Book\n");
        printf("2. Return Book\n");
        printf("3. Show Register\n");
        printf("4. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        // Option 1: Issue book
        if (choice == 1)
        {
            int search_id;
            int found = -1;
            int day, month, year;
            char member_name[30];

            printf("Enter Book ID: ");
            scanf("%d", &search_id);

            for (int i = 0; i < 8; i++)
            {
                if (books[i].id == search_id)
                {
                    found = i;
                    break;
                }
            }

            if (found == -1)
            {
                printf("No such book\n");
            }
            else if (strlen(books[found].member) > 0)
            {
                printf("Already issued to %s\n",
                       books[found].member);
            }
            else
            {
                printf("Enter member name: ");
                scanf("%29s", member_name);

                printf("Enter issue date (day month year): ");
                scanf("%d %d %d", &day, &month, &year);

                strcpy(books[found].member, member_name);

                books[found].issue_date.day = day;
                books[found].issue_date.month = month;
                books[found].issue_date.year = year;

                printf("Issued: %d, %s, %02d/%02d/%04d\n",
                       books[found].id,
                       books[found].member,
                       day, month, year);

                // Add issue action to log file
                log_action("ISSUED", search_id,
                           day, month, year);
            }
        }

        // Option 2: Return book
        else if (choice == 2)
        {
            int search_id;
            int found = -1;
            int day, month, year;

            printf("Enter Book ID to return: ");
            scanf("%d", &search_id);

            for (int i = 0; i < 8; i++)
            {
                if (books[i].id == search_id)
                {
                    found = i;
                    break;
                }
            }

            if (found == -1)
            {
                printf("No such book\n");
            }
            else if (strlen(books[found].member) == 0)
            {
                printf("Book is already Available\n");
            }
            else
            {
                printf("Enter return date (day month year): ");
                scanf("%d %d %d", &day, &month, &year);

                printf("Returned by: %s\n",
                       books[found].member);

                // Add return action to log file
                log_action("RETURNED", search_id,
                           day, month, year);

                // Clear member and issue date
                strcpy(books[found].member, "");

                books[found].issue_date.day = 0;
                books[found].issue_date.month = 0;
                books[found].issue_date.year = 0;

                printf("Book returned successfully!\n");
            }
        }

        // Option 3: Show register
        else if (choice == 3)
        {
            show_register(books, 8);
        }

        // Option 4: Save and Exit
        else if (choice == 4)
        {
            save_register(books, 8);

            printf("Register saved successfully!\n");
            printf("Thank you for using Library Register!\n");
        }

        else
        {
            printf("Invalid choice! Try again.\n");
        }

    } while (choice != 4);

    return 0;
}

// Task 1: Save register into library.txt
void save_register(struct Book books[], int count)
{
    FILE *fp = fopen("library.txt", "w");

    if (fp == NULL)
    {
        printf("Error: Could not open library.txt\n");
        return;
    }

    for (int i = 0; i < count; i++)
    {
        char member_name[30];

        if (strlen(books[i].member) == 0)
        {
            strcpy(member_name, "-");
        }
        else
        {
            strcpy(member_name, books[i].member);
        }

        fprintf(fp, "%d %s %s %d %d %d\n",
                books[i].id,
                books[i].title,
                member_name,
                books[i].issue_date.day,
                books[i].issue_date.month,
                books[i].issue_date.year);
    }

    fclose(fp);
}

// Task 2: Load register from library.txt
void load_register(struct Book books[], int count)
{
    FILE *fp = fopen("library.txt", "r");

    if (fp == NULL)
    {
        printf("No saved register found. Using default books.\n");
        return;
    }

    for (int i = 0; i < count; i++)
    {
        char member_name[30];

        int result = fscanf(fp, "%d %29s %29s %d %d %d",
                            &books[i].id,
                            books[i].title,
                            member_name,
                            &books[i].issue_date.day,
                            &books[i].issue_date.month,
                            &books[i].issue_date.year);

        if (result != 6)
        {
            break;
        }

        if (strcmp(member_name, "-") == 0)
        {
            strcpy(books[i].member, "");
        }
        else
        {
            strcpy(books[i].member, member_name);
        }
    }

    fclose(fp);

    printf("Register loaded successfully!\n");
}

// Task 3: Append issue/return action to log
void log_action(char action[], int id,
                int day, int month, int year)
{
    FILE *fp = fopen("library_log.txt", "a");

    if (fp == NULL)
    {
        printf("Error: Could not open library_log.txt\n");
        return;
    }

    fprintf(fp, "%s %d %02d/%02d/%04d\n",
            action, id, day, month, year);

    fclose(fp);
}

// Print one book
void print_book(struct Book b)
{
    printf("%-5d %-22s ", b.id, b.title);

    if (strlen(b.member) == 0)
    {
        printf("Available\n");
    }
    else
    {
        printf("Issued to %s | Date: %02d/%02d/%04d\n",
               b.member,
               b.issue_date.day,
               b.issue_date.month,
               b.issue_date.year);
    }
}

// Show complete register
void show_register(struct Book books[], int count)
{
    printf("\n===== LIBRARY REGISTER =====\n");
    printf("%-5s %-22s %s\n", "ID", "TITLE", "STATUS");

    for (int i = 0; i < count; i++)
    {
        print_book(books[i]);
    }
}
