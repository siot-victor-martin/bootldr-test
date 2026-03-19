/**
 * CRC-32 (Ethernet polynomial): reflected 0xEDB88320, init 0xFFFFFFFF, final XOR.
 * Matches HAL_SafeStruct and typical OTA tooling.
 */

#include "crc32.h"

#include <stdint.h>

uint32_t crc32_compute(const uint8_t *data, uint32_t length)
{
    uint32_t crc = 0xFFFFFFFFU;

    for (uint32_t i = 0U; i < length; i++)
    {
        crc ^= (uint32_t)data[i];
        for (int b = 0; b < 8; b++)
        {
            if ((crc & 1U) != 0U)
            {
                crc = (crc >> 1) ^ 0xEDB88320U;
            }
            else
            {
                crc >>= 1;
            }
        }
    }

    return crc ^ 0xFFFFFFFFU;
}
