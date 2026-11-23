#include <signal.h>
#include <stdio.h>
#include <unistd.h>

static volatile sig_atomic_t alarm_received = 0;
static volatile sig_atomic_t interrupt_received = 0;

static void onalarm(int sig)
{
    (void)sig;
    alarm_received = 1;
}

static void onintr(int sig)
{
    signal(sig, onintr);
    interrupt_received = 1;
}

unsigned int sleep(unsigned int n)
{
    unsigned int previous_alarm;
    void (*previous_handler)(int);

    if (n == 0) {
        return 0;
    }
    previous_handler = signal(SIGALRM, onalarm);
    if (previous_handler == SIG_ERR) {
        return n;
    }
    alarm_received = 0;
    previous_alarm = alarm(n);
    while (!alarm_received) {
        pause();

    }
    alarm(0);
    signal(SIGALRM, previous_handler);
    if (previous_alarm > n) {
        alarm(previous_alarm - n);
    } else if (previous_alarm != 0) {

        raise(SIGALRM);
    }
    return 0;
}

int main(void)
{
    if (signal(SIGINT, onintr) == SIG_ERR) {
        perror("signal");
        return 1;
    }
    puts("Ожидание 5 секунд. Ctrl+C не должен завершить ожидание.");
    fflush(stdout);
    if (sleep(5) != 0) {
        fputs("Не удалось установить обработчик SIGALRM.\n", stderr);
        return 1;
    }
    if (interrupt_received) {
        puts("SIGINT был получен; ожидание продолжилось до SIGALRM.");
    }
    puts("Ожидание завершено.");
    return 0;
}
