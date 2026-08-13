/*
============================================================================
Problem: Packet Copy - Find and Fix Memory Corruption
============================================================================
The function below may corrupt memory.

Tasks:
1. Identify the bug.
2. Fix processPacket() safely.
3. Explain what happens when len is larger than buffer.

Expected Time: 20 minutes
============================================================================
*/
#include <stdio.h>
#include <stdint.h>
#include <string.h>

void processPacket(const uint8_t *packet, int len)
{
    uint8_t buffer[64];

    memcpy(buffer, packet, len);

    printf("Copied packet length: %d\n", len);
}

int main(void)
{
    uint8_t pkt1[32] = {0};
    uint8_t pkt2[100] = {0};

    printf("Test 1:\n");
    processPacket(pkt1, sizeof(pkt1));

    printf("Test 2:\n");
    processPacket(pkt2, sizeof(pkt2));
    /* Must not write beyond buffer[64]. */

    return 0;
}
