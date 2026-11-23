#include <stdio.h>
#include <stdlib.h>

int main()
{
    int n = 10;
    char *ptr = (char *)malloc(n * sizeof(char));
    for (int i = 0; i < n; i++)
    {
        printf("%p\n", (void *)&ptr[i]);
    }
    free(ptr);
    return 0;
}
