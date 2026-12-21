#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
 
int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Usage: ./recover FILE\n");
        return 1;
    }
    FILE *card = fopen(argv[1],  "rb");

    if (card == NULL)
    {
        printf("Could not open file.\n");
        return 1;
    }
    uint8_t buffer [512];
    int cnt = 0;
    FILE *jpeg = NULL;

    while (fread(buffer,1,512,card) == 512)
    {
        if (buffer[0] == 0xff && buffer[1] == 0xd8 && buffer[2] == 0xff && (buffer[3] & 0xf0) == 0xe0)
        {
            if ( jpeg != NULL)
            {
                fclose(jpeg);
            }
            char filename[8];
            sprintf(filename, "%03i.jpg", cnt);
            cnt++;
            jpeg = fopen(filename, "wb");
            
            if (jpeg == NULL)
            {
                fclose(card);
                return 1;
            }
            fwrite(buffer, 1, 512, jpeg);
        }
        else if (jpeg != NULL)
        {
            fwrite(buffer, 1, 512, jpeg);
        }
    }

    if ( jpeg != NULL)
    {
        fclose(jpeg);
    }
    fclose(card);
    return 0;
}