#include <pthread.h>
#include <stdio.h>
#include <time.h>

#define TASK_COUNT 5

static pthread_mutex_t queue_mutex = PTHREAD_MUTEX_INITIALIZER;
static int tasks[TASK_COUNT];
static int next_task;
static int task_count;

static void *process_tasks(void *arg)
{
    const struct timespec delay = {0, 100000000};
    (void)arg;

    for (;;)
    {
        pthread_mutex_lock(&queue_mutex);
        if (next_task < task_count)
        {
            int task = tasks[next_task++];
            pthread_mutex_unlock(&queue_mutex);
            printf("Рабочий обработал задачу %d\n", task);
        }
        else
        {
            int done = task_count == TASK_COUNT;
            pthread_mutex_unlock(&queue_mutex);
            if (done)
                return NULL;
            nanosleep(&delay, NULL);
        }
    }
}

int main(void)
{
    const struct timespec delay = {0, 250000000};
    pthread_t worker;

    int rc = pthread_create(&worker, NULL, process_tasks, NULL);
    if (rc != 0)
    {
        fprintf(stderr, "pthread_create: %d\n", rc);
        return 1;
    }

    for (int i = 1; i <= TASK_COUNT; ++i)
    {
        nanosleep(&delay, NULL);
        pthread_mutex_lock(&queue_mutex);
        tasks[task_count++] = i;
        printf("main добавил задачу %d\n", i);
        pthread_mutex_unlock(&queue_mutex);
    }

    pthread_join(worker, NULL);
    pthread_mutex_destroy(&queue_mutex);
    puts("Все задачи обработаны.");
    return 0;
}
