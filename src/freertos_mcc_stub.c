/**
 * @file freertos_mcc_stub.c
 * @ingroup samv71_ota_bootloader
 * @brief Stubs for FreeRTOS vector symbols required by Microchip MCC `interrupts.c`.
 *
 * @details The MCC exception table references `vPortSVCHandler` and `xPortPendSVHandler`.
 *          This bootloader does not start FreeRTOS; these handlers are never expected to run.
 */

/**
 * @brief FreeRTOS SVC handler slot (unused in this bootloader).
 * @details Loops forever if ever entered.
 */
void vPortSVCHandler(void)
{
    while (1)
    {
    }
}

/**
 * @brief FreeRTOS PendSV handler slot (unused in this bootloader).
 * @details Loops forever if ever entered.
 */
void xPortPendSVHandler(void)
{
    while (1)
    {
    }
}
