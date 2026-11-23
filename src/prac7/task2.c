#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <unistd.h>

static volatile sig_atomic_t interrupted = 0;

static void onintr(int sig)
{
    signal(sig, onintr);
    interrupted = 1;
}

int main(int argc, char *argv[])
{
    int fd;
    int answer, rest;
    char c;
    ssize_t count;
    const char *path = argc > 1 ? argv[1] : "/etc/termcap";

    fd = open(path, O_RDONLY);
    if (fd == -1 && errno == ENOENT && argc == 1) {
        path = "/etc/services";
        printf("/etc/termcap отсутствует. Используется %s.\n", path);
        fd = open(path, O_RDONLY);
    }
    if (fd == -1) {
        perror(path);
        return 1;
    }
    if (signal(SIGINT, onintr) == SIG_ERR) {
        perror("signal");
        close(fd);
        return 1;
    }

    while (1) {
        if (interrupted) {
            interrupted = 0;
            printf("\nПродолжать? (y — да, n — выход, r — с начала): ");
            fflush(stdout);
            answer = getchar();
            rest = answer;
            while (rest != '\n' && rest != EOF) {
                rest = getchar();
            }
            if (answer == EOF && ferror(stdin) && errno == EINTR) {
                clearerr(stdin);
                continue;
            }
            if (answer == 'n' || answer == EOF) {
                break;
            }
            if (answer == 'r') {
                if (lseek(fd, 0L, 0) == -1) {
                    perror("lseek");
                    close(fd);
                    return 1;
                }
            } else if (answer != 'y') {
                interrupted = 1;
                continue;
            }
        }
        count = read(fd, &c, 1);
        if (count == 0) {
            break;
        }
        if (count == -1) {
            if (errno == EINTR) {
                continue;
            }
            perror("read");
            close(fd);
            return 1;
        }
        putchar(c);
        fflush(stdout);

        if (c == '\n' && !interrupted) {
            sleep(1);
        }
    }
    close(fd);
    return 0;
}
