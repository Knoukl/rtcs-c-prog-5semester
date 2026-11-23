#include <stdio.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

#define FIFO_FILE "/tmp/fifo_twoway"
void reverse_string(char *);
int main() {
   int fd;
   char readbuf[80];
   char end[10];
   int to_end;
   int read_bytes;

   mkfifo(FIFO_FILE, 0640);
   strcpy(end, "end");
   while(1) {
      fd = open(FIFO_FILE, O_RDONLY);
      if (fd == -1) { perror("open"); return 1; }
      read_bytes = read(fd, readbuf, sizeof(readbuf) - 1);
      close(fd);
      if (read_bytes <= 0) return 1;
      readbuf[read_bytes] = '\0';
      printf("FIFOSERVER: Received string: \"%s\" and length is %d\n", readbuf, (int)strlen(readbuf));
      to_end = strcmp(readbuf, end);

      if (to_end == 0) {
         break;
      }
      reverse_string(readbuf);
      printf("FIFOSERVER: Sending Reversed String: \"%s\" and length is %d\n", readbuf, (int) strlen(readbuf));
      fd = open(FIFO_FILE, O_WRONLY);
      if (fd == -1) { perror("open"); return 1; }
      write(fd, readbuf, strlen(readbuf) + 1);
      close(fd);
   }
   return 0;
}

void reverse_string(char *str) {
   int last, first;
   char temp;
   last = strlen(str) - 1;
   first = 0;

   while (first < last) {
      temp = str[first];
      str[first] = str[last];
      str[last] = temp;
      first++;
      last--;
   }
   return;
}
