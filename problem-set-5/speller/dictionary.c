
#include <stdio.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include "dictionary.h"

#define N 26

typedef struct node
{
    char word[LENGTH + 1];
    struct node *next;
} node;
node *table[N];
unsigned int word_count = 0;

bool check(const char *word)
{
    unsigned int ind = hash(word);

    if (ind >= N)
    {
        return false;
    }
    node *cursor = table[ind];
    char lowercase[LENGTH + 1];
    int i = 0;

    while (word[i] != '\0' && i < LENGTH)
    {
        lowercase[i] = tolower((unsigned char) word[i]);
        i++;
    }

    if (word[i] != '\0')
    {
        return false;
    }
    lowercase[i] = '\0';
    
    while (cursor != NULL)
    {
        if (strcmp(cursor->word, lowercase) == 0)
        {
            return true;
        }
        cursor = cursor->next;
    }
    return false;
}

unsigned int hash(const char *word)
{
    return tolower((unsigned char) word[0]) - 'a';
}

bool load(const char *dictionary)
{
    FILE *file = fopen(dictionary, "r");

    if (file == NULL)
    {
        return false;
    }
    char word[LENGTH + 1];

    while (fscanf(file, "%45s", word) == 1)
    {
        node *new_node = malloc(sizeof(node));

        if (new_node == NULL)
        {
            fclose(file);
            unload();
            return false;
        }
        strcpy(new_node->word, word);
        unsigned int ind = hash(word);
        new_node->next = table[ind];
        table[ind] = new_node;
        word_count++;
    }
    fclose(file);
    return true;
}

unsigned int size(void)
{
    return word_count;
}

bool unload(void)
{
    for (int i = 0; i < N; i++)
    {
        node *cursor = table[i];
        
        while (cursor != NULL)
        {
            node *tmp = cursor;
            cursor = cursor->next;
            free(tmp);
        }
        table[i] = NULL;
    }
    word_count = 0;
    return true;
}
