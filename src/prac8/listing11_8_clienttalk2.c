#include <stdio.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

#define FIFO_FILE "/tmp/fifo_twoway"
int main() {
   int fd;
   int end_process;
   int stringlen;
   int read_bytes;
   char readbuf[80];
   char end_str[5];
   printf("FIFO_CLIENT: Send messages, infinitely, to end enter \"end\"\n");
   strcpy(end_str, "end");

   while (1) {
      printf("Enter string: ");
      if (fgets(readbuf, sizeof(readbuf), stdin) == NULL)
         strcpy(readbuf, "end\n");
      stringlen = strlen(readbuf);
      if (stringlen > 0 && readbuf[stringlen - 1] == '\n')
         readbuf[stringlen - 1] = '\0';
      end_process = strcmp(readbuf, end_str);
      fd = open(FIFO_FILE, O_WRONLY);
      if (fd == -1) { perror("open"); return 1; }

      if (end_process != 0) {
         write(fd, readbuf, strlen(readbuf) + 1);
         close(fd);
         printf("FIFOCLIENT: Sent string: \"%s\" and string length is %d\n", readbuf, (int)strlen(readbuf));
         fd = open(FIFO_FILE, O_RDONLY);
         if (fd == -1) { perror("open"); return 1; }
         read_bytes = read(fd, readbuf, sizeof(readbuf) - 1);
         close(fd);
         if (read_bytes <= 0) return 1;
         readbuf[read_bytes] = '\0';
         printf("FIFOCLIENT: Received string: \"%s\" and length is %d\n", readbuf, (int)strlen(readbuf));
      } else {
         write(fd, readbuf, strlen(readbuf) + 1);
         printf("FIFOCLIENT: Sent string: \"%s\" and string length is %d\n", readbuf, (int)strlen(readbuf));
         close(fd);
         break;
      }
   }
   return 0;
}
