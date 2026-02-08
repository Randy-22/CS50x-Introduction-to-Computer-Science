#include <cs50.h>
#include <stdio.h>

int main(void)
{
    // ask for the name of the user
    string name = get_string("What's your name? ");

    // print the name on the screen
    printf("hello, %s\n", name);
}
