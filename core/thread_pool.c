#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include "thread_pool.h"

typedef struct {
    char *const *filenames;
    CrashReport *crashes;

    int *results;

    int count;
    int next_index;

    CrashLoader loader;

    pthread_mutex_t mutex;

} ThreadPool;

static void *worker(void *arg)
{
    ThreadPool *pool = arg;

    while (1)
    {
        pthread_mutex_lock(&pool->mutex);

        if (pool->next_index >= pool->count)
        {
            pthread_mutex_unlock(&pool->mutex);
            break;
        }

        int index = pool->next_index;

        pool->next_index++;

        pthread_mutex_unlock(&pool->mutex);

        pool->results[index] = pool->loader(
            pool->filenames[index],
            &pool->crashes[index]
        );
    }

    return NULL;
}

int analyze_batch(
    char *const *filenames,
    CrashReport *crashes,
    int count,
    int thread_count,
    CrashLoader loader
)
{
    if (filenames == NULL ||
        crashes == NULL ||
        loader == NULL ||
        count <= 0 ||
        thread_count <= 0 ||
        thread_count > MAX_THREADS)
    {
        return -1;
    }

    if (thread_count > count)
        thread_count = count;

    ThreadPool pool = {0};

    pool.filenames = filenames;
    pool.crashes = crashes;
    pool.count = count;
    pool.next_index = 0;
    pool.loader = loader;

    pool.results = calloc(
        (size_t)count,
        sizeof(*pool.results)
    );

    if (pool.results == NULL)
    {
        fprintf(stderr, "Memory allocation failed.\n");
        return -1;
    }

    if (pthread_mutex_init(&pool.mutex, NULL) != 0)
    {
        fprintf(stderr, "Mutex initialization failed.\n");

        free(pool.results);
        return -1;
    }

    pthread_t threads[MAX_THREADS];

    int created = 0;
    int workers_used = 1;

    if (thread_count == 1)
    {
        worker(&pool);
    }
    else
    {
        for (int i = 0; i < thread_count; i++)
        {
            if (pthread_create(
                    &threads[i],
                    NULL,
                    worker,
                    &pool) != 0)
            {
                fprintf(stderr,
                        "Warning: Unable to create worker.\n");

                break;
            }

            created++;
        }

        if (created == 0)
        {
            worker(&pool);
        }
        else
        {
            workers_used = created;

            for (int i = 0; i < created; i++)
            {
                if (pthread_join(threads[i], NULL) != 0)
                {
                    fprintf(stderr, "Thread join failed.\n");
                    abort();
                }
            }
        }
    }

    int failed = 0;

    for (int i = 0; i < count; i++)
    {
        if (pool.results[i] != 0)
        {
            fprintf(stderr,
                    "Failed to analyze: %s\n",
                    filenames[i]);

            failed = 1;
        }
    }

fprintf(stderr, "Workers Used: %d\n", workers_used);

    pthread_mutex_destroy(&pool.mutex);

    free(pool.results);

    return failed ? -1 : 0;
}