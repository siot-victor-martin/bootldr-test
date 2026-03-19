/**
 * SAM V71 OTA bootloader entry: board init (libhal-rtos / MCC), optional install, chain-load app.
 */

#include "ota_bootloader.h"

#include <string.h>

void SYS_Initialize(void *data);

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
