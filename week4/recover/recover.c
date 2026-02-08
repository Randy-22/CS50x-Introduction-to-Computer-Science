#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    // Accept a single command-line argument
    if (argc != 2)
    {
        printf("Usage: ./recover FILE\n");
        return 1;
    }

    // Open the memory card
    FILE *card = fopen(argv[1], "r");

    if (card == NULL)
    {
        printf("Could not open file\n");
    }

    const int chunks = 512;

    // Create a buffer for a block of data
    uint8_t buffer[chunks];

    // file counter
    int file_counter = 0;

    // initiate a file that pointer to the file
    FILE *img;

    // While there's still data left to read from the memory card
    while (fread(buffer, 1, chunks, card) == chunks)
    {
        // check if the file is a start of a new JPEG
        if (buffer[0] == 0xff && buffer[1] == 0xd8 && buffer[2] == 0xff &&
            (buffer[3] & 0xf0) == 0xe0)
        {
            // first check if i don't have a file i am already writing to
            if (file_counter == 0)
            {
                // create a new file
                char filename[10]; // create  a filename variable

                sprintf(filename, "%03i.jpg", file_counter);

                // open a new file with the filename
                img = fopen(filename, "w");

                // write to the new file
                fwrite(buffer, 1, chunks, img);

                // increase the file counter
                file_counter++;
            }

            // write to a new file
            else if (file_counter > 0)
            {
                fclose(img);

                // create a new file
                char filename[10]; // create  a filename variable

                sprintf(filename, "%03i.jpg", file_counter);

                // open a new file with the filename
                img = fopen(filename, "w");

                // write to the new file
                fwrite(buffer, 1, chunks, img);

                // increase the file counter
                file_counter++;
            }
        }
        else if (file_counter > 0)
        {
            // continue writing to the existing file
            fwrite(&buffer, 1, chunks, img);
        }
    }

    // close any remaining files
    fclose(card);
    fclose(img);
}
