#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

int get_key(void);
char *get_string(void);
char *get_crypted(char *str, int key);

int main(void)
{
    int key = get_key();

     if (key == -1)
    {
        return 1;
    }
    printf("plain text: ");
    char *str = get_string();

    if (str == NULL)
    {
        return 1;
    }
    char *cryp = get_crypted(str, key);
    printf("cipher text: %s", cryp);
    free(str);
    return 0;
}

int get_key(void)
{
    printf("Enter Caesar's key: ");
    char input[100];

    if (fgets(input, sizeof(input), stdin) == NULL)
    {
        return -1;
    }

    for (int i = 0; input[i] != '\0' && input[i] != '\n'; i++)
    {
        if (!isdigit((unsigned char)input[i]))
        {
            printf("Invalid key!\n");
            return -1;
        }
    }
    int key = atoi(input);
    key = key % 26;
    return key;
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
char *get_crypted(char *str, int key)
{
    int len = strlen(str);
    
    for (int i = 0; i < len; i++)
    {
        if (str[i] >= 65 && str[i] <= 90)
        {
            char tmp = str[i] - 'A' + key;
            tmp = tmp % 26 + 'A';
            str[i] = toupper(tmp);
        } 
        else if (str[i] >= 97 && str[i] <= 122)
        {
            char tmp = str[i] - 'a' + key;
            tmp = tmp % 26 + 'a';
            str[i] = tolower(tmp);
        } 
    }
    return str;
}