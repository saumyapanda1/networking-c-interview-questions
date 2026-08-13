/*
============================================================================
Problem: Thread-Safe Interface Statistics
============================================================================
Multiple packet-processing threads update the same statistics.

Each packet must update both:
    packets++
    bytes += packet_length

Tasks:
1. Make updateStats() thread-safe.
2. Keep packets and bytes consistent.
3. Use pthread mutex synchronization.

Compile with -pthread.

Expected Time: 20 minutes
============================================================================
*/

/* REFERENCE SOLUTION BELOW */
#include <stdio.h>
#include <pthread.h>

typedef struct {
    unsigned long packets;
    unsigned long bytes;
    pthread_mutex_t lock;
} InterfaceStats;

InterfaceStats stats = {
    .packets = 0,
    .bytes = 0,
    .lock = PTHREAD_MUTEX_INITIALIZER
};

void updateStats(int packet_length)
{
    pthread_mutex_lock(&stats.lock);
    stats.packets++;
    stats.bytes += (unsigned long)packet_length;
    pthread_mutex_unlock(&stats.lock);
}

void *worker1(void *arg)
{
    for (int i = 0; i < 10000; i++) updateStats(100);
    return NULL;
}

void *worker2(void *arg)
{
    for (int i = 0; i < 10000; i++) updateStats(200);
    return NULL;
}

int main(void)
{
    pthread_t t1, t2;

    pthread_create(&t1, NULL, worker1, NULL);
    pthread_create(&t2, NULL, worker2, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("Test 1: packets=%lu bytes=%lu\n", stats.packets, stats.bytes);
    /* Expected: packets=20000 bytes=3000000 */

    printf("Test 2: %s\n",
           (stats.packets == 20000 && stats.bytes == 3000000)
           ? "PASS" : "FAIL");

    return 0;
}
