#include <cs50.h>
#include <stdint.h>
#include <stdio.h>

int main(int argc, char *argv[])
{
    // check for usage
    if (argc != 2)
    {
        printf("Usage: ./pdf.c input\n");
        return 1;
    }

    // open the file
    FILE *input = fopen(argv[1], "r");

    // create a buffer
    uint8_t buffer[4];

    // create an array of signature bytes
    uint8_t signature[] = {0x25, 0x50, 0x44, 0x46};

    // Read for the first 4 bytes of the input
    fread(buffer, sizeof(uint8_t), 4, input);

    // check the first 4 bytes against the signature byte
    for (int i = 0; i < 4; i++)
    {
        if (signature[i] != buffer[i])
        {
            printf("File is not a PDF\n");
            return 1;
        }
    }

    // sucess
    printf("This is a PDF!\n");

    // close the file
    fclose(input);

    return 0;
}
