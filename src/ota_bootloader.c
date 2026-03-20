/**
 * @file ota_bootloader.c
 * @ingroup samv71_ota_bootloader
 * @brief OTA install using Microchip EFC PLIB from libhal-rtos (MCC third-party).
 */

#include "ota_bootloader.h"

#include "crc32.h"

#include <string.h>

#include "device.h"
#include "plib_efc.h"

/** Sector-sized buffer for metadata clear (read–modify–write). */
static uint8_t g_sector_buffer[EFC_SECTORSIZE] __attribute__((aligned(4)));

/**
 * @internal
 * @brief Wait until the EFC reports idle and check for lock/flash errors in FSR.
 * @return `true` if the controller is ready without FLOCKE/FLERR; otherwise `false`.
 */
static bool efc_wait_idle(void)
{
    while (EFC_IsBusy())
    {
    }

    uint32_t fsr = EFC_REGS->EEFC_FSR;
    if ((fsr & (EEFC_FSR_FLOCKE_Msk | EEFC_FSR_FLERR_Msk)) != 0U)
    {
        return false;
    }

    return true;
}

/**
 * @internal
 * @brief Align @a v up to a power-of-two @a align boundary.
 * @param[in] v Value to round up.
 * @param[in] align Alignment (must be a power of two).
 * @return Rounded value.
 */
static uint32_t round_up_u32(uint32_t v, uint32_t align)
{
    return (v + align - 1U) & ~(align - 1U);
}

/**
 * @internal
 * @brief Validate metadata fields and that programmed range fits the flash map.
 * @param[in] meta Candidate metadata.
 * @return `true` if `valid`, addresses, and sizes are consistent with the linker map.
 */
static bool meta_bounds_ok(const ota_metadata_t *meta)
{
    if (meta->valid != OTA_MAGIC)
    {
        return false;
    }
    if (meta->size == 0U)
    {
        return false;
    }
    if (meta->image_addr != OTA_SLOT_ADDR)
    {
        return false;
    }
    if (meta->size > (OTA_SLOT_END - OTA_SLOT_ADDR))
    {
        return false;
    }

    uint32_t program_len = round_up_u32(meta->size, (uint32_t)EFC_PAGESIZE);
    if (program_len > (OTA_SLOT_END - OTA_SLOT_ADDR))
    {
        return false;
    }
    if ((APP_ADDR + program_len) > OTA_SLOT_ADDR)
    {
        return false;
    }

    return true;
}

/**
 * @brief Implements ota_update_available(); see ota_bootloader.h for the contract.
 */
bool ota_update_available(void)
{
    ota_metadata_t m;
    memcpy(&m, (const void *)META_ADDR, sizeof(m));
    return (m.valid == OTA_MAGIC) && meta_bounds_ok(&m);
}

/**
 * @brief Implements ota_verify_image(); see ota_bootloader.h for the contract.
 */
bool ota_verify_image(const ota_metadata_t *meta)
{
    if (!meta_bounds_ok(meta))
    {
        return false;
    }

    uint32_t c = crc32_compute((const uint8_t *)(uintptr_t)meta->image_addr, meta->size);
    return (c == meta->crc);
}

/**
 * @internal
 * @brief Program one 512-byte page at @a dst from @a src for @a nbytes (rest 0xFF).
 * @param[in] dst Destination flash address (page-aligned).
 * @param[in] src Source bytes (may be fewer than a page for the tail).
 * @param[in] nbytes Bytes to copy from @a src (0 means all 0xFF).
 * @return `true` on success.
 */
static bool program_page_from_source(uint32_t dst, const uint8_t *src, uint32_t nbytes)
{
    uint32_t words[EFC_PAGESIZE / 4U];

    memset(words, 0xFF, sizeof(words));
    memcpy(words, src, nbytes);

    EFC_RegionUnlock(dst);
    if (!EFC_PageWrite(words, dst))
    {
        return false;
    }

    return efc_wait_idle();
}

/**
 * @brief Implements ota_copy_image(); see ota_bootloader.h for the contract.
 */
bool ota_copy_image(const ota_metadata_t *meta)
{
    if (!meta_bounds_ok(meta) || !ota_verify_image(meta))
    {
        return false;
    }

    uint32_t program_len = round_up_u32(meta->size, (uint32_t)EFC_PAGESIZE);

    for (uint32_t off = 0U; off < program_len; off += (uint32_t)EFC_PAGESIZE)
    {
        uint32_t dst = APP_ADDR + off;
        uint32_t sector_base = dst & ~((uint32_t)EFC_SECTORSIZE - 1U);

        if (dst == sector_base)
        {
            EFC_RegionUnlock(sector_base);
            if (!EFC_SectorErase(sector_base))
            {
                return false;
            }
            if (!efc_wait_idle())
            {
                return false;
            }
        }

        uint32_t chunk;
        const uint8_t *src;

        if (off >= meta->size)
        {
            chunk = 0U;
            src = (const uint8_t *)(uintptr_t)meta->image_addr;
        }
        else if ((meta->size - off) < (uint32_t)EFC_PAGESIZE)
        {
            chunk = meta->size - off;
            src = (const uint8_t *)(uintptr_t)(meta->image_addr + off);
        }
        else
        {
            chunk = (uint32_t)EFC_PAGESIZE;
            src = (const uint8_t *)(uintptr_t)(meta->image_addr + off);
        }

        if (!program_page_from_source(dst, src, chunk))
        {
            return false;
        }
    }

    SCB_InvalidateICache();
    __DSB();
    __ISB();

    return true;
}

/**
 * @brief Implements ota_clear_metadata(); see ota_bootloader.h for the contract.
 */
void ota_clear_metadata(void)
{
    const uint32_t sector_base = META_ADDR & ~((uint32_t)EFC_SECTORSIZE - 1U);

    memcpy(g_sector_buffer, (const void *)(uintptr_t)sector_base, (size_t)EFC_SECTORSIZE);

    ota_metadata_t *slot = (ota_metadata_t *)(void *)(g_sector_buffer + (META_ADDR - sector_base));
    memset(slot, 0, sizeof(*slot));

    EFC_RegionUnlock(sector_base);
    if (!EFC_SectorErase(sector_base))
    {
        return;
    }
    if (!efc_wait_idle())
    {
        return;
    }

    for (uint32_t off = 0U; off < (uint32_t)EFC_SECTORSIZE; off += (uint32_t)EFC_PAGESIZE)
    {
        uint32_t *page = (uint32_t *)(void *)(g_sector_buffer + off);
        uint32_t addr = sector_base + off;

        EFC_RegionUnlock(addr);
        if (!EFC_PageWrite(page, addr))
        {
            return;
        }
        if (!efc_wait_idle())
        {
            return;
        }
    }

    SCB_InvalidateICache();
    __DSB();
    __ISB();
}

/**
 * @brief Implements jump_to_application(); see ota_bootloader.h for the contract.
 */
void jump_to_application(void)
{
    __disable_irq();

    uint32_t sp = *(volatile uint32_t *)(uintptr_t)APP_ADDR;
    uint32_t reset_handler = *(volatile uint32_t *)(uintptr_t)(APP_ADDR + 4U);

    SCB_InvalidateICache();
    __DSB();
    __ISB();

    __set_MSP(sp);
    SCB->VTOR = APP_ADDR & SCB_VTOR_TBLOFF_Msk;
    __DSB();
    __ISB();

    void (*app_reset)(void) = (void (*)(void))(uintptr_t)reset_handler;
    app_reset();

    while (1)
    {
    }
}
