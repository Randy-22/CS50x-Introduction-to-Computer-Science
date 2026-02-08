#include <cs50.h>
#include <stdio.h>

void print_row(int spaces, int bricks);

int main(void) {
    int n;

    // take user input and check that it is greater than zero

    do {
        n = get_int("Height: ");
    }
    while (n < 1);

    // print bricks
    for (int i = 0; i < n; i++)
    {
        int num_space = n - i - 1;
        int num_bricks = i + 1;
        print_row(num_space, num_bricks);
    }

    return 0;
}

void print_row(int spaces, int bricks)
{
    for (int i = 0; i < spaces; i++)
    {
        printf(" ");
    }

    for (int i = 0; i < bricks; i++)
    {
        printf("#");
    }

    printf("\n");
}
