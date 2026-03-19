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

#include "status_reporter.h"
#include "messaging.h"
#include "thermal_service.h"
#include <stdio.h>

// =============================================================================
// Public Functions
// =============================================================================

void status_reporter_on_status_request(void)
{
    // Get current status from thermal service
    uint8_t status_value = thermal_service_get_status_value();

    printf("[Status Reporter] Status request received, sending status: 0x%02X\r\n", status_value);

    // Send status via messaging module
    messaging_send_status_message(status_value);
}
