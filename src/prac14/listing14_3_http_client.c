#include <stdlib.h>
#include <stdio.h>
#include <netinet/in.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <string.h>

void get_home_page (int socket_fd){
 char buffer[10000];
 ssize_t number_characters_read;

 strcpy(buffer, "GET / HTTP/1.0\r\n\r\n");
 if (write(socket_fd, buffer, strlen(buffer)) != (ssize_t)strlen(buffer)) {
  perror("write");
  exit(1);
 }

 while (1) {
  number_characters_read = read (socket_fd, buffer, 10000);
    if (number_characters_read == 0) return;
  if (number_characters_read < 0) { perror("read"); exit(1); }

 fwrite(buffer,sizeof(char),number_characters_read, stdout);
    }
}

int main (int argc, char* const argv[]){
 int socket_fd;
 struct sockaddr_in name = {0};
 struct hostent* hostinfo;

 if (argc != 2 && argc != 3) {
  fprintf(stderr, "Использование: %s хост [порт]\n", argv[0]);
  return 1;
 }
 socket_fd = socket (PF_INET, SOCK_STREAM, 0);
 if (socket_fd == -1) { perror("socket"); return 1; }

 name.sin_family = AF_INET;

hostinfo = gethostbyname (argv[1]);
if (hostinfo == NULL)return 1;
else name.sin_addr = *((struct in_addr *) hostinfo->h_addr);

name.sin_port = htons(argc == 3 ? atoi(argv[2]) : 80);

 if (connect (socket_fd, (struct sockaddr *)&name, sizeof (struct sockaddr_in)) == -1) {
    perror ("connect");
    return 1;
}

 get_home_page (socket_fd);
 close(socket_fd);
return 0;
}
