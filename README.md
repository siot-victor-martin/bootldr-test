# SAM V71 OTA bootloader

Minimal second-stage bootloader for **ATSAMV71Q21B** (Cortex-M7) on the **SAM E70/V71 Xplained Ultra**–style devkit (`LIBHAL_RTOS_BOARD=devkit`). It uses **libhal-rtos** only as a **dependency** (FetchContent): internal flash is programmed through the **Microchip MCC EFC PLIB** (`EFC_*` in the fetched tree), not a separate `HAL_Flash` API.

## Flash map

| Region           | Address     | Notes                                      |
|------------------|-------------|--------------------------------------------|
| Bootloader       | `0x00400000`| This image; linker ROM length **64 KiB**   |
| Application      | `0x00410000`| Built and flashed from another project     |
| OTA slot         | `0x004F0000`| Staged firmware image                      |
| OTA metadata     | `0x005FF000`| `ota_metadata_t` (16 bytes, see header)    |

Constants are defined in [`include/ota_bootloader.h`](include/ota_bootloader.h).

## Behaviour

1. `SYS_Initialize()` from libhal-rtos MCC (clocks, EFC, NVIC, etc.).
2. If metadata at `META_ADDR` has `valid == 0xDEADBEEF` and fields are consistent:
   - CRC-32 (Ethernet polynomial, same as `HAL_SafeStruct` in libhal-rtos) over `size` bytes at `image_addr`.
   - On match: erase/program the application region with `EFC_SectorErase` / `EFC_PageWrite`, then clear metadata (sector read–modify–write).
3. Disable interrupts, invalidate I-cache, set MSP, `SCB->VTOR = APP_ADDR`, jump to the application reset handler.

The application firmware must be linked for **`ROM_ORIGIN = 0x00410000`** (see [`samv71q21b_flash.ld`](samv71q21b_flash.ld) as a reference for a full-size app, or override with `-Wl,--defsym=...`).

## Build

Requires `arm-none-eabi-gcc` and SSH access to clone **libhal-rtos** (see [`dependencies.cmake`](dependencies.cmake)). Optional: [`.local_dependencies.cmake`](.local_dependencies.cmake.example) to use a local checkout.

```bash
cmake -B build -DLIBHAL_RTOS_BOARD=devkit -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

Outputs:

- `build/samv71-bootloader.elf`
- `build/samv71-bootloader.bin`

## Flashing

Program the **bootloader** at `0x00400000` and the **application** at `0x00410000` (e.g. `edbg` or your usual tool).

## Implementation notes

- **FreeRTOS vectors**: MCC `interrupts.c` references `vPortSVCHandler` / `xPortPendSVHandler`. This repo does not start the RTOS; stubs are in [`src/freertos_mcc_stub.c`](src/freertos_mcc_stub.c).
- **Internal flash**: [`src/ota_bootloader.c`](src/ota_bootloader.c) includes `plib_efc.h` / `device.h` from the dependency include paths pulled in via `libhal-rtos-thirdparty`.
- **Linker**: [`samv71q21b_boot.ld`](samv71q21b_boot.ld) limits ROM to **64 KiB** so the bootloader cannot overlap the application.

## Documentation

If Doxygen is installed:

```bash
cmake --build build --target docs
```

## Version header

[`include/version.h`](include/version.h) is updated by the release job in CI for tagged releases on `main`.
