/*
============================================================================
Problem: IPv4 Flags Parser
============================================================================
16-bit Flags + Fragment Offset:

Bit 15 : Reserved
Bit 14 : DF
Bit 13 : MF
Bits 12-0 : Fragment Offset

Implement parseFragmentField().

Expected Time: 20 minutes
============================================================================
*/

/* REFERENCE SOLUTION BELOW */
#include <stdio.h>
#include <stdint.h>

void parseFragmentField(uint16_t field)
{
    unsigned df = (field >> 14) & 1u;
    unsigned mf = (field >> 13) & 1u;
    unsigned offset = field & 0x1FFFu;

    printf("DF=%u MF=%u Offset=%u\n", df, mf, offset);
}

int main(void)
{
    printf("Test 1:\n");
    parseFragmentField(0x6005);
    /* Expected: DF=1 MF=1 Offset=5 */

    printf("Test 2:\n");
    parseFragmentField(0x4000);
    /* Expected: DF=1 MF=0 Offset=0 */
    return 0;
}
