#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Command format should be : ./recover (card).raw\n");
        return 1;
    }

    FILE *card = fopen(argv[1], "r");
    if (card == NULL)
    {
        printf("Unable to open file.");
        return 1;
    }

    uint8_t buffer[512];
    int count = 0;
    char filename[1 + sizeof(int) * 3];
    FILE *file = NULL;

    while (fread(buffer, 1, 512, card) == 512)
    {
        if (buffer[0] == 0xff && buffer[1] == 0xd8 && buffer[2] == 0xff &&
            (buffer[3] & 0xf0) == 0xe0)
        {
            if (file != NULL)
                fclose(file);

            sprintf(filename, "%03i.jpg", count);

            count++;

            file = fopen(filename, "w");

            if (file == NULL)
            {
                printf("Unable to create a .jpg file\n");
                fclose(file);
                return 1;
            }

            fwrite(buffer, 512, 1, file);
        }

        else if (file != NULL)
        {
            fwrite(buffer, 1, 512, file);
        }
    }

    if (file != NULL)
    {
        fclose(file);
    }

    fclose(card);
}
