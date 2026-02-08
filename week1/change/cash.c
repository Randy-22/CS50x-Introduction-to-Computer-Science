#include <cs50.h>
#include <stdio.h>

int calculate_quarters(int cents);
int calculate_dimes(int cents);
int calculate_nickels(int cents);
int calculate_pennies(int cents);


int main(void)
{
    // Prompt the user for change owed, in cents
    int cents;
    do
    {
        cents = get_int("change owed: ");
    }
    while (cents < 0);

    // Calculate how many quarters you should give customer
    int quarters = calculate_quarters(cents);

    // Subtract the value of those quarters from cents
    cents = cents - (quarters * 25);

    // Calculate how many quarters you should give customer
    int dimes = calculate_dimes(cents);

    // Subtract the value of those quarters from cents
    cents = cents - (dimes * 10);

    // Calculate how many quarters you should give customer
    int nickels = calculate_nickels(cents);

    // Subtract the value of those quarters from cents
    cents = cents - (nickels * 5);

        // Calculate how many quarters you should give customer
    int pennies = calculate_pennies(cents);

    // Subtract the value of those quarters from cents
    cents = cents - (pennies * 1);

    // Sum the number of quarters, dimes, nickels, and pennies used
    int total_change = quarters + dimes + nickels + pennies;

    // Print that sum
    printf("%d\n", total_change);
}

int calculate_quarters(int cents)
{
    // Calculate how many quarters you should give customer
    int quarters = 0;
    while (cents >= 25)
    {
        quarters++;
        cents = cents - 25;
    }
    return quarters;
}

int calculate_dimes(int cents)
{
    // calculate how many dimes you should give the customer
    int dimes = 0;
    while (cents >= 10)
    {
        dimes++;
        cents = cents - 10;
    }

    return dimes;
}

int calculate_nickels(int cents)
{
    //calculate how many nickels you should give to the customer
    int nickels = 0;
    while (cents >= 5)
    {
        nickels++;
        cents = cents - 5;
    }

    return nickels;
}

int calculate_pennies(int cents)
{
    //calualte how many pennies you should give to the customer
    int pennies = 0;
    while (cents >= 1)
    {
        pennies++;
        cents = cents - 1;
    }

    return pennies;
}
