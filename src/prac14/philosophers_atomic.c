#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

#define COUNT 5
#define MEALS 3

static pthread_mutex_t forks[COUNT];
static pthread_mutex_t table_mutex = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t forks_changed = PTHREAD_COND_INITIALIZER;

static void take_forks(int left, int right)
{
    pthread_mutex_lock(&table_mutex);
    for (;;) {
        if (pthread_mutex_trylock(&forks[left]) == 0) {
            if (pthread_mutex_trylock(&forks[right]) == 0)
                break;
            pthread_mutex_unlock(&forks[left]);
        }
        pthread_cond_wait(&forks_changed, &table_mutex);
    }
    pthread_mutex_unlock(&table_mutex);
}

static void put_forks(int left, int right)
{
    pthread_mutex_lock(&table_mutex);
    pthread_mutex_unlock(&forks[left]);
    pthread_mutex_unlock(&forks[right]);
    pthread_cond_broadcast(&forks_changed);
    pthread_mutex_unlock(&table_mutex);
}

static void *philosopher(void *arg)
{
    int id = *(int *)arg;
    int left = id;
    int right = (id + 1) % COUNT;

    for (int meal = 1; meal <= MEALS; ++meal) {
        usleep(1000);
        take_forks(left, right);

        printf("Философ %d ест. Порция %d, вилки %d и %d.\n",
               id, meal, left, right);
        usleep(2000);

        put_forks(left, right);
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
    pthread_cond_destroy(&forks_changed);
    pthread_mutex_destroy(&table_mutex);

    if (started != COUNT)
        return 1;
    puts("Все философы закончили.");
    return 0;
}
