
#include <stdio.h>

#define GST_PERCENT 5

int main() {

    // Variables
    char item_code;
    char member;
    int quantity;

    float rate = 0;
    float subtotal = 0;
    float discount_percent = 0;
    float discount_amount = 0;
    float member_discount = 0;
    float discounted_total = 0;
    float gst_amount = 0;
    float grand_total = 0;
    float line_total = 0;

    // Store Banner
    printf("====================================\n");
    printf("       SHREE KRISHNA KIRANA STORE\n");
    printf("              AHMEDABAD\n");
    printf("           Ph: 9XXXXXXXXX\n");
    printf("------------------------------------\n");
    printf("              TAX INVOICE\n");
    printf("====================================\n");

    // Item Menu
    printf("\n========== ITEM MENU ==========\n");
    printf("A - Rice (Rs. 45.50)\n");
    printf("B - Dal  (Rs. 120.00)\n");
    printf("C - Oil  (Rs. 150.25)\n");

    // Item Input
    printf("\nEnter Item Code: ");
    scanf(" %c", &item_code);

    printf("Enter Quantity: ");
    scanf("%d", &quantity);

    // Switch Case
    switch (item_code) {

        case 'A':
        case 'a':
            rate = 45.50;
            break;

        case 'B':
        case 'b':
            rate = 120.00;
            break;

        case 'C':
        case 'c':
            rate = 150.25;
            break;

        default:
            printf("\nInvalid item code\n");
            return 0;
    }

    // Line Total
    line_total = rate * quantity;
    subtotal = line_total;

    // Discount Ladder
    if (subtotal <= 200) {
        discount_percent = 0;
    }
    else if (subtotal <= 500) {
        discount_percent = 5;
    }
    else {
        discount_percent = 10;
    }

    discount_amount = subtotal * discount_percent / 100.0;

    discounted_total = subtotal - discount_amount;

    // Membership Input
    printf("\nMember? (Y/N): ");
    scanf(" %c", &member);

    // Nested If
    if (member == 'Y' || member == 'y') {

        if (subtotal > 300) {
            member_discount = 10;
        }

    }

    // GST After All Discounts
    discounted_total = discounted_total - member_discount;

    gst_amount = discounted_total * GST_PERCENT / 100.0;

    grand_total = discounted_total + gst_amount;

    // Final Bill
    printf("\n========== FINAL BILL ==========\n");
    printf("Item Code: %c\n", item_code);
    printf("Quantity: %d\n", quantity);
    printf("Rate: Rs. %.2f\n", rate);
    printf("Line Total: Rs. %.2f\n", line_total);
    printf("Subtotal: Rs. %.2f\n", subtotal);

    printf("Discount: %.2f%%\n", discount_percent);
    printf("Discount Amount: Rs. %.2f\n", discount_amount);
    printf("Membership Discount: Rs. %.2f\n", member_discount);

    printf("GST (%d%%): Rs. %.2f\n", GST_PERCENT, gst_amount);
    printf("------------------------------------\n");
    printf("GRAND TOTAL: Rs. %.2f\n", grand_total);
    printf("====================================\n");
    printf("Thank you, visit again!\n");

    return 0;
}
