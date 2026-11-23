#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/wait.h>
#include <unistd.h>
int main(int argc, char *argv[])
{
    int shmid, i, status;
    int count = 1000000;
    volatile int *counter;
    pid_t pid;
    if (argc > 1) count = atoi(argv[1]);
    if (count < 1 || count > 100000000) {
        fputs("Число повторений должно быть от 1 до 100000000.\n", stderr);
        return 1;
    }
    shmid = shmget(IPC_PRIVATE, sizeof(int), IPC_CREAT | 0600);
    if (shmid == -1) { perror("shmget"); return 1; }
    counter = shmat(shmid, NULL, 0);
    if (counter == (void *)-1) {
        perror("shmat"); shmctl(shmid, IPC_RMID, NULL); return 1;
    }
    *counter = 0;
    pid = fork();
    if (pid == -1) {
        perror("fork");
        shmdt((const void *)counter);
        shmctl(shmid, IPC_RMID, NULL);
        return 1;
    }
    for (i = 0; i < count; ++i) {
        int value = *counter;
        value += 1;
        *counter = value;
    }
    if (pid == 0) {
        shmdt((const void *)counter);
        return 0;
    }
    if (waitpid(pid, &status, 0) == -1 || !WIFEXITED(status) || WEXITSTATUS(status) != 0) {
        shmdt((const void *)counter);
        shmctl(shmid, IPC_RMID, NULL);
        return 1;
    }
    puts("Без семафора");
    printf("Каждый процесс увеличивает счетчик %d раз.\n", count);
    printf("Ожидаемый результат: %d\n", 2 * count);
    printf("Фактический результат: %d\n", *counter);
    printf("Потерянных увеличений: %d\n", 2 * count - *counter);
    shmdt((const void *)counter);
    shmctl(shmid, IPC_RMID, NULL);
    return 0;
}
