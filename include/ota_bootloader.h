/**
 * @file ota_bootloader.h
 * @brief Public API and flash layout for the SAM V71 OTA second-stage bootloader.
 */

#ifndef OTA_BOOTLOADER_H
#define OTA_BOOTLOADER_H

#include <stdbool.h>
#include <stdint.h>

/**
 * @defgroup samv71_ota_bootloader SAM V71 OTA bootloader
 * @brief Internal-flash OTA install, metadata, and chain-load to the application.
 *
 * @details
 * Flash programming uses the Microchip EFC PLIB from libhal-rtos (MCC third-party).
 * Internal flash uses 512-byte pages and 8 KiB erase sectors on this device.
 * The application region is not erased or written until the staged image passes CRC32.
 * @{
 */

/** Bootloader and vector table base (this firmware image). */
#define BOOTLOADER_ADDR 0x00400000U

/** Application vector table and firmware base. */
#define APP_ADDR 0x00410000U

/** Staged OTA image slot (internal flash). */
#define OTA_SLOT_ADDR 0x004F0000U

/** First address not part of the OTA slot (metadata lies below this in the map). */
#define OTA_SLOT_END 0x005FF000U

/** Base address of the OTA metadata record in internal flash. */
#define META_ADDR 0x005FF000U

/** Magic value in ota_metadata_t::valid meaning a pending update. */
#define OTA_MAGIC 0xDEADBEEFU

/**
 * @brief OTA metadata stored at #META_ADDR (must match the application writer).
 */
typedef struct
{
    uint32_t valid;      /**< 0xDEADBEEF (#OTA_MAGIC) means an update is pending. */
    uint32_t image_addr; /**< Source address of the staged image (expected #OTA_SLOT_ADDR). */
    uint32_t size;       /**< Firmware length in bytes (CRC covers this many bytes). */
    uint32_t crc;        /**< Expected CRC32 of the image (see crc32_compute()). */
} ota_metadata_t;

/**
 * @brief True if metadata at #META_ADDR indicates a valid pending update.
 * @return `true` if #OTA_MAGIC is set and layout constraints pass; otherwise `false`.
 */
bool ota_update_available(void);

/**
 * @brief Verify the staged image using CRC32 over @a meta->size bytes at @a meta->image_addr.
 * @param[in] meta Metadata (caller must ensure it matches flash if read separately).
 * @return `true` if bounds checks pass and CRC matches @a meta->crc; otherwise `false`.
 * @pre @a meta is non-NULL and consistent with flash when used after a memcpy from #META_ADDR.
 */
bool ota_verify_image(const ota_metadata_t *meta);

/**
 * @brief Copy the verified image from the OTA slot into the application region.
 * @param[in] meta Metadata describing the image (must already pass ota_verify_image()).
 * @return `true` on success; `false` if verification fails or any flash operation fails.
 * @details Erases 8 KiB sectors as needed, then programs 512-byte pages. Pads the last page
 *          with 0xFF. Does not modify the application if verification fails.
 */
bool ota_copy_image(const ota_metadata_t *meta);

/**
 * @brief Clear OTA metadata after a successful copy (sector read–modify–write at #META_ADDR).
 * @details Invalidates the metadata sector and reprograms it with zeros for the slot
 *          containing #META_ADDR.
 */
void ota_clear_metadata(void);

/**
 * @brief Disable interrupts, rebase VTOR, set MSP, and branch to the application reset handler.
 * @details Reads stack pointer and reset vector from #APP_ADDR. Does not return on success.
 */
void jump_to_application(void);

/** @} */

#endif /* OTA_BOOTLOADER_H */
