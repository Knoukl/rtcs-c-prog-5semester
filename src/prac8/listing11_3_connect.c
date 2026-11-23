#include <stdio.h>
#include <unistd.h>
#define READ 0
#define WRITE 1

int main(int argc, char *argv[]) {
      int fd[2];
      if (argc != 3) {
          fprintf(stderr, "Использование: %s команда1 команда2\n", argv[0]);
          return 1;
      }
      pipe(fd);
   if (fork()!=0) {
        close(fd[READ]);

        dup2(fd[WRITE],1);

         close(fd[WRITE]);

         execlp(argv[1],argv[1],(char *)NULL);

         perror("connect");

     } else{

       close(fd[WRITE]);

       dup2(fd[READ],0);

       close(fd[READ]);

       execlp(argv[2],argv[2],(char *)NULL);

        perror ("соnnect");

}
return 0;
}
