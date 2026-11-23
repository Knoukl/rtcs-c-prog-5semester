#include <stdio.h>
#include <unistd.h>
#include <string.h>
#define READ 0
#define WRITE 1
char *msg = "Hello from parent!";
int main()
{
    int fd[2], bytesRead;
    char buffer[128];
    pipe(fd);
    if (fork() == 0)
    {

        close(fd[READ]);
        write(fd[WRITE], msg, strlen(msg) + 1);
        close(fd[WRITE]);
    }
    else
    {

        close(fd[WRITE]);
        bytesRead = read(fd[READ], buffer, sizeof(buffer));
        if (bytesRead > 0)
            printf("Read %d bytes: \"%.*s\"\n", bytesRead, bytesRead, buffer);

        close(fd[READ]);
    }
    return 0;
}
