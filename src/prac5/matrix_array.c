#include <stdio.h>
#include <stdlib.h>

void one_buffer_array(int ***arr, const int len_line, const int len_col);

int main()
{
    const int n = 10, len_line = n, len_col = n;
    int **data;

    one_buffer_array(&data, len_line, len_col);

    for (int i = 0; i < len_line; i++)
    {
        printf("\n");
        for (int j = 0; j < len_col; j++)
        {
            printf("%p\t", (void *)&data[i][j]);
        }
    }
    printf("\n");
    free(data);
    return 0;
}

void one_buffer_array(int ***arr, const int len_line, const int len_col)
{
    *arr = malloc(len_line * len_col * sizeof(int) + len_line * sizeof(int *));
    if (*arr != NULL)
    {
        int *ptr = (int *)(*arr + len_line);
        for (int i = 0; i < len_line; i++)
        {
            (*arr)[i] = ptr + len_col * i;
        }
    }
}
