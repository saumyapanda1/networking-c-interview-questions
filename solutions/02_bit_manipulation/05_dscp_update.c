/*
============================================================================
Problem: Update IPv4 DSCP Without Changing ECN
============================================================================
DS field:
Bits 7-2 : DSCP
Bits 1-0 : ECN

Implement setDSCP() so DSCP is replaced while ECN is preserved.

Expected Time: 20 minutes
============================================================================
*/

/* REFERENCE SOLUTION BELOW */
#include <stdio.h>
#include <stdint.h>

uint8_t setDSCP(uint8_t ds_field, uint8_t dscp)
{
    dscp &= 0x3Fu;
    return (uint8_t)((ds_field & 0x03u) | (dscp << 2));
}

int main(void)
{
    printf("Test 1: 0x%02X\n", setDSCP(0x03, 46));
    /* Expected: 0xBB */

    printf("Test 2: 0x%02X\n", setDSCP(0x01, 10));
    /* Expected: 0x29 */

    return 0;
}
