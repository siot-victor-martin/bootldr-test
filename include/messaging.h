/**
 * @file    messaging.h
 * @author  Martí Mortés
 * @date    22-10-2025
 *
 * @brief Messaging module for communication abstraction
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

#ifndef MESSAGING_H
#define MESSAGING_H

#include "app_config.h"
#include <stdbool.h>
#include <stdint.h>

/**
 * @addtogroup Messaging
 * @brief Messaging module providing communication abstraction
 * @{
 */

// =============================================================================
// Data Structures
// =============================================================================

/**
 * @brief Message structure
 */
typedef struct
{
    uint32_t id;     ///< Message ID
    uint8_t data[8]; ///< Message data
    uint8_t len;     ///< Data length code
} message_t;

// =============================================================================
// Function Prototypes
// =============================================================================

/**
 * @brief Initialize the messaging module
 * @return Status of initialization (0 = success, -1 = failure)
 */
int messaging_init(void);

/**
 * @brief Send a heating command message
 * @param[in] command Heater control value (HEATER_ON or HEATER_OFF)
 * @return Status of operation (0 = success, -1 = failure)
 */
int messaging_send_heating_command(uint8_t command);

/**
 * @brief Send a status message
 * @param[in] status Status value to send
 * @return Status of operation (0 = success, -1 = failure)
 */
int messaging_send_status_message(uint8_t status);

/**
 * @brief Send a battery acknowledgment message
 * @param[in] ack_code Acknowledgment code
 * @return Status of operation (0 = success, -1 = failure)
 */
int messaging_send_battery_ack(uint8_t ack_code);

/**
 * @brief RX task entry point (should be called from RTOS task)
 * @param[in] argument Task argument (unused)
 */
void messaging_rx_task(void *argument);

/** @} */

#endif // MESSAGING_H
