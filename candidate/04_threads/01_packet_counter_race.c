/*
============================================================================
Problem: Packet Counter Race Condition
============================================================================
Two worker threads process packets and update a shared counter.

Tasks:
1. Identify the race condition.
2. Fix it using a pthread mutex.
3. Ensure the final count is correct.

Compile:
gcc -Wall -Wextra -pthread 01_packet_counter_race.c -o test

Expected Time: 20 minutes
============================================================================
*/
#include <stdio.h>
#include <pthread.h>

#define PACKETS_PER_THREAD 100000

long packet_count = 0;

/* Add synchronization if required. */

void *processPackets(void *arg)
{
    for (int i = 0; i < PACKETS_PER_THREAD; i++)
        packet_count++;

    return NULL;
}

static void run_test(const char *name)
{
    pthread_t t1, t2;
    packet_count = 0;

    pthread_create(&t1, NULL, processPackets, NULL);
    pthread_create(&t2, NULL, processPackets, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("%s: %ld\n", name, packet_count);
}

int main(void)
{
    run_test("Test 1");
    /* Expected: 200000 */

    run_test("Test 2");
    /* Expected: 200000 */

    return 0;
}
