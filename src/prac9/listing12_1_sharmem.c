#include <stdio.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <unistd.h>

int main(void)
{
    const char *shm_name = "/my_shared_memory";
    const int SIZE = 4096;
    int shm_fd = shm_open(shm_name, O_CREAT | O_EXCL | O_RDWR, 0666);
    char *shared_mem;
    pid_t pid;

    if (shm_fd == -1) {
        perror("shm_open");
        return 1;
    }
    if (ftruncate(shm_fd, SIZE) == -1) {
        perror("ftruncate");
        close(shm_fd);
        shm_unlink(shm_name);
        return 1;
    }
    shared_mem = mmap(0, SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
    if (shared_mem == MAP_FAILED) {
        perror("mmap");
        close(shm_fd);
        shm_unlink(shm_name);
        return 1;
    }
    sprintf(shared_mem, "%s", "Hello from parent!");
    pid = fork();
    if (pid == -1) {
        perror("fork");
        munmap(shared_mem, SIZE);
        close(shm_fd);
        shm_unlink(shm_name);
        return 1;
    }
    if (pid == 0) {
        printf("Child read: %s\n", shared_mem);
        munmap(shared_mem, SIZE);
        close(shm_fd);
        return 0;
    }
    wait(NULL);
    munmap(shared_mem, SIZE);
    close(shm_fd);
    shm_unlink(shm_name);
    return 0;
}
