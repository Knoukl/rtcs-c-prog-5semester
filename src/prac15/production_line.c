#include <errno.h>
#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define PRODUCTS 3

struct part
{
    char name;
    unsigned seconds;
    sem_t ready;
};

static struct part a = {.name = 'A', .seconds = 1};
static struct part b = {.name = 'B', .seconds = 2};
static struct part c = {.name = 'C', .seconds = 3};
static sem_t modules;

static void take(sem_t *ready)
{
    while (sem_wait(ready) == -1)
    {
        if (errno != EINTR)
        {
            perror("sem_wait");
            exit(EXIT_FAILURE);
        }
    }
}

static void *make_parts(void *arg)
{
    struct part *part = arg;

    for (int i = 1; i <= PRODUCTS; ++i)
    {
        unsigned remaining = part->seconds;
        while (remaining > 0)
            remaining = sleep(remaining);
        printf("Деталь %c%d готова.\n", part->name, i);
        sem_post(&part->ready);
    }
    return NULL;
}

static void *make_modules(void *arg)
{
    (void)arg;

    for (int i = 1; i <= PRODUCTS; ++i)
    {
        take(&a.ready);
        take(&b.ready);
        printf("Модуль %d собран из A и B.\n", i);
        sem_post(&modules);
    }
    return NULL;
}

int main(void)
{
    pthread_t workers[4];

    if (sem_init(&a.ready, 0, 0) == -1 || sem_init(&b.ready, 0, 0) == -1 ||
        sem_init(&c.ready, 0, 0) == -1 || sem_init(&modules, 0, 0) == -1)
    {
        perror("sem_init");
        return 1;
    }

    if (pthread_create(&workers[0], NULL, make_parts, &a) != 0 ||
        pthread_create(&workers[1], NULL, make_parts, &b) != 0 ||
        pthread_create(&workers[2], NULL, make_parts, &c) != 0 ||
        pthread_create(&workers[3], NULL, make_modules, NULL) != 0)
    {
        fputs("Не удалось запустить производственную линию.\n", stderr);
        return 1;
    }

    for (int i = 1; i <= PRODUCTS; ++i)
    {
        take(&modules);
        take(&c.ready);
        printf("Изделие %d собрано из модуля и C.\n", i);
    }

    for (int i = 0; i < 4; ++i)
        pthread_join(workers[i], NULL);
    sem_destroy(&a.ready);
    sem_destroy(&b.ready);
    sem_destroy(&c.ready);
    sem_destroy(&modules);
    return 0;
}
