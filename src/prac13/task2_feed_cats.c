#include <pthread.h>
#include <stdio.h>

#define CAT_COUNT 5
#define DAYS 3
#define PORTION 100
#define MIN_FOOD 100
#define MAX_FOOD 1000

static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
static int food = MIN_FOOD;

static void *eat(void *arg)
{
    int cat = *(int *)arg;

    pthread_mutex_lock(&mutex);
    food -= PORTION;
    printf("Кот %d взял %d г. В кормушке осталось %d г.\n",
           cat, PORTION, food);
    pthread_mutex_unlock(&mutex);
    return NULL;
}

int main(void)
{
    pthread_t cats[CAT_COUNT];
    int numbers[CAT_COUNT];

    for (int day = 1; day <= DAYS; day++)
    {
        printf("День %d\n", day);
        if (food < MIN_FOOD + CAT_COUNT * PORTION)
        {
            printf("Хозяин подсыпал %d г.\n", MAX_FOOD - food);
            food = MAX_FOOD;
        }
        for (int i = 0; i < CAT_COUNT; i++)
        {
            numbers[i] = i + 1;
            if (pthread_create(&cats[i], NULL, eat, &numbers[i]) != 0)
            {
                fputs("Не удалось создать поток кота.\n", stderr);
                return 1;
            }
        }
        for (int i = 0; i < CAT_COUNT; i++)
            pthread_join(cats[i], NULL);
    }
    pthread_mutex_destroy(&mutex);
    return 0;
}
