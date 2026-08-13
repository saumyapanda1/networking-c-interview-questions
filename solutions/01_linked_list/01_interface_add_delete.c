/*
============================================================================
Problem: Network Interface Linked List
============================================================================

A router maintains a linked list of network interfaces.

Each interface contains:
- Interface name
- Interface index
- Administrative status (UP / DOWN)

Implement:

1. addInterface()
2. deleteInterface()

Requirements:
- Use a singly linked list.
- Add new interfaces at the tail.
- Handle deletion of the first node.
- Handle interface not found.
- Free deleted nodes correctly.

Expected Complexity:
Add    : O(n)
Delete : O(n)

Expected Time: 20 minutes
============================================================================
*/

/* REFERENCE SOLUTION BELOW */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Interface {
    char name[16];
    int ifindex;
    int admin_up;
    struct Interface *next;
} Interface;

void addInterface(Interface **head, const char *name, int ifindex, int admin_up)
{
    Interface *node = malloc(sizeof(*node));
    if (!node)
        return;

    snprintf(node->name, sizeof(node->name), "%s", name);
    node->ifindex = ifindex;
    node->admin_up = admin_up;
    node->next = NULL;

    if (*head == NULL) {
        *head = node;
        return;
    }

    Interface *cur = *head;
    while (cur->next)
        cur = cur->next;

    cur->next = node;
}

void deleteInterface(Interface **head, const char *name)
{
    Interface *cur = *head;
    Interface *prev = NULL;

    while (cur) {
        if (strcmp(cur->name, name) == 0) {
            if (prev)
                prev->next = cur->next;
            else
                *head = cur->next;

            free(cur);
            return;
        }

        prev = cur;
        cur = cur->next;
    }
}

void printInterfaces(const Interface *head)
{
    if (!head) {
        printf("EMPTY\n");
        return;
    }

    while (head) {
        printf("%s(%d,%s)", head->name, head->ifindex,
               head->admin_up ? "UP" : "DOWN");
        if (head->next)
            printf(" -> ");
        head = head->next;
    }
    printf("\n");
}

void freeInterfaces(Interface **head)
{
    Interface *cur = *head;
    while (cur) {
        Interface *next = cur->next;
        free(cur);
        cur = next;
    }
    *head = NULL;
}

int main(void)
{
    Interface *head = NULL;

    /* Test 1: Add three interfaces, then delete the middle node. */
    addInterface(&head, "eth0", 1, 1);
    addInterface(&head, "eth1", 2, 1);
    addInterface(&head, "eth2", 3, 0);
    deleteInterface(&head, "eth1");

    printf("Test 1:\n");
    printInterfaces(head);
    /* Expected: eth0(1,UP) -> eth2(3,DOWN) */

    /* Test 2: Delete the head node. */
    deleteInterface(&head, "eth0");

    printf("Test 2:\n");
    printInterfaces(head);
    /* Expected: eth2(3,DOWN) */

    freeInterfaces(&head);
    return 0;
}
