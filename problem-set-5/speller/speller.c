
#include <stdio.h>
#include <ctype.h>
#include <stdbool.h>
#include <time.h>
#include "dictionary.h"
#define DICTIONARY "dictionaries/large"

int main(int argc, char *argv[])
{
    if (argc < 2 || argc > 3)
    {
        printf("Incorrect usage of the program\n");
        return 1;
    }
    char *dictionary = (argc == 3) ? argv[1] : DICTIONARY;
    double time_load = 0.0, time_check = 0.0;
    double time_size = 0.0, time_unload = 0.0;
    clock_t before = clock();
    bool loaded = load(dictionary);
    clock_t after = clock();
    time_load = (double)(after - before) / CLOCKS_PER_SEC;

    if (!loaded)
    {
        printf("Could not load %s.\n", dictionary);
        return 1;
    }
    char *text = (argc == 3) ? argv[2] : argv[1];
    FILE *file = fopen(text, "r");

    if (file == NULL)
    {
        printf("Could not open %s.\n", text);
        unload();
        return 1;
    }
    printf("\nMISSPELLED WORDS\n");
    int ind = 0, misspelling = 0, words = 0;
    char word[LENGTH + 1];
    char c;
    bool too_long = false;

    while (fread(&c, sizeof(char), 1, file))
    {
        if (isalpha((unsigned char)c) || (c == '\'' && ind > 0))
        {
            if (ind < LENGTH && !too_long)
            {
                word[ind] = c;
                ind++;
            }
            else
            {
                too_long = true;
            }
        }
        else if (isdigit((unsigned char)c))
        {
            while (fread(&c, sizeof(char), 1, file) && isalnum((unsigned char)c))
            {
                
            }
            ind = 0;
            too_long = false;
        }
        else if (ind > 0 || too_long)
        {
            if (!too_long)
            {
                word[ind] = '\0';
                words++;
                before = clock();
                bool misspelled = !check(word);
                after = clock();
                time_check += (double)(after - before) / CLOCKS_PER_SEC;

                if (misspelled)
                {
                    printf("%s\n", word);
                    misspelling++;
                }
            }
            ind = 0;
            too_long = false;
        }
    }

    if (ind > 0 && !too_long)
    {
        word[ind] = '\0';
        words++;
        before = clock();
        bool misspelled = !check(word);
        after = clock();
        time_check += (double)(after - before) / CLOCKS_PER_SEC;

        if (misspelled)
        {
            printf("%s\n", word);
            misspelling++;
        }
    }

    if (ferror(file))
    {
        fclose(file);
        printf("Error reading %s.\n", text);
        unload();
        return 1;
    }
    fclose(file);
    before = clock();
    unsigned int n = size();
    after = clock();
    time_size = (double)(after - before) / CLOCKS_PER_SEC;
    before = clock();
    bool unloaded = unload();
    after = clock();

    if (!unloaded)
    {
        printf("Could not unload %s.\n", dictionary);
        return 1;
    }
    time_unload = (double)(after - before) / CLOCKS_PER_SEC;
    printf("\nWORDS MISSPELLED:     %d\n", misspelling);
    printf("WORDS IN DICTIONARY:  %u\n", n);
    printf("WORDS IN TEXT:        %d\n", words);
    printf("TIME IN load:         %.6f\n", time_load);
    printf("TIME IN check:        %.6f\n", time_check);
    printf("TIME IN size:         %.6f\n", time_size);
    printf("TIME IN unload:       %.6f\n", time_unload);
    printf("TIME IN TOTAL:        %.6f\n\n", time_load + time_check + time_size + time_unload);
    return 0;
}
