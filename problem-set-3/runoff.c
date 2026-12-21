#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>
#define MAX_VOTERS 100
#define MAX_CANDIDATES 9

typedef struct
{
    char *name;
    int votes;
    bool eliminated;
} candidate;

int preferences[MAX_VOTERS][MAX_CANDIDATES];
candidate candidates[MAX_CANDIDATES];
int voter_count;
int candidate_count;
bool vote(int voter, int rank, char *name);
void tabulate(void);
bool print_winner(void);
int find_min(void);
bool is_tie(int min);
void eliminate(int min);

int main(int argc, char *argv[])
{
    if (argc < 3 || argc > MAX_CANDIDATES + 1)
    {
        printf("Incorect input \n");
        return 1;
    }
    candidate_count = argc - 1;

    for (int i = 0; i < candidate_count; i++)
    {
        candidates[i].name = argv[i + 1];
        candidates[i].votes = 0;
        candidates[i].eliminated = false;
    }
    printf("Number of voters: ");

    if (scanf("%d", &voter_count) != 1 || voter_count < 1 || voter_count > MAX_VOTERS)
    {
        printf("Invalid number of voters \n");
        return 1;
    }
    int c;
    while ((c = getchar()) != '\n' && c != EOF);

    for (int i = 0; i < voter_count; i++)
    {
        printf("Voter %d:\n", i + 1);

        for (int j = 0; j < candidate_count; j++)
        {
            char name[100];
            printf("Rank %d: ", j + 1);

            if (fgets(name, sizeof(name), stdin) == NULL)
            {
                printf("Input error \n");
                return 1;
            }
            name[strcspn(name, "\n")] = '\0';

            if (!vote(i, j, name))
            {
                printf("Invalid vote\n");
                j--;
            }
        }
        printf("\n");
    }

    while (true)
    {
        tabulate();

        if (print_winner())
        {
            break;
        }
        int min = find_min();

        if (is_tie(min))
        {
            printf("ITS A TIE !!!! \n");
            for (int i = 0; i < candidate_count; i++)
            {
                if (!candidates[i].eliminated)
                {
                    printf("%s\n", candidates[i].name);
                }
            }
            break;
        }
        eliminate(min);
    }
    return 0;
}

bool vote(int voter, int rank, char *name)
{
    for (int i = 0; i < candidate_count; i++)
    {
        int j = 0;
        while (name[j] != '\0' && candidates[i].name[j] != '\0' &&
               tolower((unsigned char) name[j]) == tolower((unsigned char) candidates[i].name[j]))
        {
            j++;
        }

        if (name[j] == '\0' && candidates[i].name[j] == '\0')
        {
            for (int j = 0; j < rank; j++)
            {
                if (preferences[voter][j] == i)
                {
                    return false;
                }
            }
            preferences[voter][rank] = i;
            return true;
        }
    }
    return false;
}

void tabulate(void)
{
    for (int i = 0; i < candidate_count; i++)
    {
        candidates[i].votes = 0;
    }
    for (int i = 0; i < voter_count; i++)
    {
        for (int j = 0; j < candidate_count; j++)
        {
            int index = preferences[i][j];

            if (!candidates[index].eliminated)
            {
                candidates[index].votes++;
                break;
            }
        }
    }
}

bool print_winner(void)
{
    for (int i = 0; i < candidate_count; i++)
    {
        if (!candidates[i].eliminated &&
            candidates[i].votes > voter_count / 2)
        {
            printf("Winner: %s\n", candidates[i].name);
            return true;
        }
    }
    return false;
}

int find_min(void)
{
    int min = voter_count;

    for (int i = 0; i < candidate_count; i++)
    {
        if (!candidates[i].eliminated &&
            candidates[i].votes < min)
        {
            min = candidates[i].votes;
        }
    }
    return min;
}

bool is_tie(int min)
{
    for (int i = 0; i < candidate_count; i++)
    {
        if (!candidates[i].eliminated &&
            candidates[i].votes != min)
        {
            return false;
        }
    }
    return true;
}

void eliminate(int min)
{
    for (int i = 0; i < candidate_count; i++)
    {
        if (!candidates[i].eliminated &&
            candidates[i].votes == min)
        {
            candidates[i].eliminated = true;
        }
    }
}
