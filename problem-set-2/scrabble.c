#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

typedef struct scores
{
    int sum1;
    int sum2;
} scores;

void win(char *word, int number, int winner_score, int loser_score);
void tie(void);
void print(char *word, int number);
void introduction(int number);
char *get_string(void);
scores result(char *word, char *word2);

const  int points[26] = 
    {
    1, 3, 3, 2, 1, 4, 2, 4, 1, 8,
    5, 1, 3, 1, 1, 3, 10, 1, 1, 1,
    1, 4, 4, 8, 4, 10
    };

int main (void)
{
   
    char *pl1; 
    char *pl2;
    introduction(1);
    pl1 = get_string();
    
    if(pl1 == NULL)
    {
        printf("Invalid input! Please enter letters only.\n");
        return 1;
    }

    print(pl1,1);
    introduction(2);
    pl2 = get_string();

    if(pl2 == NULL)
    {
        printf("Invalid input! Please enter letters only.\n");
        return 1;
    }
    
    print(pl2,2);
    scores final = result(pl1,pl2);
    if (final.sum1 > final.sum2)
    {
        win(pl1,1,final.sum1,final.sum2);
    }
    else if ( final.sum1 < final.sum2)
    {
        win(pl2,2,final.sum2,final.sum1);
    }
    else
    {
        tie();
    }
    free(pl1);
    free(pl2);
    return 0;

}
 
char *get_string(void)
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
    if (!isalpha((unsigned char)c))
    {
        free(input);
        return NULL;
    }
    if(len +1 >= capacity){
        capacity *=2;
        char *tmp =realloc(input,capacity*sizeof(char));
        if(tmp == NULL)
        {
            free(input);
            return(NULL);
        }
        input = tmp;
    }
    input[len] = c;
    len++;
  }
  input[len] = '\0';
  return input;
}

scores result(char *word1, char* word2)
{
   scores s;
   s.sum1 = 0;
   int len1 = strlen(word1);
   s.sum2 = 0;
   int len2 = strlen(word2);
    for (int i = 0; i < len1; i++)
    {
        s.sum1 += points[toupper(word1[i]) - 'A'];
    }
    for (int i = 0; i < len2; i++)
    {
       s.sum2 += points[toupper(word2[i]) - 'A'];
    }
    return s;
}

void print(char *word, int number)
{
    printf("Player %i your word is - %s\n", number,word);
}
void introduction(int number)
{
    printf("Player %d pls write your word - ", number);
}

void win(char *word, int number, int winner_score, int loser_score)
{
    printf("The player %d win!\nWith the word - %s\nWinner's score: %d\nLoser's score: %d\n", number,word,winner_score,loser_score);
}

void tie(void)
{
    printf("Lets call it a tie!");
}