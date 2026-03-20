/**
 * @file crc32.h
 * @brief CRC-32 used for OTA image verification.
 */

#ifndef CRC32_H
#define CRC32_H

#include <stdint.h>

/**
 * @defgroup samv71_ota_crc CRC-32 (OTA)
 * @ingroup samv71_ota_bootloader
 * @brief Ethernet CRC-32 (reflected polynomial 0xEDB88320); matches libhal HAL_SafeStruct.
 * @{
 */

/**
 * @brief Compute CRC-32 over a byte buffer.
 * @param[in] data First byte of the contiguous region (e.g. flash-backed image).
 * @param[in] length Number of bytes to include (same as `ota_metadata_t::size`).
 * @return CRC32 value to compare with `ota_metadata_t::crc`.
 */
uint32_t crc32_compute(const uint8_t *data, uint32_t length);

/** @} */

#endif /* CRC32_H */
