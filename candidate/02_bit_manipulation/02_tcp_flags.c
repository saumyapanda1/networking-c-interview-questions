/*
============================================================================
Problem: TCP Flags Parser
============================================================================
Bit 7 CWR, 6 ECE, 5 URG, 4 ACK, 3 PSH, 2 RST, 1 SYN, 0 FIN.

Implement printTCPFlags() and print only flags that are set.

Expected Time: 20 minutes
============================================================================
*/
#include <stdio.h>
#include <stdint.h>

void printTCPFlags(uint8_t flags)
{
    /* Write your solution here */
}

int main(void)
{
    printf("Test 1:\n");
    printTCPFlags(0x12); /* Expected: ACK SYN */

    printf("Test 2:\n");
    printTCPFlags(0x05); /* Expected: RST FIN */
    return 0;
}
