/**
 * @file main.c
 * @ingroup samv71_ota_bootloader
 * @brief Boot entry: MCC system init, optional OTA install, chain-load application.
 */

#include "ota_bootloader.h"

#include <string.h>

/** @brief Board and peripheral initialization from libhal-rtos MCC (see `initialization.c`). */
void SYS_Initialize(void *data);

/**
 * @brief Bootloader entry point.
 * @return Zero if control ever returns (should not happen after jump_to_application()).
 * @details Calls SYS_Initialize(), optionally runs OTA copy when metadata requests it,
 *          then always calls jump_to_application().
 */
int main(void)
{
    SYS_Initialize(NULL);

    if (ota_update_available())
    {
        ota_metadata_t meta;
        memcpy(&meta, (const void *)(uintptr_t)META_ADDR, sizeof(meta));

        if (ota_verify_image(&meta) && ota_copy_image(&meta))
        {
            ota_clear_metadata();
        }
    }

    jump_to_application();

    return 0;
}
