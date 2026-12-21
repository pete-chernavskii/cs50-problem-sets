#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

bool check_key(char *argv);
char *get_string(void);
char *encrypt(char *text,char *key);

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Error inccorect key\nKey must be 26-charachters ");
        return 1;
    }
    if (check_key(argv[1]) == true)
    {
        printf("plain text: ");
        char *plain_text = get_string();
        if (plain_text == NULL)
        {
            return 1;
        }
        char *cipher_text = encrypt(plain_text, argv[1]);
        printf("cypher text: %s\n", cipher_text);
        free(plain_text);
        return 0;
    }
    else 
    {
        printf("Invalid key! ");
        return 1;
    }
    
}

bool check_key(char *key)
{
    if (strlen(key) != 26)
    {
        return false;
    }
    int seen[26] = {0};
    for (int i = 0; i < 26; i++)
    {
        if (!isalpha((unsigned char)key[i]))
        {
            return false;
        }
        int index = toupper((unsigned char)key[i]) - 'A';
        if (seen[index] == 1)
        {
            return false;
        }
        seen[index] = 1;
    }
    return true;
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

char *encrypt(char *text, char *key)
{
    int len = strlen(text);
    for (int i = 0; i < len; i++)
    {
        if (isalpha((unsigned char)text[i]))
        {
            int index = toupper((unsigned char)text[i]) - 'A';
            char encr = toupper((unsigned char)key[index]);
            if (islower((unsigned char)text[i]))
            {
                encr = tolower((unsigned char)encr);
            }
            text[i] = encr;
        }
    }
    return text;
}