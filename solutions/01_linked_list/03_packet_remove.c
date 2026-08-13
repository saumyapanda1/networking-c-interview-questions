/*
============================================================================
Problem: Packet Queue - Remove Matching Packet
============================================================================

Packets are stored in a singly linked list.

Implement removePacket() to remove the FIRST packet matching both
source and destination IP addresses.

Return:
1 -> packet removed
0 -> no matching packet

Handle head deletion and free the removed node.

Expected Time: 20 minutes
============================================================================
*/

/* REFERENCE SOLUTION BELOW */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Packet {
    int id;
    char src_ip[16];
    char dst_ip[16];
    struct Packet *next;
} Packet;

int removePacket(Packet **head, const char *src, const char *dst)
{
    Packet *cur = *head;
    Packet *prev = NULL;

    while (cur) {
        if (strcmp(cur->src_ip, src) == 0 &&
            strcmp(cur->dst_ip, dst) == 0) {
            if (prev)
                prev->next = cur->next;
            else
                *head = cur->next;
            free(cur);
            return 1;
        }
        prev = cur;
        cur = cur->next;
    }
    return 0;
}

void printPackets(const Packet *head)
{
    while (head) {
        printf("%d:%s->%s\n", head->id, head->src_ip, head->dst_ip);
        head = head->next;
    }
}

int main(void)
{
    Packet p3 = {3, "10.0.0.1", "20.0.0.1", NULL};
    Packet p2 = {2, "10.0.0.2", "20.0.0.2", &p3};
    Packet p1 = {1, "10.0.0.1", "20.0.0.1", &p2};
    Packet *head = &p1;

    /* NOTE: The nodes in this test are stack objects.
       For the interview, modify removePacket() logic as if nodes were
       dynamically allocated, but do not free these test nodes. */
    printf("Test 1: Discuss how you would remove the first matching packet.\n");
    printPackets(head);

    printf("Test 2: Explain the special handling required if the match is head.\n");

    return 0;
}
