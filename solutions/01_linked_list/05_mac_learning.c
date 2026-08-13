/*
============================================================================
Problem: MAC Learning Table
============================================================================

A switch stores learned MAC addresses in a linked list.

Implement learnMAC():

1. If the MAC exists:
   - Update its port.
   - Move the entry to the beginning of the list.

2. If the MAC does not exist:
   - Allocate a new entry at the beginning.

Expected Time: 20 minutes
============================================================================
*/

/* REFERENCE SOLUTION BELOW */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct MacEntry {
    char mac[18];
    int port;
    struct MacEntry *next;
} MacEntry;

void learnMAC(MacEntry **head, const char *mac, int port)
{
    MacEntry *cur = *head;
    MacEntry *prev = NULL;

    while (cur) {
        if (strcmp(cur->mac, mac) == 0) {
            cur->port = port;

            if (prev) {
                prev->next = cur->next;
                cur->next = *head;
                *head = cur;
            }
            return;
        }

        prev = cur;
        cur = cur->next;
    }

    MacEntry *node = malloc(sizeof(*node));
    if (!node)
        return;

    snprintf(node->mac, sizeof(node->mac), "%s", mac);
    node->port = port;
    node->next = *head;
    *head = node;
}

void printTable(const MacEntry *head)
{
    while (head) {
        printf("%s(port%d)", head->mac, head->port);
        if (head->next) printf(" -> ");
        head = head->next;
    }
    printf("\n");
}

int main(void)
{
    MacEntry *head = NULL;

    printf("Test 1:\n");
    learnMAC(&head, "AA:AA:AA:AA:AA:01", 1);
    learnMAC(&head, "BB:BB:BB:BB:BB:02", 2);
    printTable(head);

    printf("Test 2:\n");
    learnMAC(&head, "AA:AA:AA:AA:AA:01", 5);
    printTable(head);
    /* Existing AA entry should move to head and port should become 5. */

    return 0;
}
