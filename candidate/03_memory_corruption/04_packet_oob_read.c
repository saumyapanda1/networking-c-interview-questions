/*
============================================================================
Problem: Ethernet Parser - Out-of-Bounds Read
============================================================================
An Ethernet header requires at least 14 bytes.

Tasks:
1. Identify the memory safety issue.
2. Fix parseEtherType().
3. Reject truncated frames safely.

Expected Time: 20 minutes
============================================================================
*/
#include <stdio.h>
#include <stdint.h>

void parseEtherType(const uint8_t *packet, int len)
{
    uint16_t etherType =
        ((uint16_t)packet[12] << 8) | packet[13];

    printf("EtherType: 0x%04X\n", etherType);
}

int main(void)
{
    uint8_t pkt1[] = {
        0,0,0,0,0,0, 0,0,0,0,0,0, 0x08,0x00
    };
    uint8_t pkt2[] = {0xAA, 0xBB, 0xCC};

    printf("Test 1:\n");
    parseEtherType(pkt1, sizeof(pkt1));

    printf("Test 2:\n");
    parseEtherType(pkt2, sizeof(pkt2));
    /* Must reject safely. */

    return 0;
}
