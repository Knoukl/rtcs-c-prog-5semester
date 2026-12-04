#include <stdio.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void)
{
    int fd[2];
    char number;
    int status;

    if (socketpair(AF_UNIX, SOCK_STREAM, 0, fd) == -1) {
        perror("socketpair");
        return 1;
    }

    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        return 1;
    }
    if (pid == 0) {
        close(fd[0]);
        if (read(fd[1], &number, 1) != 1)
            return 1;
        printf("Потомок получил: %c\n", number);
        number++;
        if (write(fd[1], &number, 1) != 1)
            return 1;
        close(fd[1]);
        return 0;
    }

    close(fd[1]);
    puts("Родитель отправляет: 7");
    fflush(stdout);
    if (write(fd[0], "7", 1) != 1 || read(fd[0], &number, 1) != 1) {
        close(fd[0]);
        waitpid(pid, NULL, 0);
        fputs("Не удалось получить ответ.\n", stderr);
        return 1;
    }
    printf("Родитель получил ответ: %c\n", number);
    close(fd[0]);
    return waitpid(pid, &status, 0) == -1 ||
           !WIFEXITED(status) || WEXITSTATUS(status) != 0;
}
