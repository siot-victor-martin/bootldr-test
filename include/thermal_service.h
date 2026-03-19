/**
 * @file    thermal_service.h
 * @author  Martí Mortés
 * @date    22-10-2025
 *
 * @brief Thermal service module with state machine for battery temperature management
 *
 * @copyright
 * Copyright (C) 2025 Satelio IoT Services S.L.
 * All rights reserved.
 *
 * @par License
 * This file is part of a proprietary software system developed by
 * Satelio IoT Services S.L. and is confidential and restricted.
 * Unauthorized copying of this file, via any medium, is strictly prohibited. \n
 * This file and the associated software may not be used, copied, modified,
 * or distributed without the prior written permission of Satelio IoT Services S.L. \n
 * This file is provided "as is", without warranty of any kind, express or implied,
 * including but not limited to the warranties of merchantability, fitness for a
 * particular purpose and noninfringement.
 */

#ifndef THERMAL_SERVICE_H
#define THERMAL_SERVICE_H

#include "app_config.h"
#include <stdbool.h>
#include <stdint.h>

/**
 * @addtogroup Thermal_Service
 * @brief Thermal service module with state machine
 * @{
 */

// =============================================================================
// Data Structures
// =============================================================================

/**
 * @brief Thermal service states
 */
typedef enum
{
    THERMAL_STATE_IDLE = 0,        ///< Temperature within optimal range
    THERMAL_STATE_HEATING,         ///< Actively heating battery
    THERMAL_STATE_MONITORING_HIGH, ///< Temperature above optimal but not critical
    THERMAL_STATE_FAULT            ///< Critical fault condition
} thermal_state_t;

/**
 * @brief Thermal service status structure
 */
typedef struct
{
    thermal_state_t state;      ///< Current thermal state
    temperature_t temperature;  ///< Current temperature (tenths of °C)
    uint32_t state_change_time; ///< Time of last state change
} thermal_status_t;

// =============================================================================
// Function Prototypes
// =============================================================================

/**
 * @brief Initialize the thermal service
 * @return Status of initialization (0 = success, -1 = failure)
 */
int thermal_service_init(void);

/**
 * @brief Update the thermal service state machine
 *
 * This should be called periodically to update the state machine.
 */
void thermal_service_update(void);

/**
 * @brief Callback for received temperature (called by routing module)
 * @param[in] temperature Temperature value in tenths of degree Celsius
 */
void thermal_service_on_temp_received(temperature_t temperature);

/**
 * @brief Get current thermal status
 * @param[out] status Pointer to status structure to fill
 * @return Status of operation (0 = success, -1 = failure)
 */
int thermal_service_get_status(thermal_status_t *status);

/**
 * @brief Get status value for status transmission
 * @return Status value
 */
uint8_t thermal_service_get_status_value(void);

/**
 * @brief Convert thermal state to string for debugging
 * @param[in] state Thermal state to convert
 * @return String representation of the state
 */
const char *thermal_service_state_to_string(thermal_state_t state);

/** @} */

#endif // THERMAL_SERVICE_H
