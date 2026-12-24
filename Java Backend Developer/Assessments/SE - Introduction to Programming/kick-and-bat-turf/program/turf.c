#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BOOKINGS 1000
#define NAME_LEN 50
#define PHONE_LEN 11
#define FILE_NAME "bookings.txt"
#define OFF_PEAK_RATE 800.0
#define PEAK_RATE 1200.0
#define WEEKEND_EXTRA 200.0
#define DISCOUNT_RATE 0.10
#define CANCEL_FEE_RATE 0.20

typedef struct {
    int id;
    int day;
    int startSlot;
    int hours;
    char name[NAME_LEN];
    char phone[PHONE_LEN];
    double amount;
    double discount;
    double payable;
    int cancelled;
} Booking;

static Booking bookings[MAX_BOOKINGS];
static int bookingCount = 0;
static int nextBookingId = 101;
static int board[7][12];

static const char *dayNames[7] = {
    "Monday", "Tuesday", "Wednesday", "Thursday",
    "Friday", "Saturday", "Sunday"
};

static void clearInputLine(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* discard remaining input */
    }
}

static int readInt(const char *prompt, int min, int max) {
    char line[100];
    char *end;
    long value;

    while (1) {
        printf("%s", prompt);
        if (fgets(line, sizeof(line), stdin) == NULL) {
            printf("\nInput ended. Please restart the program.\n");
            exit(EXIT_FAILURE);
        }
        value = strtol(line, &end, 10);
        while (isspace((unsigned char)*end)) {
            end++;
        }
        if (end == line || *end != '\0' || value < min || value > max) {
            printf("Invalid input. Enter a number from %d to %d.\n", min, max);
        } else {
            return (int)value;
        }
    }
}

static void readText(const char *prompt, char *out, size_t size) {
    while (1) {
        size_t len;
        printf("%s", prompt);
        if (fgets(out, (int)size, stdin) == NULL) {
            printf("\nInput ended. Please restart the program.\n");
            exit(EXIT_FAILURE);
        }
        len = strlen(out);
        if (len > 0 && out[len - 1] == '\n') {
            out[len - 1] = '\0';
        } else {
            clearInputLine();
        }
        if (out[0] != '\0') {
            return;
        }
        printf("This field cannot be empty. Please try again.\n");
    }
}

static void readPhone(char phone[PHONE_LEN]) {
    char input[100];
    int i;
    while (1) {
        readText("Phone (10 digits): ", input, sizeof(input));
        if (strlen(input) == 10) {
            for (i = 0; i < 10 && input[i] >= '0' && input[i] <= '9'; i++) {
                /* validate every digit */
            }
            if (i == 10) {
                memcpy(phone, input, PHONE_LEN);
                return;
            }
        }
        printf("Invalid phone. Enter exactly 10 digits (0-9).\n");
    }
}

static void clearBoard(void) {
    int d, s;
    for (d = 0; d < 7; d++) {
        for (s = 0; s < 12; s++) {
            board[d][s] = 0;
        }
    }
}

static int isWeekend(int day) {
    return day == 6 || day == 7;
}

static double rateForSlot(int day, int slot) {
    double rate = slot <= 6 ? OFF_PEAK_RATE : PEAK_RATE;
    if (isWeekend(day)) {
        rate += WEEKEND_EXTRA;
    }
    return rate;
}

static void rebuildBoard(void) {
    int i, h;
    clearBoard();
    for (i = 0; i < bookingCount; i++) {
        if (!bookings[i].cancelled) {
            for (h = 0; h < bookings[i].hours; h++) {
                int slotIndex = bookings[i].startSlot - 1 + h;
                if (slotIndex >= 0 && slotIndex < 12) {
                    board[bookings[i].day - 1][slotIndex] = bookings[i].id;
                }
            }
        }
    }
}

