/**
 * FreeRTOS port symbols referenced by Microchip MCC exception_table (interrupts.c).
 * This bootloader does not use the RTOS; provide minimal definitions for the linker.
 */

void vPortSVCHandler(void)
{
    while (1)
    {
    }
}

void xPortPendSVHandler(void)
{
    while (1)
    {
    }
}
