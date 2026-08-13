/*
============================================================================
Problem: Route Allocation Bug
============================================================================
createRoute() contains a memory allocation bug.

Tasks:
1. Identify it.
2. Correct it.
3. Explain how the original code can corrupt heap memory.

Expected Time: 20 minutes
============================================================================
*/

/* REFERENCE SOLUTION BELOW */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Route {
    char prefix[32];
    char interface[16];
    int metric;
    struct Route *next;
} Route;

Route *createRoute(const char *prefix, const char *interface, int metric)
{
    Route *route = malloc(sizeof(*route));

    if (!route)
        return NULL;

    snprintf(route->prefix, sizeof(route->prefix), "%s", prefix);
    snprintf(route->interface, sizeof(route->interface), "%s", interface);
    route->metric = metric;
    route->next = NULL;
    return route;
}

int main(void)
{
    Route *r1 = createRoute("10.0.0.0/24", "Ethernet0", 10);
    printf("Test 1: %s -> %s\n", r1->prefix, r1->interface);

    Route *r2 = createRoute("192.168.100.0/24", "Ethernet12", 20);
    printf("Test 2: %s -> %s\n", r2->prefix, r2->interface);

    free(r1);
    free(r2);
    return 0;
}
