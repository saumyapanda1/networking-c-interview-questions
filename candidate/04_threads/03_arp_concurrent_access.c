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

/* Add synchronization. */

int lookupARP(const char *ip, char *mac_out, size_t mac_out_size)
{
    /* Write your solution here */
    return 0;
}

void updateARP(const char *ip, const char *mac)
{
    /* Write your solution here */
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
