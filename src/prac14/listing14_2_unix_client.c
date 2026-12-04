#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/un.h>

#define SOCK_PATH "echo_socket"

    int main(void)
    {
        int s;
        ssize_t t;
        socklen_t len;
        struct sockaddr_un remote = {0};
        char str[100];

        if ((s = socket(AF_UNIX, SOCK_STREAM, 0)) == -1) {
            perror("socket");
            exit(1);
        }

        printf("Trying to connect...\n");

        remote.sun_family = AF_UNIX;
        strcpy(remote.sun_path, SOCK_PATH);
        len = sizeof(remote);
        if (connect(s, (struct sockaddr *)&remote, len) == -1) {
            perror("connect");
            exit(1);
        }

        printf("Connected.\n");

        while (printf("> "), fflush(stdout), fgets(str, sizeof(str), stdin) != NULL) {
            if (send(s, str, strlen(str), MSG_NOSIGNAL) != (ssize_t)strlen(str)) {
                perror("send");
                exit(1);
            }

            if ((t=recv(s, str, sizeof(str) - 1, 0)) > 0) {
                str[t] = '\0';
                printf("echo> %s", str);
            } else {
                if (t < 0) perror("recv");
                else printf("Server closed connection\n");
                exit(1);
            }
        }

        close(s);

        return 0;
    }
