#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <ctype.h>

typedef struct counters
{
    // l is letter, S is sentenses, W is words
    int L; 
    int S;
    int W;
}counters;

char *text_input(void);
void rules(void);
counters count(char *text);
int calculate_grade(counters num);
void print_grade(int index);

int main (void)
{
    rules();
    char *input = text_input();
    if (input == NULL)
    {
        return 1;
    }
    counters res = count(input);
    int index = calculate_grade(res);
    print_grade(index);
    free(input);
}

char *text_input(void)
{
    int capacity = 1; 
    int len = 0;
    
    char *input = malloc(capacity * sizeof(char));
    if (input == NULL)
    {
        return NULL;
    }
    char c;
    while (scanf("%c", &c) == 1 && c != '\n')
    {
        if (len + 1 >= capacity)
        {
            capacity *=2;
            char *tmp = realloc(input,capacity *sizeof(char));
            if (tmp == NULL)
            {
                free(input);
                return NULL;
            }
            input = tmp;
            
        }
        input[len] = c;
        len++;
        input[len] = '\0';
    }
    return input;

}

counters count(char *text)
{
    counters cnt = {0,0,0};
    int len = strlen(text);
    for (int i = 0; i < len; i++)
    {
        if (isalpha((unsigned char) text[i]))
        {
            cnt.L++;
        }
        if ( text[i] == '.' || text[i] == '!' || text[i] == '?' )
        {
            cnt.S++;
        }
        if (!isspace((unsigned char) text[i]) && (i == 0 || isspace((unsigned char) text[i - 1])))
        {
            int has_letter = 0;

            for (int j = i; j < len && !isspace((unsigned char) text[j]); j++)
            {
                if (isalpha((unsigned char) text[j]))
                {
                    has_letter = 1;
                    break;
                }
            }
            if (has_letter)
            {
                cnt.W++;
            }
        }
    }
    return cnt;
}

int calculate_grade(counters num)
{
    if (num.W == 0)
    {
        return 0;
    }
    float L = (float) num.L / num.W *100;
    float S = (float) num.S / num.W *100;

    
    float index = 0.0588 * L - 0.296 * S - 15.8;
    return round(index);
}

void rules(void)
{
    printf("PLS we aware of the rules!\n\n");
    printf("Word is an any sequence of characters separated by whitespace, ");
    printf("all numbers in text are considered as 0 words and characters!\n\nPLS enter your text here: ");
}

void print_grade(int index)
{
    if (index >= 16)
    {
        printf("Your grade is 16+");
    }
    else if (index < 1)
    {
        printf("Your grade before Grade 1");
    }
    else 
    {
    printf("Your Grade is %d", index);
    }

}