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
 * Created: 22-10-2025
 */

/**
 * @file thermal_app_entrypoint.c
 * @brief Application entrypoint that wires together all thermal management modules
 *
 * This file demonstrates how to initialize and integrate all the modular components:
 * - app_config: Configuration constants
 * - messaging: Communication abstraction
 * - routing: Message routing
 * - heater: Heater control
 * - thermal_service: State machine for thermal management
 * - status_reporter: Status reporting
 *
 * Data flow:
 * 1. Messages arrive -> messaging module RX task
 * 2. Messaging calls routing callback
 * 3. Routing dispatches to thermal_service or status_reporter
 * 4. Thermal_service updates state machine, commands heater via heater module
 * 5. Heater module sends commands via messaging module
 * 6. Status_reporter queries thermal_service and sends status via messaging
 */

#include "thermal_app_entrypoint.h"
#include "HAL_Console.h"
#include "HAL_Init.h"
#include "HAL_Thread.h"
#include "HAL_Watchdog.h"
#include "cmsis_os2.h"
#include "heater.h"
#include "messaging.h"
#include "routing.h"
#include "status_reporter.h"
#include "thermal_service.h"
#include <stdio.h>

// =============================================================================
// Task Configuration (can be moved to app_config in main include dir)
// =============================================================================

#define TASK_PRIORITY_MESSAGING     osPriorityHigh
#define TASK_PRIORITY_THERMAL_SVC   osPriorityNormal
#define TASK_STACK_SIZE_MESSAGING   (HAL_MIN_TASK_STACK * 4)
#define TASK_STACK_SIZE_THERMAL_SVC (HAL_MIN_TASK_STACK * 4)
#define TASK_NAME_MESSAGING         "MESSAGING"
#define TASK_NAME_THERMAL_SVC       "THERMAL_SVC"
#define TASK_PERIOD_MESSAGING       HAL_MS_TO_TICKS(2000U)  // 2s
#define TASK_PERIOD_THERMAL_SVC     HAL_MS_TO_TICKS(300U)   // 300ms
#define THERMAL_UPDATE_PERIOD       HAL_MS_TO_TICKS(100U)   // 100ms

// =============================================================================
// RTOS Task Functions
// =============================================================================

/**
 * @brief Thermal service task - runs state machine periodically
 */
static void thermal_service_task(void *argument)
{
    (void)argument; // Unused parameter

    while (1)
    {
        // Update thermal service state machine
        thermal_service_update();

        // Run state machine every 100ms
        osDelay(THERMAL_UPDATE_PERIOD);

        HAL_Watchdog_Notify(osThreadGetId());
    }

    osThreadExit(); // Should never reach here
}

// =============================================================================
// Initialization
// =============================================================================

/**
 * @brief Initialize the thermal management system
 * @return Status of initialization (0 = success, negative on failure)
 */
int thermal_system_init(void)
{
    int result;

    // Initialize thermal service
    result = thermal_service_init();
    if (result != 0)
    {
        printf_blocking("[Thermal System] ERROR: Thermal service initialization failed\r\n");
        return -1;
    }

    // Initialize messaging module
    result = messaging_init();
    if (result != 0)
    {
        printf_blocking("[Thermal System] ERROR: Messaging initialization failed\r\n");
        return -2;
    }

    printf_blocking("[Thermal System] Initialization complete\r\n");
    return 0; // Success
}

/**
 * @brief Create RTOS tasks for thermal management system
 * @return Status of task creation (0 = success, negative on failure)
 */
int thermal_system_create_tasks(void)
{
    // Create messaging task
    osThreadAttr_t messagingThreadAttr = {
        .name = TASK_NAME_MESSAGING,
        .stack_size = TASK_STACK_SIZE_MESSAGING,
        .priority = TASK_PRIORITY_MESSAGING,
    };
    watchdogThreadAttr_t messagingWatchdogAttr = {
        .enabled = true,
        .heartbeatPeriod = TASK_PERIOD_MESSAGING,
    };

    if (NULL == HAL_Thread_Create(messaging_rx_task, NULL, &messagingThreadAttr, &messagingWatchdogAttr))
    {
        printf_blocking("[Thermal System] ERROR: Failed to create messaging task\r\n");
        return -1;
    }

    // Create thermal service task (runs state machine)
    osThreadAttr_t thermalThreadAttr = {
        .name = TASK_NAME_THERMAL_SVC,
        .stack_size = TASK_STACK_SIZE_THERMAL_SVC,
        .priority = TASK_PRIORITY_THERMAL_SVC,
    };
    watchdogThreadAttr_t thermalWatchdogAttr = {
        .enabled = true,
        .heartbeatPeriod = TASK_PERIOD_THERMAL_SVC,
    };

    if (NULL == HAL_Thread_Create(thermal_service_task, NULL, &thermalThreadAttr, &thermalWatchdogAttr))
    {
        printf_blocking("[Thermal System] ERROR: Failed to create thermal service task\r\n");
        return -2;
    }

    printf_blocking("[Thermal System] Tasks created successfully\r\n");
    return 0; // Success
}
