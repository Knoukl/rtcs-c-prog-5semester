#include <stdio.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/wait.h>
#include <unistd.h>

struct calculation {
    double a;
    double b;
    double sum;
};

int main(void)
{
    int shmid, status;
    pid_t pid;
    double a, b;
    struct calculation *data;

    printf("Введите два числа через пробел: ");
    fflush(stdout);
    if (scanf("%lf %lf", &a, &b) != 2) {
        fputs("Нужно ввести два числа.\n", stderr);
        return 1;
    }
    shmid = shmget(IPC_PRIVATE, sizeof(struct calculation), IPC_CREAT | 0600);
    if (shmid == -1) { perror("shmget"); return 1; }
    data = shmat(shmid, NULL, 0);
    if (data == (void *)-1) {
        perror("shmat");
        shmctl(shmid, IPC_RMID, NULL);
        return 1;
    }
    data->a = a;
    data->b = b;
    data->sum = 0;
    pid = fork();
    if (pid == -1) {
        perror("fork");
        shmdt(data);
        shmctl(shmid, IPC_RMID, NULL);
        return 1;
    }
    if (pid == 0) {
        data->sum = data->a + data->b;
        printf("Дочерний процесс: %g + %g = %g\n", data->a, data->b, data->sum);
        shmdt(data);
        return 0;
    }
    if (waitpid(pid, &status, 0) == -1) {
        perror("waitpid");
        shmdt(data);
        shmctl(shmid, IPC_RMID, NULL);
        return 1;
    }
    if (WIFEXITED(status) && WEXITSTATUS(status) == 0)
        printf("Родитель прочитал из общей памяти: %g\n", data->sum);
    shmdt(data);
    shmctl(shmid, IPC_RMID, NULL);
    return !WIFEXITED(status) || WEXITSTATUS(status) != 0;
}
