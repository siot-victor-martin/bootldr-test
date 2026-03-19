/*
 * GCC startup file for ATSAMV71Q21B
 *
 * Copyright (c) 2025 Microchip Technology Inc.  and its subsidiaries.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *   https://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 */

#include <stdint.h>

#include "HAL_Console.h"

/*
 *   STARTUP CODE
 *
 */

#define __I     volatile const       /*!< Defines 'read only' permissions */

#define __O     volatile             /*!< Defines 'write only' permissions */
#define __IO    volatile             /*!< Defines 'read / write' permissions */

/* following defines should be used for structure members */
#define __IM     volatile const      /*! Defines 'read only' structure member permissions */
#define __OM     volatile            /*! Defines 'write only' structure member permissions */
#define __IOM    volatile            /*! Defines 'read / write' structure member permissions */

typedef struct
{
    __IM uint32_t CPUID;       /*!< Offset: 0x000 (R/ )  CPUID Base Register */
    __IOM uint32_t ICSR;       /*!< Offset: 0x004 (R/W)  Interrupt Control and State Register */
    __IOM uint32_t VTOR;       /*!< Offset: 0x008 (R/W)  Vector Table Offset Register */
    __IOM uint32_t AIRCR;      /*!< Offset: 0x00C (R/W)  Application Interrupt and Reset Control Register */
    __IOM uint32_t SCR;        /*!< Offset: 0x010 (R/W)  System Control Register */
    __IOM uint32_t CCR;        /*!< Offset: 0x014 (R/W)  Configuration Control Register */
    __IOM uint8_t SHPR[12U];   /*!< Offset: 0x018 (R/W)  System Handlers Priority Registers (4-7, 8-11, 12-15) */
    __IOM uint32_t SHCSR;      /*!< Offset: 0x024 (R/W)  System Handler Control and State Register */
    __IOM uint32_t CFSR;       /*!< Offset: 0x028 (R/W)  Configurable Fault Status Register */
    __IOM uint32_t HFSR;       /*!< Offset: 0x02C (R/W)  HardFault Status Register */
    __IOM uint32_t DFSR;       /*!< Offset: 0x030 (R/W)  Debug Fault Status Register */
    __IOM uint32_t MMFAR;      /*!< Offset: 0x034 (R/W)  MemManage Fault Address Register */
    __IOM uint32_t BFAR;       /*!< Offset: 0x038 (R/W)  BusFault Address Register */
    __IOM uint32_t AFSR;       /*!< Offset: 0x03C (R/W)  Auxiliary Fault Status Register */
    __IM uint32_t ID_PFR[2U];  /*!< Offset: 0x040 (R/ )  Processor Feature Register */
    __IM uint32_t ID_DFR;      /*!< Offset: 0x048 (R/ )  Debug Feature Register */
    __IM uint32_t ID_AFR;      /*!< Offset: 0x04C (R/ )  Auxiliary Feature Register */
    __IM uint32_t ID_MFR[4U];  /*!< Offset: 0x050 (R/ )  Memory Model Feature Register */
    __IM uint32_t ID_ISAR[5U]; /*!< Offset: 0x060 (R/ )  Instruction Set Attributes Register */
    uint32_t RESERVED0[1U];
    __IM uint32_t CLIDR;   /*!< Offset: 0x078 (R/ )  Cache Level ID register */
    __IM uint32_t CTR;     /*!< Offset: 0x07C (R/ )  Cache Type register */
    __IM uint32_t CCSIDR;  /*!< Offset: 0x080 (R/ )  Cache Size ID Register */
    __IOM uint32_t CSSELR; /*!< Offset: 0x084 (R/W)  Cache Size Selection Register */
    __IOM uint32_t CPACR;  /*!< Offset: 0x088 (R/W)  Coprocessor Access Control Register */
    uint32_t RESERVED3[93U];
    __OM uint32_t STIR; /*!< Offset: 0x200 ( /W)  Software Triggered Interrupt Register */
    uint32_t RESERVED4[15U];
    __IM uint32_t MVFR0; /*!< Offset: 0x240 (R/ )  Media and VFP Feature Register 0 */
    __IM uint32_t MVFR1; /*!< Offset: 0x244 (R/ )  Media and VFP Feature Register 1 */
    __IM uint32_t MVFR2; /*!< Offset: 0x248 (R/ )  Media and VFP Feature Register 2 */
    uint32_t RESERVED5[1U];
    __OM uint32_t ICIALLU; /*!< Offset: 0x250 ( /W)  I-Cache Invalidate All to PoU */
    uint32_t RESERVED6[1U];
    __OM uint32_t ICIMVAU;  /*!< Offset: 0x258 ( /W)  I-Cache Invalidate by MVA to PoU */
    __OM uint32_t DCIMVAC;  /*!< Offset: 0x25C ( /W)  D-Cache Invalidate by MVA to PoC */
    __OM uint32_t DCISW;    /*!< Offset: 0x260 ( /W)  D-Cache Invalidate by Set-way */
    __OM uint32_t DCCMVAU;  /*!< Offset: 0x264 ( /W)  D-Cache Clean by MVA to PoU */
    __OM uint32_t DCCMVAC;  /*!< Offset: 0x268 ( /W)  D-Cache Clean by MVA to PoC */
    __OM uint32_t DCCSW;    /*!< Offset: 0x26C ( /W)  D-Cache Clean by Set-way */
    __OM uint32_t DCCIMVAC; /*!< Offset: 0x270 ( /W)  D-Cache Clean and Invalidate by MVA to PoC */
    __OM uint32_t DCCISW;   /*!< Offset: 0x274 ( /W)  D-Cache Clean and Invalidate by Set-way */
    __OM uint32_t BPIALL;   /*!< Offset: 0x278 ( /W)  Branch Predictor Invalidate All */
    uint32_t RESERVED7[5U];
    __IOM uint32_t ITCMCR; /*!< Offset: 0x290 (R/W)  Instruction Tightly-Coupled Memory Control Register */
    __IOM uint32_t DTCMCR; /*!< Offset: 0x294 (R/W)  Data Tightly-Coupled Memory Control Registers */
    __IOM uint32_t AHBPCR; /*!< Offset: 0x298 (R/W)  AHBP Control Register */
    __IOM uint32_t CACR;   /*!< Offset: 0x29C (R/W)  L1 Cache Control Register */
    __IOM uint32_t AHBSCR; /*!< Offset: 0x2A0 (R/W)  AHB Slave Control Register */
    uint32_t RESERVED8[1U];
    __IOM uint32_t ABFSR; /*!< Offset: 0x2A8 (R/W)  Auxiliary Bus Fault Status Register */
} SCB_Type;

