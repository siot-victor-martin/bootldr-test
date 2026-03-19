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

#include "routing.h"
#include "app_config.h"
#include "status_reporter.h"
#include "thermal_service.h"
#include <stddef.h>

// =============================================================================
// Private Function Prototypes
// =============================================================================

static bool is_temperature_valid(temperature_t temp);

// =============================================================================
// Public Functions
// =============================================================================

void routing_on_message_received(const message_t *msg)
{
    if (msg == NULL)
    {
        return;
    }

    switch (msg->id)
    {
    case CAN_ID_BATTERY_SENSOR:
        // Extract temperature from 16-bit signed value in first 2 bytes
        if (msg->len == 2)
        {
            temperature_t temp = (temperature_t)((msg->data[0] << 8) | msg->data[1]);

            // Validate temperature and route to handler
            if (is_temperature_valid(temp))
            {
                thermal_service_on_temp_received(temp);
                messaging_send_battery_ack(BATTERY_ACK_SUCCESS);
            }
            else
            {
                messaging_send_battery_ack(BATTERY_ACK_INVALID_PARAM);
            }
        }
        else
        {
            messaging_send_battery_ack(BATTERY_ACK_INVALID_PARAM);
        }
        break;

    case CAN_ID_STATUS_REQUEST:
        // Route status request to handler
        status_reporter_on_status_request();
        break;

    default:
        // Unknown message ID - ignore
        break;
    }
}

// =============================================================================
// Private Functions
// =============================================================================

static bool is_temperature_valid(temperature_t temp)
{
    // Check for valid temperature range
    return (temp > TEMP_MIN_VALID && temp < TEMP_MAX_VALID);
}
