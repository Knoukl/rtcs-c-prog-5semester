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

    int listener = socket(AF_INET, SOCK_STREAM, 0);
    if (listener == -1) {
        perror("socket");
        return 1;
    }
    int reuse = 1;
    if (setsockopt(listener, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse)) == -1 ||
        bind(listener, (struct sockaddr *)&address, sizeof(address)) == -1 ||
        listen(listener, 1) == -1) {
        perror("Подготовка сервера");
        close(listener);
        return 1;
    }

    puts("Сервер ждёт на 127.0.0.1:14014");
    fflush(stdout);
    int client = accept(listener, NULL, NULL);
    close(listener);
    if (client == -1) {
        perror("accept");
        return 1;
    }

    char number;
    if (recv(client, &number, 1, 0) != 1) {
        close(client);
        fputs("Запрос не получен.\n", stderr);
        return 1;
    }
    printf("Сервер получил: %c\n", number);
    number++;
    int sent = send(client, &number, 1, MSG_NOSIGNAL) == 1;
    if (sent)
        printf("Сервер отправил: %c\n", number);
    else
        perror("send");
    close(client);
    return !sent;
}
