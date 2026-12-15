
#include <stdio.h>

int main(void)
{
    char t;
    int h, f, r;

    printf("Enter vehicle type (T/F): ");
    scanf(" %c", &t);

    printf("Enter parked hours: ");
    scanf("%d", &h);

    if (h < 1)
    {
        printf("Error: Hours must be at least 1.\n");
        return 0;
    }

    if (t == 'T')
    {
        r = 10;
    }
    else if (t == 'F')
    {
        r = 30;
    }
    else
    {
        printf("Error: Invalid vehicle type.\n");
        return 0;
    }

    f = (h - 1) * r; 

    printf("Parking Fee: Rs. %d\n", f);

    return 0;
}
