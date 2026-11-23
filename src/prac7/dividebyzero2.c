#include <signal.h>
#include <stdio.h>
#include <unistd.h>

static void handler_dividebyzero(int signum)
{
    static const char message[] =
        "Received SIGFPE, Divide by Zero Exception\n";

    if (signum == SIGFPE)
    {

        (void)write(STDOUT_FILENO, message, sizeof(message) - 1);
        _exit(0);
    }
}

int main(void)
{
    int result;
    int v1 = 121;
    volatile int v2 = 0;
    void (*sigHandlerReturn)(int);

    sigHandlerReturn = signal(SIGFPE, handler_dividebyzero);
    if (sigHandlerReturn == SIG_ERR)
    {
        perror("Signal Error");
        return 1;
    }

    result = v1 / v2;
    printf("Result of Divide by Zero is %d\n", result);
    return 0;
}
