#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <unistd.h>

static volatile sig_atomic_t timed_out = 0;

static void onalarm(int sig)
{
    (void)sig;
    timed_out = 1;
}

int main(void)
{
    struct sigaction action = {0};
    char buffer[256];
    char *result;
    int saved_errno;

    action.sa_handler = onalarm;
    sigemptyset(&action.sa_mask);
    action.sa_flags = 0;
    if (sigaction(SIGALRM, &action, NULL) == -1) {
        perror("sigaction");
        return 1;
    }

    puts("Введите строку и нажмите Enter в течение 10 секунд:");
    fflush(stdout);
    alarm(10);
    errno = 0;
    result = fgets(buffer, sizeof(buffer), stdin);
    saved_errno = errno;
    alarm(0);

    if (result != NULL) {
        puts("Спасибо");
        puts("fgets вернула адрес буфера.");
    } else {
        puts("Нет ввода");
        printf("fgets вернула NULL; ferror = %d; feof = %d.\n",
               ferror(stdin), feof(stdin));
        if (timed_out && saved_errno == EINTR) {
            puts("Ввод прерван SIGALRM, errno = EINTR.");
        } else if (ferror(stdin)) {
            errno = saved_errno;
            perror("fgets");
            return 1;
        }
    }
    return 0;
}