#define SCS_BASE            (0xE000E000UL)                            /*!< System Control Space Base Address */
#define ITM_BASE            (0xE0000000UL)                            /*!< ITM Base Address */
#define DWT_BASE            (0xE0001000UL)                            /*!< DWT Base Address */
#define TPIU_BASE           (0xE0040000UL)                            /*!< TPIU Base Address */
#define DCB_BASE            (0xE000EDF0UL)                            /*!< Core Debug Base Address */
#define SysTick_BASE        (SCS_BASE +  0x0010UL)                    /*!< SysTick Base Address */
#define NVIC_BASE           (SCS_BASE +  0x0100UL)                    /*!< NVIC Base Address */
#define SCB_BASE            (SCS_BASE +  0x0D00UL)                    /*!< System Control Block Base Address */

#define SCB                 ((SCB_Type       *)     SCB_BASE      )   /*!< SCB configuration struct */

/* SCB Vector Table Offset Register Definitions */
#define SCB_VTOR_TBLOFF_Pos                 7U                                            /*!< SCB VTOR: TBLOFF Position */
#define SCB_VTOR_TBLOFF_Msk                (0x1FFFFFFUL << SCB_VTOR_TBLOFF_Pos)

/* Initialize segments */
extern uint32_t _sfixed;
extern uint32_t _efixed;
extern uint32_t _etext;
extern uint32_t _srelocate;
extern uint32_t _erelocate;
extern uint32_t _szero;
extern uint32_t _ezero;
extern uint32_t _sstack;
extern uint32_t _estack;

/* Optional application-provided functions */
extern void __attribute__((weak, long_call)) _on_reset(void);
extern void __attribute__((weak, long_call)) _on_bootstrap(void);
extern void __attribute__((weak, long_call)) _on_exit(void);

