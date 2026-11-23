#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

static pid_t workers[2];
static volatile sig_atomic_t interrupted = 0;

static void onintr(int sig)
{
    signal(sig, onintr);
    interrupted = sig;
    kill(workers[0], SIGSTOP);
    kill(workers[1], SIGSTOP);
}

int main(void)
{
    int i;
    char command[80];

    setvbuf(stdout, NULL, _IONBF, 0);
    signal(SIGINT, SIG_IGN);
    for (i = 0; i < 2; ++i)
    {
        workers[i] = fork();
        if (workers[i] == -1)
        {
            perror("fork");
            if (i == 1)
            {
                kill(workers[0], SIGKILL);
                waitpid(workers[0], NULL, 0);
            }
            return 1;
        }
        if (workers[i] == 0)
        {
            raise(SIGSTOP);
            while (1)
            {
                printf("Процесс %d работает, PID=%ld\n", i + 1,
                       (long)getpid());
                sleep(1);
            }
        }
    }
    for (i = 0; i < 2; ++i)
    {
        waitpid(workers[i], NULL, WUNTRACED);
    }
    if (signal(SIGINT, onintr) == SIG_ERR ||
        signal(SIGALRM, onintr) == SIG_ERR)
    {
        perror("signal");
        for (i = 0; i < 2; ++i)
        {
            kill(workers[i], SIGKILL);
            waitpid(workers[i], NULL, 0);
        }
        return 1;
    }

    puts("Команды: run — работа 5 секунд, help — справка, exit — выход.");
    while (1)
    {
        printf("shell> ");
        if (fgets(command, sizeof(command), stdin) == NULL)
        {
            if (ferror(stdin) && errno == EINTR)
            {
                clearerr(stdin);
                putchar('\n');
                continue;
            }
            break;
        }
        command[strcspn(command, "\n")] = '\0';
        if (strcmp(command, "exit") == 0)
        {
            break;
        }
        else if (strcmp(command, "help") == 0)
        {
            puts("run: продолжить процессы; Ctrl+C: остановить; exit: выход.");
        }
        else if (strcmp(command, "run") == 0)
        {
            interrupted = 0;
            kill(workers[0], SIGCONT);
            kill(workers[1], SIGCONT);
            alarm(5);
            while (!interrupted)
            {
                sleep(1);
            }
            alarm(0);
            puts(interrupted == SIGINT ? "Получен Ctrl+C." : "Квант истек.");
        }
        else
        {
            puts("Неизвестная команда. Введите help.");
        }
    }

    alarm(0);
    signal(SIGINT, SIG_IGN);
    signal(SIGALRM, SIG_IGN);
    for (i = 0; i < 2; ++i)
    {
        kill(workers[i], SIGKILL);
        while (waitpid(workers[i], NULL, 0) == -1 && errno == EINTR)
        {
        }
    }
    return 0;
}
