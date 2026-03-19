/**
 * @file    heater.h
 * @author  Martí Mortés
 * @date    22-10-2025
 *
 * @brief Heater control module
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

#ifndef HEATER_H
#define HEATER_H

#include <stdbool.h>
#include <stdint.h>

/**
 * @addtogroup Heater
 * @brief Heater control module
 * @{
 */

// =============================================================================
// Data Structures
// =============================================================================

/**
 * @brief Heater command enumeration
 */
typedef enum
{
    HEATER_CMD_OFF = 0, ///< Turn heater off
    HEATER_CMD_ON = 1   ///< Turn heater on
} heater_command_t;

// =============================================================================
// Function Prototypes
// =============================================================================

/**
 * @brief Set heater command
 * @param[in] command Heater command (HEATER_CMD_ON or HEATER_CMD_OFF)
 * @return Status of operation (0 = success, -1 = failure)
 */
int heater_set_command(heater_command_t command);

/** @} */

#endif // HEATER_H
