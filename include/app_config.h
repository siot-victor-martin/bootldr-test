/**
 * @file    app_config.h
 * @author  Martí Mortés
 * @date    22-10-2025
 *
 * @brief Application configuration constants and message IDs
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

#ifndef APP_CONFIG_H
#define APP_CONFIG_H

#include <stdint.h>

/**
 * @addtogroup App_Config
 * @brief Application configuration module
 * @{
 */

// =============================================================================
// CAN Message IDs
// =============================================================================

#define CAN_ID_BATTERY_SENSOR     0x220U  ///< Battery temperature sensor data
#define CAN_ID_STATUS_REQUEST     0x440U  ///< Status request command
#define CAN_ID_BATTERY_ACK        0x330U  ///< Battery sensor acknowledgment
#define CAN_ID_STATUS_RESPONSE    0x550U  ///< Status response
#define CAN_ID_HEATER_CONTROL     0x660U  ///< Heater control

// =============================================================================
// Message Data Values
// =============================================================================

// Battery Sensor ACK Values
#define BATTERY_ACK_SUCCESS       0x00U  ///< Temperature received successfully
#define BATTERY_ACK_INVALID_PARAM 0xFEU  ///< Invalid temperature parameter

// Status Response Values
#define STATUS_IDLE               0x00U  ///< Temperature within optimal range
#define STATUS_HEATING            0x01U  ///< Actively heating battery
#define STATUS_MONITORING_HIGH    0x02U  ///< Temperature above optimal but not critical
#define STATUS_FAULT              0xFFU  ///< Critical fault condition

// Heater Control Values
#define HEATER_OFF                0x00U  ///< Disable heater
#define HEATER_ON                 0x01U  ///< Enable heater

// =============================================================================
// Temperature Configuration
// =============================================================================

/**
 * @brief Temperature data type
 *
 * Temperature is stored as a signed 16-bit integer representing
 * temperature in tenths of degree Celsius.
 */
typedef int16_t temperature_t;

// Temperature thresholds (in tenths of degree Celsius)
#define TEMP_OPTIMAL_MIN    200   ///< 20.0°C
#define TEMP_OPTIMAL_MAX    350   ///< 35.0°C
#define TEMP_CRITICAL_LOW   150   ///< 15.0°C
#define TEMP_CRITICAL_HIGH  400   ///< 40.0°C

// Temperature conversion macros
#define TEMP_CELSIUS_TO_TENTHS(celsius)    ((temperature_t)((celsius) * 10))
#define TEMP_TENTHS_TO_CELSIUS(tenths)     ((float)(tenths) / 10.0f)

// Temperature validation range (in tenths of degree Celsius)
#define TEMP_MIN_VALID      -500   ///< -50.0°C
#define TEMP_MAX_VALID      1000   ///< 1'0.0°C

/** @} */

#endif // APP_CONFIG_H
