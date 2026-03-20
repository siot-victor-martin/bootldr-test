/**
 * @file crc32.c
 * @ingroup samv71_ota_crc
 * @brief CRC-32 implementation for OTA verification.
 */

#include "crc32.h"

#include <stdint.h>

/**
 * @brief Implements crc32_compute(); see crc32.h for the contract.
 */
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
