#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

static int send_message(int fd, const char *text)
{
    size_t left = strlen(text) + 1;
    while (left > 0) {
        ssize_t n = write(fd, text, left);
        if (n == -1 && errno == EINTR) continue;
        if (n <= 0) return -1;
        text += n;
        left -= (size_t)n;
    }
    return 0;
}

static int receive_message(int fd, char *buffer, size_t size)
{
    size_t i = 0;
    while (i < size) {
        ssize_t n = read(fd, buffer + i, 1);
        if (n == -1 && errno == EINTR) continue;
        if (n == -1) return -1;
        if (n == 0) {
            if (i == 0) return 0;
            errno = EIO;
            return -1;
        }
        if (buffer[i++] == '\0') return 1;
    }
    errno = EMSGSIZE;
    return -1;
}

static int wait_child(pid_t pid)
{
    int status;
    while (waitpid(pid, &status, 0) == -1) {
        if (errno != EINTR) return 1;
    }
    return !WIFEXITED(status) || WEXITSTATUS(status) != 0;
}

static int input_line(char *buffer, size_t size)
{
    int c;
    size_t length;
    if (fgets(buffer, (int)size, stdin) == NULL) return 0;
    length = strlen(buffer);
    if (length > 0 && buffer[length - 1] == '\n') {
        buffer[length - 1] = '\0';
    } else if (length == size - 1) {
        while ((c = getchar()) != '\n' && c != EOF) {}
    }
    return 1;
}

int main(void)
{
    int fd[2], result;
    pid_t pid;
    char buffer[256];
    if (pipe(fd) == -1) { perror("pipe"); return 1; }
    pid = fork();
    if (pid == -1) { perror("fork"); close(fd[0]); close(fd[1]); return 1; }
    if (pid == 0) {
        close(fd[1]);
        result = receive_message(fd[0], buffer, sizeof(buffer));
        if (result == 1) printf("Дочерний процесс получил: %s\n", buffer);
        else if (result == -1) perror("read");
        close(fd[0]);
        return result != 1;
    }
    close(fd[0]);
    printf("Введите сообщение для дочернего процесса: "); fflush(stdout);
    if (!input_line(buffer, sizeof(buffer))) buffer[0] = '\0';
    printf("Родитель отправляет: %s\n", buffer); fflush(stdout);
    result = send_message(fd[1], buffer);
    if (result == -1) perror("write");
    close(fd[1]);
    return wait_child(pid) || result == -1;
}
