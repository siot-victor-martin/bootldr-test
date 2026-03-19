/**
 * @file    thermal_app_entrypoint.h
 * @author  Martí Mortés
 * @date    22-10-2025
 *
 * @brief Thermal management system application entrypoint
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

#ifndef THERMAL_APP_ENTRYPOINT_H
#define THERMAL_APP_ENTRYPOINT_H

/**
 * @addtogroup Thermal_App_Entrypoint
 * @brief Application entrypoint for thermal management system
 * @{
 */

// =============================================================================
// Function Prototypes
// =============================================================================

/**
 * @brief Initialize the thermal management system
 *
 * Initializes all modules in the correct order:
 * 1. Heater module
 * 2. Thermal service module
 * 3. Status reporter module
 * 4. Routing module
 * 5. Messaging module
 *
 * @return Status of initialization (0 = success, negative on failure)
 */
int thermal_system_init(void);

/**
 * @brief Create RTOS tasks for thermal management system
 * @return Status of task creation (0 = success, negative on failure)
 */
int thermal_system_create_tasks(void);

/** @} */

#endif // THERMAL_APP_ENTRYPOINT_H
