#include <stdio.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/wait.h>
#include <unistd.h>

struct message {
    long mtype;
    char mtext[200];
};

int main(void)
{
    int msqid, status;
    pid_t pid;
    struct message msg;
    size_t length;

    printf("Введите сообщение: ");
    fflush(stdout);
    if (fgets(msg.mtext, sizeof(msg.mtext), stdin) == NULL) return 1;
    length = strlen(msg.mtext);
    if (length > 0 && msg.mtext[length - 1] == '\n') msg.mtext[length - 1] = '\0';
    msqid = msgget(IPC_PRIVATE, IPC_CREAT | 0600);
    if (msqid == -1) { perror("msgget"); return 1; }
    pid = fork();
    if (pid == -1) {
        perror("fork");
        msgctl(msqid, IPC_RMID, NULL);
        return 1;
    }
    if (pid == 0) {
        if (msgrcv(msqid, &msg, sizeof(msg.mtext), 1, 0) == -1) {
            perror("msgrcv"); return 1;
        }
        printf("Дочерний процесс получил: %s\n", msg.mtext);
        length = strlen(msg.mtext);
        msg.mtype = 2;
        sprintf(msg.mtext, "Длина сообщения: %lu байт", (unsigned long)length);
        if (msgsnd(msqid, &msg, strlen(msg.mtext) + 1, 0) == -1) {
            perror("msgsnd"); return 1;
        }
        return 0;
    }
    msg.mtype = 1;
    if (msgsnd(msqid, &msg, strlen(msg.mtext) + 1, 0) == -1) {
        perror("msgsnd");
        msgctl(msqid, IPC_RMID, NULL);
        waitpid(pid, NULL, 0);
        return 1;
    }
    if (waitpid(pid, &status, 0) == -1) {
        perror("waitpid");
        msgctl(msqid, IPC_RMID, NULL);
        return 1;
    }
    if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) {
        msgctl(msqid, IPC_RMID, NULL);
        return 1;
    }
    if (msgrcv(msqid, &msg, sizeof(msg.mtext), 2, 0) == -1) {
        perror("msgrcv");
        msgctl(msqid, IPC_RMID, NULL);
        return 1;
    }
    printf("Родитель получил ответ: %s\n", msg.mtext);
    msgctl(msqid, IPC_RMID, NULL);
    return 0;
}
