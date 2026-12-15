
/*
 * File Name: parking_fee.c
 * Purpose: Calculate parking fees for two-wheelers and four-wheelers.
 * Date: 15-12-2026
 */

#include <stdio.h>

int main(void) {
    // Declare variables for vehicle type, hours, rate and fee.
    char vehicle_type;
    int parked_hours;
    int hourly_rate;
    int parking_fee;

    // Read vehicle type from the user.
    printf("Enter vehicle type (T/F): ");
    scanf(" %c", &vehicle_type);

    // Read total parked hours from the user.
    printf("Enter parked hours: ");
    scanf("%d", &parked_hours);

    // Check whether the entered parking hours are valid.
    if (parked_hours < 1) {
        printf("Error: Hours must be at least 1.\n");
        return 0;
    }

    // Select the hourly rate based on vehicle type.
    if (vehicle_type == 'T') {
        hourly_rate = 10;
    } else if (vehicle_type == 'F') {
        hourly_rate = 30;
    } else {
        printf("Error: Invalid vehicle type.\n");
        return 0;
    }

    // Calculate the fee after allowing the first hour free.
    parking_fee = (parked_hours - 1) * hourly_rate;

    // Display the final parking fee.
    printf("Parking Fee: Rs. %d\n", parking_fee);

    return 0;
}
