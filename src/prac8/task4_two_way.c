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
    int request[2], reply[2], result = 0, received;
    pid_t pid;
    char buffer[256], response[300];
    if (pipe(request) == -1) { perror("pipe"); return 1; }
    if (pipe(reply) == -1) { perror("pipe"); close(request[0]); close(request[1]); return 1; }
    pid = fork();
    if (pid == -1) {
        perror("fork"); close(request[0]); close(request[1]); close(reply[0]); close(reply[1]); return 1;
    }
    if (pid == 0) {
        close(request[1]); close(reply[0]);
        while ((received = receive_message(request[0], buffer, sizeof(buffer))) == 1) {
            printf("Дочерний процесс получил: %s\n", buffer); fflush(stdout);
            if (strcmp(buffer, "end") == 0) break;
            sprintf(response, "Получено символов: %lu", (unsigned long)strlen(buffer));
            if (send_message(reply[1], response) == -1) { perror("write"); result = 1; break; }
        }
        if (received == -1) { perror("read"); result = 1; }
        close(request[0]); close(reply[1]);
        return result;
    }
    close(request[0]); close(reply[1]);
    puts("Двусторонний обмен. Для выхода введите end.");
    while (1) {
        printf("Сообщение: "); fflush(stdout);
        if (!input_line(buffer, sizeof(buffer))) strcpy(buffer, "end");
        if (send_message(request[1], buffer) == -1) { perror("write"); result = 1; break; }
        if (strcmp(buffer, "end") == 0) break;
        if (receive_message(reply[0], response, sizeof(response)) != 1) {
            fputs("Нет ответа от дочернего процесса.\n", stderr); result = 1; break;
        }
        printf("Ответ родителю: %s\n", response);
    }
    close(request[1]); close(reply[0]);
    return wait_child(pid) || result;
}
