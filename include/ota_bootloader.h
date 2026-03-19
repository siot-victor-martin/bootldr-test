/**
 * OTA bootloader: fixed flash layout and public API.
 */

#ifndef OTA_BOOTLOADER_H
#define OTA_BOOTLOADER_H

#include <stdbool.h>
#include <stdint.h>

/** Bootloader and vector table base (this image). */
#define BOOTLOADER_ADDR 0x00400000U

/** Application vector table and firmware base. */
#define APP_ADDR 0x00410000U

/** Staged OTA image slot (internal flash). */
#define OTA_SLOT_ADDR 0x004F0000U

/** First address not part of the OTA slot (metadata below this in the map). */
#define OTA_SLOT_END 0x005FF000U

/** OTA metadata record (must match writer in the application). */
#define META_ADDR 0x005FF000U

#define OTA_MAGIC 0xDEADBEEFU

typedef struct
{
    uint32_t valid;
    uint32_t image_addr;
    uint32_t size;
    uint32_t crc;
} ota_metadata_t;

bool ota_update_available(void);

bool ota_verify_image(const ota_metadata_t *meta);

bool ota_copy_image(const ota_metadata_t *meta);

void ota_clear_metadata(void);

void jump_to_application(void);

#endif /* OTA_BOOTLOADER_H */
