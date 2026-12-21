#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

typedef struct candidate
{
    char *name;
    int votes;
} candidate; 

char *get_string(void);
int compare_ignore_case(const char *a, const char *b);

int main(int argc, char *argv[])
{
    if (argc > 10 || argc < 2) 
    {
        printf("Number of candidates must be between 1 and 9 \n");
        return 1;
    }
    int candidate_count = argc - 1;
    candidate candidates[argc];

    for (int i = 0; i < candidate_count; i++)
    {
        candidates[i].name = argv[i+1];
        candidates[i].votes = 0;
    }
    int voter_count;
    printf("Number of voters: ");

    if (scanf("%d", &voter_count) != 1 || voter_count < 0)
    {
        printf("Invalid number of voters.\n");
        return 1;
    }
    int c;
    while ((c = getchar()) != '\n' && c != EOF);

    for (int i = 0; i < voter_count; i++)
    {
        printf("Vote: ");
        char *vote = get_string();

        if (vote == NULL)
        {
            printf("Failed to read vote.\n");
            continue;
        }
        int valid_vote = 0;

        for (int j = 0; j < candidate_count; j++)
        {
            if (compare_ignore_case(vote, candidates[j].name))
            {
                candidates[j].votes++;
                valid_vote = 1;
                break;
            }
        }

        if (!valid_vote)
        {
            printf("Invalid vote.\n");
        }
        free(vote);
    }
    int max_votes = 0;

    for (int i = 0; i < candidate_count; i++)
    {
        if (candidates[i].votes > max_votes)
        {
            max_votes = candidates[i].votes;
        }
    }

    for (int i = 0; i < candidate_count; i++)
    {
        if (candidates[i].votes == max_votes)
        {
            printf("%s\n", candidates[i].name);
        }
    }
    return 0;
}

int compare_ignore_case(const char *a, const char *b)
{
    while (*a && *b)
    {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b))
        {
            return 0;
        }
        a++;
        b++;
    }

    return *a == '\0' && *b == '\0';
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