/*
============================================================================
Problem: Interface Status Bitmap
============================================================================
An 8-bit bitmap stores port status:
bit N = 1 means port N is UP.

Implement:
- setPortUp()
- setPortDown()
- isPortUp()

Expected Time: 20 minutes
============================================================================
*/

/* REFERENCE SOLUTION BELOW */
#include <stdio.h>
#include <stdint.h>

uint8_t setPortUp(uint8_t bitmap, int port)
{
    if (port < 0 || port > 7) return bitmap;
    return bitmap | (uint8_t)(1u << port);
}

uint8_t setPortDown(uint8_t bitmap, int port)
{
    if (port < 0 || port > 7) return bitmap;
    return bitmap & (uint8_t)~(1u << port);
}

int isPortUp(uint8_t bitmap, int port)
{
    if (port < 0 || port > 7) return 0;
    return (bitmap & (uint8_t)(1u << port)) != 0;
}

int main(void)
{
    uint8_t bitmap = 0;

    bitmap = setPortUp(bitmap, 1);
    bitmap = setPortUp(bitmap, 3);
    printf("Test 1: 0x%02X, port3=%s\n", bitmap,
           isPortUp(bitmap, 3) ? "UP" : "DOWN");
    /* Expected: 0x0A, port3=UP */

    bitmap = setPortDown(bitmap, 1);
    printf("Test 2: 0x%02X, port1=%s\n", bitmap,
           isPortUp(bitmap, 1) ? "UP" : "DOWN");
    /* Expected: 0x08, port1=DOWN */

    return 0;
}
