/*
============================================================================
Problem: ARP Cache Update
============================================================================

A router stores ARP entries in a singly linked list.

Implement updateARP():

- If the IP already exists, update its MAC address.
- If the IP does not exist, add a new entry at the head.

Expected Complexity:
Time  : O(n)
Space : O(1), excluding a newly allocated entry

Expected Time: 20 minutes
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct ARPEntry {
    char ip[16];
    char mac[18];
    struct ARPEntry *next;
} ARPEntry;

void updateARP(ARPEntry **head, const char *ip, const char *mac)
{
    /* Write your solution here */
}

void printARP(const ARPEntry *head)
{
    while (head) {
        printf("%s -> %s\n", head->ip, head->mac);
        head = head->next;
    }
}

void freeARP(ARPEntry **head)
{
    ARPEntry *cur = *head;
    while (cur) {
        ARPEntry *next = cur->next;
        free(cur);
        cur = next;
    }
    *head = NULL;
}

int main(void)
{
    ARPEntry *head = NULL;

    /* Test 1: Add two new entries. */
    updateARP(&head, "10.0.0.1", "AA:AA:AA:AA:AA:01");
    updateARP(&head, "10.0.0.2", "BB:BB:BB:BB:BB:02");
    printf("Test 1:\n");
    printARP(head);

    /* Test 2: Update an existing entry. */
    updateARP(&head, "10.0.0.1", "CC:CC:CC:CC:CC:01");
    printf("Test 2:\n");
    printARP(head);

    freeARP(&head);
    return 0;
}
