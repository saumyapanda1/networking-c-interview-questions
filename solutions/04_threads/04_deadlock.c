/*
============================================================================
Problem: Find and Fix the Deadlock
============================================================================
Two networking threads need config_lock and stats_lock.

The program can deadlock.

Tasks:
1. Explain how deadlock can occur.
2. Fix the lock ordering.
3. State the general rule used to prevent it.

Compile with -pthread.

Expected Time: 20 minutes
============================================================================
*/

/* REFERENCE SOLUTION BELOW */
#include <stdio.h>
#include <pthread.h>

pthread_mutex_t config_lock = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t stats_lock  = PTHREAD_MUTEX_INITIALIZER;

void *rxThread(void *arg)
{
    (void)arg;
    pthread_mutex_lock(&config_lock);
    pthread_mutex_lock(&stats_lock);

    pthread_mutex_unlock(&stats_lock);
    pthread_mutex_unlock(&config_lock);
    return NULL;
}

void *txThread(void *arg)
{
    (void)arg;

    /* Same global lock order as rxThread: config -> stats. */
    pthread_mutex_lock(&config_lock);
    pthread_mutex_lock(&stats_lock);

    pthread_mutex_unlock(&stats_lock);
    pthread_mutex_unlock(&config_lock);
    return NULL;
}

static void run_test(const char *name)
{
    pthread_t rx, tx;
    pthread_create(&rx, NULL, rxThread, NULL);
    pthread_create(&tx, NULL, txThread, NULL);
    pthread_join(rx, NULL);
    pthread_join(tx, NULL);
    printf("%s completed\n", name);
}

int main(void)
{
    run_test("Test 1");
    run_test("Test 2");
    return 0;
}
