#include <stdio.h>

int upper(char *str, char c);

int main()
{
    char str[] = "hello world, hello C\0";
    const unsigned char symbol = 'l';
    int (*func_ptr)(char *, char);
    func_ptr = upper;
    int result = func_ptr(str, symbol);
    printf("%s\n", str);
    printf("%d\n", result);
    return 0;
}

int upper(char *str, char c)
{
    const unsigned char upper_symbol = c - 32;

    int finished = 0;
    char *ptr = str;
    int count = 0;
    while (!finished)
    {
        if (*ptr == '\0')
        {
            finished = 1;
        }
        else if (*ptr == c)
        {
            *ptr = upper_symbol;
            count++;
        }
        ptr++;
    }
    return count;
}