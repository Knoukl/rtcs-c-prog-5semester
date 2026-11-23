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

static int wait_child(pid_t pid)
{
    int status;
    while (waitpid(pid, &status, 0) == -1) {
        if (errno != EINTR) return 1;
    }
    return !WIFEXITED(status) || WEXITSTATUS(status) != 0;
}

int main(void)
{
    int fd[2], result;
    pid_t writer, reader;
    if (pipe(fd) == -1) { perror("pipe"); return 1; }
    writer = fork();
    if (writer == -1) { perror("fork"); close(fd[0]); close(fd[1]); return 1; }
    if (writer == 0) {
        if (dup2(fd[1], STDOUT_FILENO) == -1) { perror("dup2"); _exit(1); }
        close(fd[0]); close(fd[1]);
        execlp("who", "who", (char *)NULL);
        perror("who"); _exit(1);
    }
    reader = fork();
    if (reader == 0) {
        if (dup2(fd[0], STDIN_FILENO) == -1) { perror("dup2"); _exit(1); }
        close(fd[0]); close(fd[1]);
        execlp("wc", "wc", "-l", (char *)NULL);
        perror("wc"); _exit(1);
    }
    close(fd[0]); close(fd[1]);
    if (reader == -1) { perror("fork"); wait_child(writer); return 1; }
    result = wait_child(writer);
    return wait_child(reader) || result;
}
