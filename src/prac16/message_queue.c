#include <errno.h>
#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CAPACITY 10
#define MAX_TEXT 80
#define PRODUCERS 2
#define CONSUMERS 2
#define MESSAGES 12

typedef struct
{
    char entries[CAPACITY][MAX_TEXT + 1];
    size_t head;
    size_t tail;
    pthread_mutex_t mutex;
    sem_t slots;
    sem_t items;
    unsigned waiting_put;
    unsigned waiting_get;
    int dropped;
} queue;

static void wait_token(sem_t *sem)
{
    while (sem_wait(sem) == -1)
    {
        if (errno != EINTR)
        {
            perror("sem_wait");
            exit(EXIT_FAILURE);
        }
    }
}

void mymsginit(queue *q)
{
    q->head = 0;
    q->tail = 0;
    q->waiting_put = 0;
    q->waiting_get = 0;
    q->dropped = 0;
    if (pthread_mutex_init(&q->mutex, NULL) != 0)
    {
        fputs("Не удалось создать мьютекс.\n", stderr);
        exit(EXIT_FAILURE);
    }
    if (sem_init(&q->slots, 0, CAPACITY) == -1 ||
        sem_init(&q->items, 0, 0) == -1)
    {
        perror("sem_init");
        exit(EXIT_FAILURE);
    }
}

void mymsgdrop(queue *q)
{
    pthread_mutex_lock(&q->mutex);
    if (!q->dropped)
    {
        q->dropped = 1;
        for (unsigned i = 0; i < q->waiting_put; ++i)
            sem_post(&q->slots);
        for (unsigned i = 0; i < q->waiting_get; ++i)
            sem_post(&q->items);
    }
    pthread_mutex_unlock(&q->mutex);
}

void mymsqdrop(queue *q)
{
    mymsgdrop(q);
}

void mymsgdestroy(queue *q)
{
    sem_destroy(&q->slots);
    sem_destroy(&q->items);
    pthread_mutex_destroy(&q->mutex);
}

int mymsgput(queue *q, char *msg)
{
    pthread_mutex_lock(&q->mutex);
    if (q->dropped)
    {
        pthread_mutex_unlock(&q->mutex);
        return 0;
    }
    ++q->waiting_put;
    pthread_mutex_unlock(&q->mutex);

    wait_token(&q->slots);

    pthread_mutex_lock(&q->mutex);
    --q->waiting_put;
    if (q->dropped)
    {
        pthread_mutex_unlock(&q->mutex);
        return 0;
    }

    size_t len = strnlen(msg, MAX_TEXT);
    memcpy(q->entries[q->tail], msg, len);
    q->entries[q->tail][len] = '\0';
    q->tail = (q->tail + 1) % CAPACITY;
    sem_post(&q->items);
    pthread_mutex_unlock(&q->mutex);
    return (int)len;
}

int mymsgget(queue *q, char *buf, size_t bufsize)
{
    pthread_mutex_lock(&q->mutex);
    if (q->dropped)
    {
        pthread_mutex_unlock(&q->mutex);
        return 0;
    }
    ++q->waiting_get;
    pthread_mutex_unlock(&q->mutex);

    wait_token(&q->items);

    pthread_mutex_lock(&q->mutex);
    --q->waiting_get;
    if (q->dropped)
    {
        pthread_mutex_unlock(&q->mutex);
        return 0;
    }

    size_t len = 0;
    if (bufsize > 0)
    {
        len = strnlen(q->entries[q->head], bufsize - 1);
        memcpy(buf, q->entries[q->head], len);
        buf[len] = '\0';
    }
    q->head = (q->head + 1) % CAPACITY;
    sem_post(&q->slots);
    pthread_mutex_unlock(&q->mutex);
    return (int)len;
}

static queue messages;
static sem_t processed;
static pthread_barrier_t first_reads;

static void *produce(void *arg)
{
    int id = *(int *)arg;
    char text[MAX_TEXT + 1];

    for (int i = 1; i <= MESSAGES; ++i)
    {
        snprintf(text, sizeof(text), "P%d-%02d", id, i);
        printf("Производитель %d отправляет %s.\n", id, text);
        if (mymsgput(&messages, text) == 0)
            break;
    }
    return NULL;
}

static void *consume(void *arg)
{
    int id = *(int *)arg;
    char text[MAX_TEXT + 1];
    int first = 1;

    while (mymsgget(&messages, text, sizeof(text)) > 0)
    {
        printf("Потребитель %d получил %s.\n", id, text);
        sem_post(&processed);
        if (first)
        {
            first = 0;
            pthread_barrier_wait(&first_reads);
        }
    }
    return NULL;
}

int main(void)
{
    pthread_t producers[PRODUCERS], consumers[CONSUMERS];
    int producer_ids[PRODUCERS] = {1, 2};
    int consumer_ids[CONSUMERS] = {1, 2};

    mymsginit(&messages);
    if (sem_init(&processed, 0, 0) == -1)
    {
        perror("sem_init");
        mymsgdestroy(&messages);
        return 1;
    }
    if (pthread_barrier_init(&first_reads, NULL, CONSUMERS) != 0)
    {
        fputs("Не удалось создать барьер.\n", stderr);
        sem_destroy(&processed);
        mymsgdestroy(&messages);
        return 1;
    }

    for (int i = 0; i < PRODUCERS; ++i)
    {
        if (pthread_create(&producers[i], NULL, produce, &producer_ids[i]) != 0)
        {
            fputs("Не удалось создать производителя.\n", stderr);
            return 1;
        }
    }
    for (int i = 0; i < CONSUMERS; ++i)
    {
        if (pthread_create(&consumers[i], NULL, consume, &consumer_ids[i]) != 0)
        {
            fputs("Не удалось создать потребителя.\n", stderr);
            return 1;
        }
    }

    for (int i = 0; i < PRODUCERS; ++i)
        pthread_join(producers[i], NULL);
    for (int i = 0; i < PRODUCERS * MESSAGES; ++i)
        wait_token(&processed);

    mymsgdrop(&messages);
    for (int i = 0; i < CONSUMERS; ++i)
        pthread_join(consumers[i], NULL);

    pthread_barrier_destroy(&first_reads);
    sem_destroy(&processed);
    mymsgdestroy(&messages);
    printf("Сообщений прочитано: %d. Очередь закрыта.\n", PRODUCERS * MESSAGES);
    return 0;
}
