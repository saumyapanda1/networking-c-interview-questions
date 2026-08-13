/*
============================================================================
Problem: Find Best Matching Route
============================================================================

A simplified routing table is stored as a linked list.

Each route has:
- Prefix string
- Prefix length
- Output interface
- A boolean 'matches' field

Assume 'matches' has already been calculated.

Implement findBestRoute() to return the matching route with the
largest prefix length.

Expected Time: 20 minutes
============================================================================
*/

/* REFERENCE SOLUTION BELOW */

#include <stdio.h>

typedef struct Route {
    char prefix[20];
    int prefix_len;
    char interface[16];
    int matches;
    struct Route *next;
} Route;

Route *findBestRoute(Route *head)
{
    Route *best = NULL;

    while (head) {
        if (head->matches &&
            (best == NULL || head->prefix_len > best->prefix_len))
            best = head;

        head = head->next;
    }

    return best;
}

int main(void)
{
    Route r3 = {"10.1.2.0/24", 24, "eth2", 1, NULL};
    Route r2 = {"10.1.0.0/16", 16, "eth1", 1, &r3};
    Route r1 = {"10.0.0.0/8", 8, "eth0", 1, &r2};

    printf("Test 1:\n");
    Route *best = findBestRoute(&r1);
    if (best)
        printf("%s -> %s\n", best->prefix, best->interface);
    /* Expected: 10.1.2.0/24 -> eth2 */

    r3.matches = 0;
    printf("Test 2:\n");
    best = findBestRoute(&r1);
    if (best)
        printf("%s -> %s\n", best->prefix, best->interface);
    /* Expected: 10.1.0.0/16 -> eth1 */

    return 0;
}
