/*
============================================================================
Problem: Packet Queue Producer / Consumer
============================================================================
An RX thread enqueues packets. A worker dequeues packets.

Implement:
1. enqueuePacket()
2. dequeuePacket()

Requirements:
- Protect the queue with pthread_mutex_t.
- Consumer waits when queue is empty.
- Use pthread_cond_t; do not busy-loop.
- Use a while-loop around pthread_cond_wait().

Expected Time: 20 minutes
============================================================================
*/

/* REFERENCE SOLUTION BELOW */
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

typedef struct Packet {
    int id;
    struct Packet *next;
} Packet;

Packet *head = NULL;
Packet *tail = NULL;

pthread_mutex_t queue_lock = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t queue_cond = PTHREAD_COND_INITIALIZER;

void enqueuePacket(int id)
{
    Packet *node = malloc(sizeof(*node));
    if (!node)
        return;

    node->id = id;
    node->next = NULL;

    pthread_mutex_lock(&queue_lock);

    if (tail)
        tail->next = node;
    else
        head = node;

    tail = node;

    pthread_cond_signal(&queue_cond);
    pthread_mutex_unlock(&queue_lock);
}

int dequeuePacket(void)
{
    pthread_mutex_lock(&queue_lock);

    while (head == NULL)
        pthread_cond_wait(&queue_cond, &queue_lock);

    Packet *node = head;
    int id = node->id;

    head = node->next;
    if (head == NULL)
        tail = NULL;

    pthread_mutex_unlock(&queue_lock);

    free(node);
    return id;
}

void *consumer(void *arg)
{
    int id = dequeuePacket();
    printf("Processed packet %d\n", id);
    return NULL;
}

int main(void)
{
    pthread_t worker;

    enqueuePacket(100);
    pthread_create(&worker, NULL, consumer, NULL);
    pthread_join(worker, NULL);
    /* Test 1 expected: Processed packet 100 */

    pthread_create(&worker, NULL, consumer, NULL);
    enqueuePacket(200);
    pthread_join(worker, NULL);
    /* Test 2 expected: Processed packet 200 */

    return 0;
}
