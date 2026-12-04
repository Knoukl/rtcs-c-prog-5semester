#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

#define COUNT 5
#define MEALS 3

static pthread_mutex_t forks[COUNT];

static void *philosopher(void *arg)
{
    int id = *(int *)arg;
    int left = id;
    int right = (id + 1) % COUNT;
    int first = left < right ? left : right;
    int second = left < right ? right : left;

    for (int meal = 1; meal <= MEALS; ++meal) {
        usleep(1000);
        pthread_mutex_lock(&forks[first]);
        pthread_mutex_lock(&forks[second]);

        printf("Философ %d ест. Порция %d, вилки %d и %d.\n",
               id, meal, first, second);
        usleep(2000);

        pthread_mutex_unlock(&forks[second]);
        pthread_mutex_unlock(&forks[first]);
    }
    return NULL;
}

int main(void)
{
    pthread_t threads[COUNT];
    int ids[COUNT];
    int started = 0;

    for (int i = 0; i < COUNT; ++i) {
        pthread_mutex_init(&forks[i], NULL);
        ids[i] = i;
    }

    for (; started < COUNT; ++started) {
        if (pthread_create(&threads[started], NULL, philosopher, &ids[started]) != 0) {
            fputs("Не удалось создать поток философа.\n", stderr);
            break;
        }
    }

    for (int i = 0; i < started; ++i)
        pthread_join(threads[i], NULL);
    for (int i = 0; i < COUNT; ++i)
        pthread_mutex_destroy(&forks[i]);

    if (started != COUNT)
        return 1;
    puts("Все философы закончили.");
    return 0;
}
