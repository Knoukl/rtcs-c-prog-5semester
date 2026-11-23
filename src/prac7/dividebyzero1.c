#include <stdio.h>

int main(void)
{
    int result;
    int v1 = 121;
    volatile int v2 = 0;

    puts("Hello World");
    fflush(stdout);
    result = v1 / v2;
    printf("Result of Divide by Zero is %d\n", result);
    return 0;
}
