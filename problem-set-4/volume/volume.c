#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>

#define HEADER_SIZE 118

int main (int argc, char *argv[])
{
    if (argc !=4)
    {
        printf("Usage: /.volume input.wav output.wav factor\n");
        return 1;
    }
    char *endptr;
    float factor = strtof((argv[3]), &endptr);

    if (endptr == argv[3] || *endptr != '\0' || !isfinite(factor))
    {
        printf("Invalid volume factor \n");
        return 1;
    }
    FILE *input = fopen(argv[1], "rb");
    
    if (input == NULL)
    {
        printf("could not open file \n");
        return 1;
    }
    FILE *output = fopen(argv[2], "wb");

    if (output == NULL)
    {
        printf("could not open file \n");
        fclose(input);
        return 1;
    }
    unsigned char header[HEADER_SIZE];

    if (fread(header, 1, HEADER_SIZE, input) != HEADER_SIZE)
    {
        printf("could not read WAV header \n");
        fclose(input);
        fclose(output);
        return 1;
    }

    if (fwrite(header, 1, HEADER_SIZE, output) != HEADER_SIZE)
    {
        printf("could not write WAV header \n");
        fclose(input);
        fclose(output);
        return 1;
    }
    int16_t sample;
    
    while (fread(&sample, sizeof(int16_t), 1, input) == 1)
    {
        double modified = (double) sample * factor;
          if (modified > INT16_MAX)
        {
            modified = INT16_MAX;
        }
        else if (modified < INT16_MIN)
        {
            modified = INT16_MIN;
        }
        int16_t mod = (int16_t) modified;

        if (fwrite(&mod,sizeof(int16_t), 1, output) != 1)
        {
            printf("Error writing audio sample.\n");
            fclose(input);
            fclose(output);
            return 1;
        }
    }

    if (ferror(input))
    {
        printf("error reading input file \n");
        fclose(input);
        fclose(output);
        return 1;
    }

    if (fclose(input) != 0)
    {
        printf("error closing imput file \n");
        fclose(output);
        return 1;
    }

    if (fclose(output) != 0)
    {
        printf("error closing output file \n");
        return 1;
    }
    return 0;
}