#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <sys/wait.h>
#include <unistd.h>

#define SHM_KEY 0x12345
#define SEM_KEY 0x54321

struct shmseg {
   int cntr;
   int write_complete;
   int read_complete;
};
void shared_memory_cntr_increment(int, struct shmseg*, int);
void remove_semaphore();

int main(int argc, char *argv[]) {
   int shmid;
   struct shmseg *shmp;
   int total_count;
   int semid, status;
   struct sembuf sem_init = {0, 1, 0};
   pid_t pid;
   if (argc != 2)
   total_count = 10000;
   else {
      total_count = atoi(argv[1]);
      if (total_count < 10000)
      total_count = 10000;
   }
   printf("Total Count is %d\n", total_count);
   shmid = shmget(SHM_KEY, sizeof(struct shmseg), 0644|IPC_CREAT|IPC_EXCL);

   if (shmid == -1) {
      perror("Shared memory");
      return 1;
   }

   shmp = shmat(shmid, NULL, 0);

   if (shmp == (void *) -1) {
      perror("Доступ к разделяемой памяти: ");
      return 1;
   }
   shmp->cntr = 0;
   shmp->write_complete = 0;
   shmp->read_complete = 0;
   semid = semget(SEM_KEY, 1, IPC_CREAT | IPC_EXCL | 0666);
   if (semid == -1) {
      perror("semget");
      shmdt(shmp);
      shmctl(shmid, IPC_RMID, 0);
      return 1;
   }
   if (semop(semid, &sem_init, 1) == -1) {
      perror("semop");
      semctl(semid, 0, IPC_RMID);
      shmdt(shmp);
      shmctl(shmid, IPC_RMID, 0);
      return 1;
   }
   fflush(stdout);
   pid = fork();

   if (pid > 0) {
      shared_memory_cntr_increment(pid, shmp, total_count);
   } else if (pid == 0) {
      shared_memory_cntr_increment(pid, shmp, total_count);
      shmdt(shmp);
      return 0;
   } else {
      perror("Fork Failure\n");
      return 1;
   }
   if (waitpid(pid, &status, 0) == -1 || !WIFEXITED(status) || WEXITSTATUS(status) != 0) {
      remove_semaphore();
      shmdt(shmp);
      shmctl(shmid, IPC_RMID, 0);
      return 1;
   }
   shmp->write_complete = 1;
   while (shmp->read_complete != 1)
   sleep(1);

   if (shmdt(shmp) == -1) {
      perror("shmdt");
      return 1;
   }

   if (shmctl(shmid, IPC_RMID, 0) == -1) {
      perror("shmctl");
      return 1;
   }
   printf("Пишущий процесс: завершено\n");
   remove_semaphore();
   return 0;
}

void shared_memory_cntr_increment(int pid, struct shmseg *shmp, int total_count) {
   int cntr;
   int numtimes;
   int sleep_time;
   int semid;
   struct sembuf sem_buf;
   int retval;
   semid = semget(SEM_KEY, 1, 0);
   if (semid == -1) {
      perror("semget");
      exit(1);
   }
   sem_buf.sem_num = 0;
   sem_buf.sem_op = -1;
   sem_buf.sem_flg = SEM_UNDO;
   retval = semop(semid, &sem_buf, 1);

   if (retval == -1) {
      perror("Семафор закрыт!: ");
      return;
   }
   cntr = shmp->cntr;
   if (pid == 0)
   printf("WRITE_SHM: CHILD: Now writing\n");
   else if (pid > 0)
   printf("WRITE_SHM: PARENT: Now writing\n");

   for (numtimes = 0; numtimes < total_count; numtimes++) {
      cntr += 1;
      shmp->cntr = cntr;

      sleep_time = cntr % 1000;
      if (sleep_time == 0)
      sleep(1);
   }
   sem_buf.sem_op = 1;
   retval = semop(semid, &sem_buf, 1);

   if (retval == -1) {
      perror("Семафор закрыт!\n");
      return;
   }

   if (pid == 0)
      printf("WRITE_SHM: CHILD: Запись выполнена\n");
      else if (pid > 0)
     printf("WRITE_SHM: PARENT: Запись выполнена\n");
      return;
}

void remove_semaphore() {
   int semid;
   int retval;
   semid = semget(SEM_KEY, 1, 0);
      if (semid < 0) {
         perror("Удаление семафора: Семафор GET: ");
         return;
      }
   retval = semctl(semid, 0, IPC_RMID);
   if (retval == -1) {
      perror("Удаление семафора: Семафор CTL: ");
      return;
   }
   return;
}
