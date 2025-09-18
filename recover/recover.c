#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#define BUFFER_SIZE 512

int main(int argc, char *argv[])
{
     if (argc != 2)
     {
        printf("Usage: ./recover FILE\n");
        return 1;
     }

    FILE *card = fopen(argv[1], "r");
    if (card == NULL)
    {
        printf("Error opening file\n");
        return 1;
    }

    uint8_t buffer[BUFFER_SIZE];
    int file_count = 0;
    char jpeg_filename[8];
    FILE *jpeg = NULL;

    while (fread(buffer, 1, BUFFER_SIZE, card) == BUFFER_SIZE)
    {
        if (buffer[0] == 0xff && buffer[1] == 0xd8 && buffer[2] == 0xff && buffer[3] >= 0xe0 && buffer[3] <= 0xef)
        {

            if (jpeg != NULL)
            {
                fclose(jpeg);
            }

            sprintf(jpeg_filename, "%03i.jpg", file_count);

            jpeg = fopen(jpeg_filename, "wb");
            if (jpeg == NULL)
            {
                printf("Error opening file\n");
                fclose(card);
                return 1;
            }

            file_count++;
        }

        if (jpeg != NULL)
        {
            fwrite(buffer, 1, BUFFER_SIZE, jpeg);
        }
    }

    if (jpeg != NULL)
    {
        fclose(jpeg);
    }

    fclose(card);

    return 0;
}