/** \cond DOXYGEN_SHOULD_SKIP_THIS */
int main(void);
/** \endcond */

void __libc_init_array(void);

/* Reset handler */
void Reset_Handler(void);

/**
 * \brief This is the code that gets called on processor reset.
 * To initialize the device, and call the main() routine.
 */
void Reset_Handler(void)
{
    uint32_t *pSrc, *pDest;

    /* Initialize the relocate segment */
    pSrc = &_etext;
    pDest = &_srelocate;

    if (pSrc != pDest)
    {
        for (; pDest < &_erelocate;)
        {
            *pDest++ = *pSrc++;
        }
    }

    /* Clear the zero segment */
    for (pDest = &_szero; pDest < &_ezero;)
    {
        *pDest++ = 0;
    }

    /* Set the vector table base address */
    pSrc = (uint32_t *)&_sfixed;
    SCB->VTOR = ((uint32_t)pSrc & SCB_VTOR_TBLOFF_Msk);

    /* Call the optional application-provided _on_reset() function. */
    if (_on_reset)
    {
        _on_reset();
    }

    // Enable FPU
    SCB->CPACR |= ((3UL << 10 * 2) | /* set CP10 Full Access               */
                   (3UL << 11 * 2)); /* set CP11 Full Access               */

    /* Initialize the C library */
    __libc_init_array();

    /* Call the optional application-provided _on_bootstrap() function. */
    if (_on_bootstrap)
    {
        _on_bootstrap();
    }

    /* Branch to main function */
    main();

    /* Call the optional application-provided _on_exit() function. */
    if (_on_exit)
    {
        _on_exit();
    }
    else
    {
        /* Infinite loop */
        while (1)
            ;
    }
}

void my_HardFault_Handler(uint32_t *stack);

__attribute__((optimize("O0"))) void my_HardFault_Handler(uint32_t *stack)
{
    *(volatile uint32_t *)(0x400e1200 + 0x10) = (1UL << 9);  // LED1 ENABLE
    *(volatile uint32_t *)(0x400e1200 + 0x34) = (1UL << 9);  // LED1 ON
    *(volatile uint32_t *)(0x400e1200 + 0x10) = (1UL << 23); // LED0 ENABLE
    *(volatile uint32_t *)(0x400e0e00 + 0x30) = (1UL << 23); // LED0 OFF

    printf_blocking("Error Handler\r\n");
    printf_blocking("SCB->HFSR = 0x%08lx\r\n", (uint32_t)SCB->HFSR);
    printf_blocking("SCB->CFSR = 0x%08lx\r\n", (uint32_t)SCB->CFSR);

    if ((SCB->HFSR & (1 << 30)) != 0)
    {
        printf_blocking("Forced Hard Fault\r\n");
        printf_blocking("SCB->CFSR = 0x%08lx\r\n", SCB->CFSR);

        if ((SCB->CFSR & 0x02000000) != 0)
        {
            printf_blocking("Divide by zero\r\n");
        }
        if ((SCB->CFSR & 0x01000000) != 0)
        {
            printf_blocking("Unaligned\r\n");
        }
        if ((SCB->CFSR & 0x00010000) != 0)
        {
            printf_blocking("Undefined\r\n");
        }
        if ((SCB->CFSR & 0x00020000) != 0)
        {
            printf_blocking("Invalid State\r\n");
        }
        if ((SCB->CFSR & 0x00040000) != 0)
        {
            printf_blocking("Invalid PC\r\n");
        }
        if ((SCB->CFSR & 0x00080000) != 0)
        {
            printf_blocking("No Coprocessor\r\n");
        }
        if ((SCB->CFSR & 0x00000200) != 0)
        {
            printf_blocking("Imprecise data bus error\r\n");
        }
        if ((SCB->CFSR & 0x00000400) != 0)
        {
            printf_blocking("Precise data bus error\r\n");
        }
    }

    if ((SCB->CFSR & 0x00008000) != 0)
    {
        printf_blocking("SCB->BFAR = 0x%08lx\r\n", SCB->BFAR);
    }

    if ((SCB->HFSR & (1 << 1)) != 0)
    {
        printf_blocking("Vector table read error\r\n");
    }
    printf_blocking("sp = 0x%08lX\r\n", (uint32_t)stack);
    printf_blocking("r0 = 0x%08lX\r\n", stack[0]);
    printf_blocking("r1 = 0x%08lX\r\n", stack[1]);
    printf_blocking("r2 = 0x%08lX\r\n", stack[2]);
    printf_blocking("r3 = 0x%08lX\r\n", stack[3]);
    printf_blocking("r12 = 0x%08lX\r\n", stack[4]);
    printf_blocking("lr = 0x%08lX\r\n", stack[5]);
    printf_blocking("pc = 0x%08lX\r\n", stack[6]);
    printf_blocking("psr = 0x%08lX\r\n", stack[7]);

    while (1)
    {
        *(volatile uint32_t *)(0x400e1200 + 0x34) = (1UL << 9); // LED1 ON
        for (volatile int i = 0; i < 1000000; i++)
            ;
        *(volatile uint32_t *)(0x400e1200 + 0x30) = (1UL << 9); // LED1 OFF
        for (volatile int i = 0; i < 1000000; i++)
            ;
    }
}

