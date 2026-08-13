/*
============================================================================
Problem: ARP Delete - Find the Memory Bug
============================================================================
deleteARP() sometimes crashes or corrupts memory.

Tasks:
1. Identify the bug.
2. Fix deleteARP().
3. Explain why the original code is unsafe.

Expected Time: 20 minutes
============================================================================
*/

/* REFERENCE SOLUTION BELOW */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct ARPEntry {
    char ip[16];
    struct ARPEntry *next;
} ARPEntry;

void deleteARP(ARPEntry **head, const char *ip)
{
    ARPEntry *curr = *head;
    ARPEntry *prev = NULL;

    while (curr) {
        if (strcmp(curr->ip, ip) == 0) {
            ARPEntry *next = curr->next;

            if (prev == NULL)
                *head = next;
            else
                prev->next = next;

            free(curr);
            return;
        }

        prev = curr;
        curr = curr->next;
    }
}

int main(void)
{
    ARPEntry *a = malloc(sizeof(*a));
    ARPEntry *b = malloc(sizeof(*b));

    strcpy(a->ip, "10.0.0.1");
    strcpy(b->ip, "10.0.0.2");
    a->next = b;
    b->next = NULL;

    ARPEntry *head = a;

    printf("Test 1: delete tail\n");
    deleteARP(&head, "10.0.0.2");

    printf("Test 2: delete head\n");
    deleteARP(&head, "10.0.0.1");

    return 0;
}
