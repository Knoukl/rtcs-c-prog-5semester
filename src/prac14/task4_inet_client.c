#include <netinet/in.h>
#include <stdio.h>
#include <sys/socket.h>
#include <unistd.h>

int main(void)
{
    struct sockaddr_in address = {0};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    address.sin_port = htons(14014);

    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd == -1) {
        perror("socket");
        return 1;
    }
    if (connect(fd, (struct sockaddr *)&address, sizeof(address)) == -1) {
        perror("connect");
        close(fd);
        return 1;
    }

    puts("Клиент отправляет: 7");
    char answer;
    if (send(fd, "7", 1, MSG_NOSIGNAL) != 1 ||
        recv(fd, &answer, 1, 0) != 1) {
        close(fd);
        fputs("Не удалось получить ответ.\n", stderr);
        return 1;
    }
    printf("Клиент получил ответ: %c\n", answer);
    close(fd);
    return 0;
}