static void loadBookings(void) {
    FILE *file = fopen(FILE_NAME, "r");
    char line[256];
    if (file == NULL) {
        rebuildBoard();
        return;
    }

    while (fgets(line, sizeof(line), file) != NULL && bookingCount < MAX_BOOKINGS) {
        Booking b;
        int fields = sscanf(line, "%d|%d|%d|%d|%49[^|]|%10[^|]|%lf|%lf|%lf|%d",
                            &b.id, &b.day, &b.startSlot, &b.hours, b.name, b.phone,
                            &b.amount, &b.discount, &b.payable, &b.cancelled);
        if (fields == 10 && b.day >= 1 && b.day <= 7 &&
            b.startSlot >= 1 && b.startSlot <= 12 &&
            b.hours >= 1 && b.hours <= 3 &&
            b.startSlot + b.hours - 1 <= 12) {
            bookings[bookingCount++] = b;
            if (b.id >= nextBookingId) {
                nextBookingId = b.id + 1;
            }
        }
    }
    fclose(file);
    rebuildBoard();
}

static int saveBookings(void) {
    FILE *file = fopen(FILE_NAME, "w");
    int i;
    if (file == NULL) {
        printf("Error: Could not open %s for saving.\n", FILE_NAME);
        return 0;
    }
    for (i = 0; i < bookingCount; i++) {
        Booking *b = &bookings[i];
        fprintf(file, "%d|%d|%d|%d|%s|%s|%.2f|%.2f|%.2f|%d\n",
                b->id, b->day, b->startSlot, b->hours, b->name, b->phone,
                b->amount, b->discount, b->payable, b->cancelled);
    }
    fclose(file);
    return 1;
}

static void showWeekBoard(void) {
    int d, s;
    printf("\n========================= WEEK BOARD =========================\n");
    printf("%-12s", "Day");
    for (s = 1; s <= 12; s++) {
        printf("%5d", s);
    }
    printf("\n");
    for (d = 0; d < 7; d++) {
        printf("%-12s", dayNames[d]);
        for (s = 0; s < 12; s++) {
            if (board[d][s] == 0) {
                printf("%5s", "--");
            } else {
                printf("%5d", board[d][s]);
            }
        }
        printf("\n");
    }
    printf("Slots: 1=12-1 PM, 2=1-2 PM ... 12=11 PM-12 AM\n");
}

static int slotsAreFree(int day, int startSlot, int hours) {
    int h;
    for (h = 0; h < hours; h++) {
        if (board[day - 1][startSlot - 1 + h] != 0) {
            return 0;
        }
    }
    return 1;
}

static void newBooking(void) {
    Booking b;
    int h;
    double total = 0.0;

    if (bookingCount >= MAX_BOOKINGS) {
        printf("Booking storage is full. Cannot add more bookings.\n");
        return;
    }

    printf("\n--- NEW BOOKING ---\n");
    b.day = readInt("Day (1=Mon ... 7=Sun): ", 1, 7);
    b.startSlot = readInt("Start slot (1-12): ", 1, 12);
    b.hours = readInt("Hours (1-3): ", 1, 3);

    if (b.startSlot + b.hours - 1 > 12) {
        printf("Rejected: Booking cannot end after midnight. Last slot is 12.\n");
        return;
    }
    if (!slotsAreFree(b.day, b.startSlot, b.hours)) {
        printf("Rejected: One or more selected hours are already booked.\n");
        return;
    }

    readText("Team name (no spaces recommended): ", b.name, sizeof(b.name));
    readPhone(b.phone);

    for (h = 0; h < b.hours; h++) {
        total += rateForSlot(b.day, b.startSlot + h);
    }
    b.amount = total;
    b.discount = b.hours == 3 ? total * DISCOUNT_RATE : 0.0;
    b.payable = b.amount - b.discount;
    b.id = nextBookingId++;
    b.cancelled = 0;
    bookings[bookingCount++] = b;

    for (h = 0; h < b.hours; h++) {
        board[b.day - 1][b.startSlot - 1 + h] = b.id;
    }

    printf("\n--------------- BOOKING RECEIPT ---------------\n");
    printf("Booking ID : %d\n", b.id);
    printf("Name       : %s\n", b.name);
    printf("Phone      : %s\n", b.phone);
    printf("Day        : %s\n", dayNames[b.day - 1]);
    printf("Slots      : %d to %d\n", b.startSlot, b.startSlot + b.hours - 1);
    printf("Amount     : Rs. %.2f\n", b.amount);
    printf("Discount   : Rs. %.2f\n", b.discount);
    printf("Payable    : Rs. %.2f\n", b.payable);
    printf("-----------------------------------------------\n");
    printf("Booking %d saved successfully.\n", b.id);
}

