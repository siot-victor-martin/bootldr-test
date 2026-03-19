/**
 * @file    status_reporter.h
 * @author  Martí Mortés
 * @date    22-10-2025
 *
 * @brief Status reporter module for reporting thermal status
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

#ifndef STATUS_REPORTER_H
#define STATUS_REPORTER_H

#include <stdint.h>

/**
 * @addtogroup Status_Reporter
 * @brief Status reporter module
 * @{
 */

// =============================================================================
// Function Prototypes
// =============================================================================

/**
 * @brief Callback for status request (called by routing module)
 *
 * Polls thermal service for current status and sends it via messaging module.
 */
void status_reporter_on_status_request(void);

/** @} */

#endif // STATUS_REPORTER_H
