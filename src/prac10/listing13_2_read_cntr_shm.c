#include <stdio.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <unistd.h>

#define SHM_KEY 0x12345
struct shmseg {
   int cntr;
   int write_complete;
   int read_complete;
};

int main(void) {
   int shmid;
   struct shmseg *shmp;
   shmid = shmget(SHM_KEY, sizeof(struct shmseg), 0644);

   if (shmid == -1) {
      perror("Разделяемая память ");
      return 1;
   }

   shmp = shmat(shmid, NULL, 0);

   if (shmp == (void *) -1) {
      perror("Доступ к разделяемой памяти");
      return 1;
   }

   while (shmp->write_complete != 1) {
      if (shmp->cntr == -1) {
         perror("read");
         return 1;
      }
      sleep(3);
   }
   printf("Читающий процесс: Разделяемая память: счетчик = %d\n", shmp->cntr);
   printf("Читающий процесс: Чтение завершено, Доступ к разделяемой памяти\n");
   shmp->read_complete = 1;

   if (shmdt(shmp) == -1) {
      perror("shmdt");
      return 1;
   }
   printf("Читающий процесс: завершено\n");
   return 0;
}
