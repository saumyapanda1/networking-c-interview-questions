/*
============================================================================
Problem: 802.1Q VLAN TCI Parser
============================================================================
TCI layout:
Bits 15-13 : PCP
Bit  12    : DEI
Bits 11-0  : VLAN ID

Implement parseVlanTCI().

Expected Time: 20 minutes
============================================================================
*/
#include <stdio.h>
#include <stdint.h>

void parseVlanTCI(uint16_t tci)
{
    /* Write your solution here */
}

int main(void)
{
    printf("Test 1:\n");
    parseVlanTCI(0xA064);
    /* Expected: PCP=5 DEI=0 VLAN=100 */

    printf("Test 2:\n");
    parseVlanTCI(0x312C);
    /* Expected: PCP=1 DEI=1 VLAN=300 */

    return 0;
}
