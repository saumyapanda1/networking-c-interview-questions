/*
============================================================================
Problem: TCP Flags Parser
============================================================================
Bit 7 CWR, 6 ECE, 5 URG, 4 ACK, 3 PSH, 2 RST, 1 SYN, 0 FIN.

Implement printTCPFlags() and print only flags that are set.

Expected Time: 20 minutes
============================================================================
*/

/* REFERENCE SOLUTION BELOW */
#include <stdio.h>
#include <stdint.h>

void printTCPFlags(uint8_t flags)
{
    if (flags & (1u << 7)) printf("CWR ");
    if (flags & (1u << 6)) printf("ECE ");
    if (flags & (1u << 5)) printf("URG ");
    if (flags & (1u << 4)) printf("ACK ");
    if (flags & (1u << 3)) printf("PSH ");
    if (flags & (1u << 2)) printf("RST ");
    if (flags & (1u << 1)) printf("SYN ");
    if (flags & (1u << 0)) printf("FIN ");
    printf("\n");
}

int main(void)
{
    printf("Test 1:\n");
    printTCPFlags(0x12); /* Expected: ACK SYN */

    printf("Test 2:\n");
    printTCPFlags(0x05); /* Expected: RST FIN */
    return 0;
}
