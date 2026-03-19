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

#include "heater.h"
#include "app_config.h"
#include "cmsis_os2.h"
#include "messaging.h"
#include <stdio.h>

// =============================================================================
// Public Functions
// =============================================================================

int heater_set_command(heater_command_t command)
{
    uint8_t heater_messaging_command = (command == HEATER_CMD_ON) ? HEATER_ON : HEATER_OFF;

    // Send heater control message via messaging module
    return messaging_send_heating_command(heater_messaging_command);
}
