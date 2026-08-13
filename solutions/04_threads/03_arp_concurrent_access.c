/*
============================================================================
Problem: Thread-Safe ARP Table
============================================================================
One thread looks up ARP entries while another updates the same linked list.

Tasks:
1. Identify the concurrency problem.
2. Protect the table using one pthread mutex.
3. Make lookup/update safe.

Discussion:
Is returning an ARPEntry * safe if another thread can later delete entries?

Expected Time: 20 minutes
============================================================================
*/

/* REFERENCE SOLUTION BELOW */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

typedef struct ARPEntry {
    char ip[16];
    char mac[18];
    struct ARPEntry *next;
} ARPEntry;

ARPEntry *arp_head = NULL;

pthread_mutex_t arp_lock = PTHREAD_MUTEX_INITIALIZER;

int lookupARP(const char *ip, char *mac_out, size_t mac_out_size)
{
    int found = 0;

    pthread_mutex_lock(&arp_lock);

    for (ARPEntry *cur = arp_head; cur; cur = cur->next) {
        if (strcmp(cur->ip, ip) == 0) {
            snprintf(mac_out, mac_out_size, "%s", cur->mac);
            found = 1;
            break;
        }
    }

    pthread_mutex_unlock(&arp_lock);
    return found;
}

void updateARP(const char *ip, const char *mac)
{
    pthread_mutex_lock(&arp_lock);

    for (ARPEntry *cur = arp_head; cur; cur = cur->next) {
        if (strcmp(cur->ip, ip) == 0) {
            snprintf(cur->mac, sizeof(cur->mac), "%s", mac);
            pthread_mutex_unlock(&arp_lock);
            return;
        }
    }

    ARPEntry *node = malloc(sizeof(*node));
    if (node) {
        snprintf(node->ip, sizeof(node->ip), "%s", ip);
        snprintf(node->mac, sizeof(node->mac), "%s", mac);
        node->next = arp_head;
        arp_head = node;
    }

    pthread_mutex_unlock(&arp_lock);
}

int main(void)
{
    char mac[18];

    updateARP("10.0.0.1", "AA:BB:CC:DD:EE:01");
    printf("Test 1: %s\n",
           lookupARP("10.0.0.1", mac, sizeof(mac)) ? mac : "NOT FOUND");

    updateARP("10.0.0.1", "11:22:33:44:55:66");
    printf("Test 2: %s\n",
           lookupARP("10.0.0.1", mac, sizeof(mac)) ? mac : "NOT FOUND");

    return 0;
}