static void cancelBooking(void) {
    int id, i, h;
    printf("\n--- CANCEL BOOKING ---\n");
    id = readInt("Enter booking ID: ", 1, 2147483647);
    for (i = 0; i < bookingCount; i++) {
        if (bookings[i].id == id && !bookings[i].cancelled) {
            double fee = bookings[i].payable * CANCEL_FEE_RATE;
            double refund = bookings[i].payable - fee;
            bookings[i].cancelled = 1;
            for (h = 0; h < bookings[i].hours; h++) {
                board[bookings[i].day - 1][bookings[i].startSlot - 1 + h] = 0;
            }
            printf("Booking %d cancelled.\n", id);
            printf("Cancellation fee (20%%): Rs. %.2f\n", fee);
            printf("Refund (80%%): Rs. %.2f\n", refund);
            return;
        }
    }
    printf("Active booking not found for ID %d.\n", id);
}

static void searchBooking(void) {
    char query[100];
    int i, found = 0;
    printf("\n--- SEARCH BOOKING ---\n");
    readText("Enter team name or 10-digit phone: ", query, sizeof(query));
    for (i = 0; i < bookingCount; i++) {
        Booking *b = &bookings[i];
        if (!b->cancelled && (strcmp(b->name, query) == 0 || strcmp(b->phone, query) == 0)) {
            printf("ID: %d | Name: %s | Day: %s | Slots: %d-%d | Payable: Rs. %.2f\n",
                   b->id, b->name, dayNames[b->day - 1],
                   b->startSlot, b->startSlot + b->hours - 1, b->payable);
            found = 1;
        }
    }
    if (!found) {
        printf("No booking found.\n");
    }
}

static void dayReport(void) {
    int day, i, h, bookedHours = 0;
    double collection = 0.0;
    printf("\n--- DAY REPORT ---\n");
    day = readInt("Choose day (1=Mon ... 7=Sun): ", 1, 7);

    for (i = 1; i <= 12; i++) {
        for (h = 0; h < bookingCount; h++) {
            Booking *b = &bookings[h];
            if (!b->cancelled && b->day == day && b->startSlot == i) {
                printf("ID: %d | Name: %s | Slots: %d-%d | Payable: Rs. %.2f\n",
                       b->id, b->name, b->startSlot,
                       b->startSlot + b->hours - 1, b->payable);
                bookedHours += b->hours;
                collection += b->payable;
            }
        }
    }
    printf("Booked hours: %d of 12\n", bookedHours);
    printf("Occupancy: %.1f%%\n", (bookedHours / 12.0) * 100.0);
    printf("Total collection: Rs. %.2f\n", collection);
}

static void showMenu(void) {
    printf("\n========== KICK & BAT TURF ==========\n");
    printf("1. Week board\n");
    printf("2. New booking\n");
    printf("3. Cancel booking\n");
    printf("4. Search booking\n");
    printf("5. Day report\n");
    printf("6. Save & Exit\n");
}

int main(void) {
    int choice;
    loadBookings();
    printf("Welcome to Kick & Bat Turf Booking System!\n");
    while (1) {
        showMenu();
        choice = readInt("Choose option (1-6): ", 1, 6);
        switch (choice) {
            case 1:
                showWeekBoard();
                break;
            case 2:
                newBooking();
                break;
            case 3:
                cancelBooking();
                break;
            case 4:
                searchBooking();
                break;
            case 5:
                dayReport();
                break;
            case 6:
                if (saveBookings()) {
                    printf("All bookings saved to %s. Goodbye!\n", FILE_NAME);
                }
                return 0;
            default:
                /* readInt prevents this case */
                break;
        }
    }
}
