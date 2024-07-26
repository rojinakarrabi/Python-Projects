#include <cs50.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef uint8_t BYTE;

const int BLOCK_SIZE = 512;

int main(int argc, char *argv[])
{
    // Show correct usage of the program if necessary.
    if (argc != 2)
    {
        printf("Usage: ./recover IMAGE\n");
        return 1;
    }

    // Declare the file name and open it, show error if unable to open.
    char *inputName = argv[1];
    FILE *input = fopen(inputName, "r");
    if (input == NULL)
    {
        printf("Could not open the file %s.\n", inputName);
        return 1;
    }

    // Declares an array to store the block of bytes; a bool to check if it is a JPEG and a counter
    // of created files.
    BYTE block[BLOCK_SIZE];
    bool probablyJPEG = false;
    int outputNumber = 0; // O counter is used to update the file name.

    // Declare the output variable to be able to close the file after finding another jpeg.
    FILE *output = NULL;

    // Declares a variable to check whether the output file is still open or not.
    bool outputIsOpen = false;

    while (fread(block, 1, BLOCK_SIZE, input) == BLOCK_SIZE)
    {
        // If the block is empty and we have already read a file, the loop ends and closes the file.
        bool emptyBlock = true;
        for (int i = 0; i < BLOCK_SIZE; i++)
        {
            if (block[i] != 0)
            {
                emptyBlock = false;
                break;
            }
        }
        if (emptyBlock && outputNumber > 0)
        {
            fclose(output);
            outputIsOpen = false;
            break;
        }

        // If the block starts with the characteristic bytes of a jpeg: close the previous file - if
        // it exists; Mark that it is probably a new jpeg; create a new file and increase the
        // counter.
        if (block[0] == 0xff && block[1] == 0xd8 && block[2] == 0xff && block[3] >= 0xe0)
        {
            if (outputNumber > 0)
            {
                fclose(output);
            }

            probablyJPEG = true;

            char outputName[8]; // Array of characters in which the file name will be stored e.g.:
                                // 000.txt.
            sprintf(outputName, "%03i.jpg", outputNumber);

            output = fopen(outputName, "w");
            if (output == NULL)
            {
                printf("Could not create the file %s.\n", outputName);
                return 1;
            }
            outputIsOpen = true;
            outputNumber++;
        }

        // Writes a block of the probable jpeg to the created file;
        // As this process is a loop, it writes the blocks to the output until it finds another
        // probable jpeg or finds an empty block.
        if (probablyJPEG)
        {
            fwrite(block, 1, BLOCK_SIZE, output);
        }
    }

    // If the output file is still open, close it.
    if (outputIsOpen)
    {
        fclose(output);
    }

    // Closes the input file.
    fclose(input);
    return 0;
}
