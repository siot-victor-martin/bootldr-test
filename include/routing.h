/**
 * @file    routing.h
 * @author  Martí Mortés
 * @date    22-10-2025
 *
 * @brief Message routing module for dispatching messages to handlers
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

#ifndef ROUTING_H
#define ROUTING_H

#include "messaging.h"

/**
 * @addtogroup Routing
 * @brief Message routing module
 * @{
 */

// =============================================================================
// Function Prototypes
// =============================================================================

/**
 * @brief Callback for received messages (called by messaging module)
 *
 * Warning: The received message provided through the callback has
 * no guarantee of persisting its fields. If any field values need
 * to be persisted, make a copy as soon as available.
 *
 * @param[in] msg Pointer to received message
 */
void routing_on_message_received(const message_t *msg);

/** @} */

#endif // ROUTING_H
