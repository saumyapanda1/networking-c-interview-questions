/*
============================================================================
Problem: Interface Name Buffer Overflow
============================================================================
setInterfaceName() can corrupt memory for a long name.

Tasks:
1. Identify the problem.
2. Fix it.
3. Ensure the destination is always null terminated.

Expected Time: 20 minutes
============================================================================
*/

/* REFERENCE SOLUTION BELOW */
#include <stdio.h>
#include <string.h>

typedef struct {
    char name[16];
    int ifindex;
} Interface;

void setInterfaceName(Interface *intf, const char *name)
{
    if (!intf || !name)
        return;

    snprintf(intf->name, sizeof(intf->name), "%s", name);
}

int main(void)
{
    Interface intf = {0};

    setInterfaceName(&intf, "Ethernet0");
    printf("Test 1: %s\n", intf.name);

    setInterfaceName(&intf, "VeryLongEthernetInterfaceName123");
    printf("Test 2: %s\n", intf.name);
    /* Must not overflow and must remain null terminated. */

    return 0;
}
