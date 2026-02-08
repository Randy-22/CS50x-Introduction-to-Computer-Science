#include <stdio.h>
#include <cs50.h>
#include <stdlib.h>
#include <ctype.h>

int main(int argc, char *argv[])
{
    // get input from the command line

    // check if the input is exactly two
    if (argc != 2)
    {
        printf("Usage: ./caesar Key\n");
        return 1;
    }

    // check if it is an alphabet
    for (int i = 0; argv[1][i] != '\0'; i++)
    {
        if (isalpha(argv[1][i]))
        {
            printf("Usage: ./caesar Key\n");
            return 1;
        }
    }

    // Convert argv[1] from a `string` to an `int`
    int number = atoi(argv[1]);

    // Get the plaintext
    string plaintext = get_string("Plaintext: ");

    //print the output
    printf("ciphertext: ");

    // For each character in the plaintext:
    for (int i = 0; plaintext[i] != '\0'; i++)
    {
        // Rotate the character if it's a letter
        if (isalpha(plaintext[i]))
        {
            if (isupper(plaintext[i]))
            {
                // convert the ascii to alphabetical indexing and back
                int letter = plaintext[i] - 65;
                int results = ((letter + number) % 26) + 65;
                printf("%c", results);
            }
            else if (islower(plaintext[i]))
            {
                // convert the ascii to alphabetical indexing
                int letter = plaintext[i] - 97;
                int results = ((letter + number) % 26) + 97;
                printf("%c", results);
            }
        }
        // print the character if it's not an alphabet
        else
        {
            printf("%c", plaintext[i]);
        }
    }
    // print a new line
    printf("\n");

}
