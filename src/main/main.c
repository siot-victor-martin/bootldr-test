/*
 * Copyright (C) 2025 Satelio IoT Services S.L.
 * All rights reserved.
 *
 * This file is part of a proprietary software system developed by
 * Satelio IoT Services S.L. and is confidential and restricted.
 * Unauthorized copying of this file, via any medium, is strictly prohibited.
 * This file and the associated software may not be used, copied, modified,
 * or distributed without the prior written permission of Satelio IoT Services S.L.
 * This file is provided "as is", without warranty of any kind, express or implied,
 * including but not limited to the warranties of merchantability, fitness for a
 * particular purpose and noninfringement.
 */
/*
 * Author: Martí Mortés
 * Created: 16-10-2025
 */

#include "thermal_app_entrypoint.h"

#include "HAL_Console.h"
#include "HAL_Init.h"
#include "cmsis_os2.h"

/**
 * @brief Main application entry point
 */
int main(void)
{
    HAL_Init();

    if (thermal_system_init() != 0)
    {
        printf_blocking("[main] thermal_system_init() failed.\r\n");
        while (1)
        {
        }
    }

    if (thermal_system_create_tasks() != 0)
    {
        printf_blocking("[main] thermal_system_create_tasks() failed.\r\n");
        while (1)
        {
        }
    }

    if (osKernelStart() != osOK)
    {
        printf_blocking("[main] osKernelStart() failed.\r\n");
        while (1)
        {
        }
    }

    // Should never reach here
    return 0;
}