__attribute__((naked)) void HardFault_Handler(void)
{
    __asm volatile("tst lr, #4                                    \n"
                   "ite eq                                        \n"
                   "mrseq r0, msp                                 \n"
                   "mrsne r0, psp                                 \n"
                   "mov  r1, lr                                   \n"
                   "b my_HardFault_Handler\n");
}

__attribute__((naked)) void UsageFault_Handler(void)
{
    __asm volatile("tst lr, #4                                    \n"
                   "ite eq                                        \n"
                   "mrseq r0, msp                                 \n"
                   "mrsne r0, psp                                 \n"
                   "mov  r1, lr                                   \n"
                   "b my_HardFault_Handler\n");
}
__attribute__((naked)) void BusFault_Handler(void)
{
    __asm volatile("tst lr, #4                                    \n"
                   "ite eq                                        \n"
                   "mrseq r0, msp                                 \n"
                   "mrsne r0, psp                                 \n"
                   "mov  r1, lr                                   \n"
                   "b my_HardFault_Handler\n");
}

__attribute__((naked)) void NonMaskableInt_Handler(void)
{
    __asm volatile("tst lr, #4                                    \n"
                   "ite eq                                        \n"
                   "mrseq r0, msp                                 \n"
                   "mrsne r0, psp                                 \n"
                   "mov  r1, lr                                   \n"
                   "b my_HardFault_Handler\n");
}

__attribute__((naked)) void MemoryManagement_Handler(void)
{
    __asm volatile("tst lr, #4                                    \n"
                   "ite eq                                        \n"
                   "mrseq r0, msp                                 \n"
                   "mrsne r0, psp                                 \n"
                   "mov  r1, lr                                   \n"
                   "b my_HardFault_Handler\n");
}

__attribute__((naked)) void DebugMonitor_Handler(void)
{
    __asm volatile("tst lr, #4                                    \n"
                   "ite eq                                        \n"
                   "mrseq r0, msp                                 \n"
                   "mrsne r0, psp                                 \n"
                   "mov  r1, lr                                   \n"
                   "b my_HardFault_Handler\n");
}

/*
 *   INTERRUPTS
 *
 */

/* Function pointer type for vector handlers */
typedef void (*pfn_handler_t)(void);

