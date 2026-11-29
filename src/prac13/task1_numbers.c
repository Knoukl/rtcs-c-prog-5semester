#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define NUMBER_COUNT 10

static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t changed = PTHREAD_COND_INITIALIZER;
static int number;
static int ready;
static int finished;

static void *generate_numbers(void *arg)
{
    (void)arg;

    for (int i = 0; i < NUMBER_COUNT; i++)
    {
        sleep(1);
        pthread_mutex_lock(&mutex);
        while (ready)
            pthread_cond_wait(&changed, &mutex);

        number = rand() % 20 + 1;
        ready = 1;
        printf("Выпало число: %d\n", number);
        pthread_cond_broadcast(&changed);
        pthread_mutex_unlock(&mutex);
    }

    pthread_mutex_lock(&mutex);
    finished = 1;
    pthread_cond_broadcast(&changed);
    pthread_mutex_unlock(&mutex);
    return NULL;
}

static void *calculate(void *arg)
{
    int odd = *(int *)arg;

    pthread_mutex_lock(&mutex);
    for (;;)
    {
        while ((!ready || number % 2 != odd) && !finished)
            pthread_cond_wait(&changed, &mutex);

        if (!ready || number % 2 != odd)
            break;

        if (odd)
            printf("Куб %d = %d\n", number, number * number * number);
        else
            printf("Квадрат %d = %d\n", number, number * number);

        ready = 0;
        pthread_cond_broadcast(&changed);
    }
    pthread_mutex_unlock(&mutex);
    return NULL;
}

int main(void)
{
    pthread_t generator, square, cube;
    int even = 0;
    int odd = 1;

    srand((unsigned int)time(NULL));
    if (pthread_create(&square, NULL, calculate, &even) != 0 ||
        pthread_create(&cube, NULL, calculate, &odd) != 0 ||
        pthread_create(&generator, NULL, generate_numbers, NULL) != 0)
    {
        fputs("Не удалось создать поток.\n", stderr);
        return 1;
    }

    pthread_join(generator, NULL);
    pthread_join(square, NULL);
    pthread_join(cube, NULL);

    pthread_cond_destroy(&changed);
    pthread_mutex_destroy(&mutex);
    return 0;
}
