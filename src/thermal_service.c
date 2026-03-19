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

#include "thermal_service.h"
#include "cmsis_os2.h"
#include "heater.h"
#include <stdio.h>
#include <string.h>

// =============================================================================
// Private Variables
// =============================================================================

static thermal_status_t g_thermal_status = {0};
static osMutexId_t g_thermal_mutex = NULL;

// =============================================================================
// Private Function Prototypes
// =============================================================================

static void update_state(thermal_state_t new_state);

// =============================================================================
// Public Functions
// =============================================================================

int thermal_service_init(void)
{
    // Create mutex for thermal status
    g_thermal_mutex = osMutexNew(NULL);
    if (g_thermal_mutex == NULL)
    {
        return -1; // Failed to create mutex
    }

    // Initialize thermal status
    memset(&g_thermal_status, 0, sizeof(thermal_status_t));
    g_thermal_status.state = THERMAL_STATE_IDLE;
    g_thermal_status.temperature = TEMP_CELSIUS_TO_TENTHS(25.0f); // Initialize to 25.0°C
    g_thermal_status.state_change_time = osKernelGetTickCount();

    return 0; // Success
}

void thermal_service_update(void)
{
    osMutexAcquire(g_thermal_mutex, osWaitForever);

    temperature_t temp = g_thermal_status.temperature;
    thermal_state_t current_state = g_thermal_status.state;

    osMutexRelease(g_thermal_mutex);

    // State machine logic
    switch (current_state)
    {
    case THERMAL_STATE_IDLE:
        if (temp < TEMP_CRITICAL_LOW)
        {
            // Temperature too low - start heating
            heater_set_command(HEATER_CMD_ON);
            update_state(THERMAL_STATE_HEATING);
        }
        else if (temp > TEMP_CRITICAL_HIGH)
        {
            // Critical high temperature - fault
            update_state(THERMAL_STATE_FAULT);
        }
        else if (temp > TEMP_OPTIMAL_MAX)
        {
            // Temperature above optimal - monitor
            update_state(THERMAL_STATE_MONITORING_HIGH);
        }
        break;

    case THERMAL_STATE_HEATING:
        if (temp > TEMP_CRITICAL_HIGH)
        {
            // Critical high temperature while heating - fault
            heater_set_command(HEATER_CMD_OFF);
            update_state(THERMAL_STATE_FAULT);
        }
        else if (temp > TEMP_OPTIMAL_MAX)
        {
            // Temperature above optimal while heating - monitor
            heater_set_command(HEATER_CMD_OFF);
            update_state(THERMAL_STATE_MONITORING_HIGH);
        }
        else if (temp >= TEMP_OPTIMAL_MIN)
        {
            // Temperature reached optimal range - stop heating
            heater_set_command(HEATER_CMD_OFF);
            update_state(THERMAL_STATE_IDLE);
        }
        break;

    case THERMAL_STATE_MONITORING_HIGH:
        if (temp <= TEMP_OPTIMAL_MAX)
        {
            // Temperature back to optimal range
            update_state(THERMAL_STATE_IDLE);
        }
        else if (temp > TEMP_CRITICAL_HIGH)
        {
            // Critical high temperature - fault
            update_state(THERMAL_STATE_FAULT);
        }
        break;

    case THERMAL_STATE_FAULT:
        // In fault state - require manual intervention
        // Only exit fault if temperature is back in safe range
        if (temp >= TEMP_OPTIMAL_MIN && temp <= TEMP_OPTIMAL_MAX)
        {
            update_state(THERMAL_STATE_IDLE);
        }
        break;

    default:
        // Unknown state - go to fault
        update_state(THERMAL_STATE_FAULT);
        break;
    }
}

void thermal_service_on_temp_received(temperature_t temperature)
{
    osMutexAcquire(g_thermal_mutex, osWaitForever);
    g_thermal_status.temperature = temperature;
    osMutexRelease(g_thermal_mutex);

    printf("[Thermal Service] Temperature received: %.1f°C\r\n", (double)TEMP_TENTHS_TO_CELSIUS(temperature));
}

int thermal_service_get_status(thermal_status_t *status)
{
    if (status == NULL)
    {
        return -1; // Invalid parameter
    }

    osMutexAcquire(g_thermal_mutex, osWaitForever);
    *status = g_thermal_status;
    osMutexRelease(g_thermal_mutex);

    return 0; // Success
}

uint8_t thermal_service_get_status_value(void)
{
    osMutexAcquire(g_thermal_mutex, osWaitForever);

    uint8_t status;
    switch (g_thermal_status.state)
    {
    case THERMAL_STATE_IDLE:
        status = STATUS_IDLE;
        break;
    case THERMAL_STATE_HEATING:
        status = STATUS_HEATING;
        break;
    case THERMAL_STATE_MONITORING_HIGH:
        status = STATUS_MONITORING_HIGH;
        break;
    case THERMAL_STATE_FAULT:
        status = STATUS_FAULT;
        break;
    default:
        status = STATUS_FAULT;
        break;
    }

    osMutexRelease(g_thermal_mutex);
    return status;
}

const char *thermal_service_state_to_string(thermal_state_t state)
{
    switch (state)
    {
    case THERMAL_STATE_IDLE:
        return "IDLE";
    case THERMAL_STATE_HEATING:
        return "HEATING";
    case THERMAL_STATE_MONITORING_HIGH:
        return "MONITORING_HIGH";
    case THERMAL_STATE_FAULT:
        return "FAULT";
    default:
        return "UNKNOWN";
    }
}

// =============================================================================
// Private Functions
// =============================================================================

static void update_state(thermal_state_t new_state)
{
    osMutexAcquire(g_thermal_mutex, osWaitForever);

    if (g_thermal_status.state != new_state)
    {
        printf("[Thermal Service] State change: %s -> %s\r\n",
               thermal_service_state_to_string(g_thermal_status.state),
               thermal_service_state_to_string(new_state));

        g_thermal_status.state = new_state;
        g_thermal_status.state_change_time = osKernelGetTickCount();
    }

    osMutexRelease(g_thermal_mutex);
}