/* Structure defining device vector types */
typedef struct H3DeviceVectorsTag
{
    /* Stack pointer */
    uint32_t *pvStack;

    /* CORTEX-M7 handlers */
    pfn_handler_t pfnReset_Handler;          /* -15 Reset Vector, invoked on Power up and warm reset */
    pfn_handler_t pfnNonMaskableInt_Handler; /* -14 Non maskable Interrupt, cannot be stopped or preempted */
    pfn_handler_t pfnHardFault_Handler;      /* -13 Hard Fault, all classes of Fault */
    pfn_handler_t
        pfnMemoryManagement_Handler; /* -12 Memory Management, MPU mismatch, including Access Violation and No Match */
    pfn_handler_t
        pfnBusFault_Handler; /* -11 Bus Fault, Pre-Fetch-, Memory Access Fault, other address/memory related Fault */
    pfn_handler_t pfnUsageFault_Handler; /* -10 Usage Fault, i.e. Undef Instruction, Illegal State Transition */
    pfn_handler_t pfnReservedC9;
    pfn_handler_t pfnReservedC8;
    pfn_handler_t pfnReservedC7;
    pfn_handler_t pfnReservedC6;
    pfn_handler_t pfnSVCall_Handler;       /* -5 System Service Call via SVC instruction */
    pfn_handler_t pfnDebugMonitor_Handler; /* -4 Debug Monitor */
    pfn_handler_t pfnReservedC3;
    pfn_handler_t pfnPendSV_Handler;  /* -2 Pendable request for system service */
    pfn_handler_t pfnSysTick_Handler; /* -1 System Tick Timer */

    /* Peripheral handlers */
    pfn_handler_t pfnSUPC_Handler;  /* 0 Supply Controller */
    pfn_handler_t pfnRSTC_Handler;  /* 1 Reset Controller */
    pfn_handler_t pfnRTC_Handler;   /* 2 Real Time Clock */
    pfn_handler_t pfnRTT_Handler;   /* 3 Real Time Timer */
    pfn_handler_t pfnWDT_Handler;   /* 4 Watchdog Timer */
    pfn_handler_t pfnPMC_Handler;   /* 5 Power Management Controller */
    pfn_handler_t pfnEFC_Handler;   /* 6 Enhanced Embedded Flash Controller */
    pfn_handler_t pfnUART0_Handler; /* 7 UART 0 */
    pfn_handler_t pfnUART1_Handler; /* 8 UART 1 */
    pfn_handler_t pfnReserved9;
    pfn_handler_t pfnPIOA_Handler;       /* 10 Parallel I/O Controller A */
    pfn_handler_t pfnPIOB_Handler;       /* 11 Parallel I/O Controller B */
    pfn_handler_t pfnPIOC_Handler;       /* 12 Parallel I/O Controller C */
    pfn_handler_t pfnUSART0_Handler;     /* 13 USART 0 */
    pfn_handler_t pfnUSART1_Handler;     /* 14 USART 1 */
    pfn_handler_t pfnUSART2_Handler;     /* 15 USART 2 */
    pfn_handler_t pfnPIOD_Handler;       /* 16 Parallel I/O Controller D */
    pfn_handler_t pfnPIOE_Handler;       /* 17 Parallel I/O Controller E */
    pfn_handler_t pfnHSMCI_Handler;      /* 18 Multimedia Card Interface */
    pfn_handler_t pfnTWIHS0_Handler;     /* 19 Two Wire Interface 0 HS */
    pfn_handler_t pfnTWIHS1_Handler;     /* 20 Two Wire Interface 1 HS */
    pfn_handler_t pfnSPI0_Handler;       /* 21 Serial Peripheral Interface 0 */
    pfn_handler_t pfnSSC_Handler;        /* 22 Synchronous Serial Controller */
    pfn_handler_t pfnTC0_CH0_Handler;    /* 23 Timer/Counter 0 Channel 0 */
    pfn_handler_t pfnTC0_CH1_Handler;    /* 24 Timer/Counter 0 Channel 1 */
    pfn_handler_t pfnTC0_CH2_Handler;    /* 25 Timer/Counter 0 Channel 2 */
    pfn_handler_t pfnTC1_CH0_Handler;    /* 26 Timer/Counter 1 Channel 0 */
    pfn_handler_t pfnTC1_CH1_Handler;    /* 27 Timer/Counter 1 Channel 1 */
    pfn_handler_t pfnTC1_CH2_Handler;    /* 28 Timer/Counter 1 Channel 2 */
    pfn_handler_t pfnAFEC0_Handler;      /* 29 Analog Front End 0 */
    pfn_handler_t pfnDACC_Handler;       /* 30 Digital To Analog Converter */
    pfn_handler_t pfnPWM0_Handler;       /* 31 Pulse Width Modulation 0 */
    pfn_handler_t pfnICM_Handler;        /* 32 Integrity Check Monitor */
    pfn_handler_t pfnACC_Handler;        /* 33 Analog Comparator */
    pfn_handler_t pfnUSBHS_Handler;      /* 34 USB Host / Device Controller */
    pfn_handler_t pfnMCAN0_INT0_Handler; /* 35 MCAN Controller 0 Interrupt 0 */
    pfn_handler_t pfnMCAN0_INT1_Handler; /* 36 MCAN Controller 0 Interrupt 1 */
    pfn_handler_t pfnMCAN1_INT0_Handler; /* 37 MCAN Controller 1 Interrupt 0 */
    pfn_handler_t pfnMCAN1_INT1_Handler; /* 38 MCAN Controller 1 Interrupt 1 */
    pfn_handler_t pfnGMAC_Handler;       /* 39 Ethernet MAC */
    pfn_handler_t pfnAFEC1_Handler;      /* 40 Analog Front End 1 */
    pfn_handler_t pfnTWIHS2_Handler;     /* 41 Two Wire Interface 2 HS */
    pfn_handler_t pfnSPI1_Handler;       /* 42 Serial Peripheral Interface 1 */
    pfn_handler_t pfnQSPI_Handler;       /* 43 Quad I/O Serial Peripheral Interface */
    pfn_handler_t pfnUART2_Handler;      /* 44 UART 2 */
    pfn_handler_t pfnUART3_Handler;      /* 45 UART 3 */
    pfn_handler_t pfnUART4_Handler;      /* 46 UART 4 */
    pfn_handler_t pfnTC2_CH0_Handler;    /* 47 Timer/Counter 2 Channel 0 */
    pfn_handler_t pfnTC2_CH1_Handler;    /* 48 Timer/Counter 2 Channel 1 */
    pfn_handler_t pfnTC2_CH2_Handler;    /* 49 Timer/Counter 2 Channel 2 */
    pfn_handler_t pfnTC3_CH0_Handler;    /* 50 Timer/Counter 3 Channel 0 */
    pfn_handler_t pfnTC3_CH1_Handler;    /* 51 Timer/Counter 3 Channel 1 */
    pfn_handler_t pfnTC3_CH2_Handler;    /* 52 Timer/Counter 3 Channel 2 */
    pfn_handler_t pfnMLB_Handler;        /* 53 MediaLB */
    pfn_handler_t pfnReserved54;
    pfn_handler_t pfnReserved55;
    pfn_handler_t pfnAES_Handler;   /* 56 AES */
    pfn_handler_t pfnTRNG_Handler;  /* 57 True Random Generator */
    pfn_handler_t pfnXDMAC_Handler; /* 58 DMA */
    pfn_handler_t pfnISI_Handler;   /* 59 Camera Interface */
    pfn_handler_t pfnPWM1_Handler;  /* 60 Pulse Width Modulation 1 */
    pfn_handler_t pfnFPU_Handler;   /* 61 Floating Point Unit */
    pfn_handler_t pfnReserved62;
    pfn_handler_t pfnRSWDT_Handler;   /* 63 Reinforced Secure Watchdog Timer */
    pfn_handler_t pfnCCW_Handler;     /* 64 Cache ECC Warning */
    pfn_handler_t pfnCCF_Handler;     /* 65 Cache ECC Fault */
    pfn_handler_t pfnGMAC_Q1_Handler; /* 66 GMAC Queue 1 */
    pfn_handler_t pfnGMAC_Q2_Handler; /* 67 GMAC Queue 2 */
    pfn_handler_t pfnIXC_Handler;     /* 68 Floating Point Unit IXC */
    pfn_handler_t pfnI2SC0_Handler;   /* 69 Inter-IC Sound controller 0 */
    pfn_handler_t pfnI2SC1_Handler;   /* 70 Inter-IC Sound controller 1 */
    pfn_handler_t pfnGMAC_Q3_Handler; /* 71 GMAC Queue 3 */
    pfn_handler_t pfnGMAC_Q4_Handler; /* 72 GMAC Queue 4 */
    pfn_handler_t pfnGMAC_Q5_Handler; /* 73 GMAC Queue 5 */
} H3DeviceVectors;

extern const H3DeviceVectors exception_table;

__attribute__((used)) const void *__vector_table_reference __attribute__((section(".discard"))) = &exception_table;
