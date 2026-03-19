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

#include "messaging.h"
#include "HAL_CAN.h"
#include "HAL_Watchdog.h"
#include "cmsis_os2.h"
#include "routing.h"
#include <stdio.h>
#include <string.h>

// =============================================================================
// Private Declarations
// =============================================================================

#define CAN_RX_TIMEOUT  HAL_MS_TO_TICKS(2000U) // 2s

/**
 * @brief Internal message structure (CAN)
 */
typedef struct
{
    uint32_t id;     ///< CAN message ID
    uint8_t data[8]; ///< CAN message data
    uint8_t dlc;     ///< Data length code
} can_message_t;

// =============================================================================
// Private Variables
// =============================================================================

static HAL_CAN_Handler_t g_can_handler = NULL;

// =============================================================================
// Private Function Prototypes
// =============================================================================

static int messaging_send_message(message_t msg);

// =============================================================================
// Public Functions
// =============================================================================

int messaging_init(void)
{
    // Initialize HAL CAN module
    if (HAL_CAN_Init() != HAL_OK)
    {
        return -1; // CAN initialization failed
    }

    // Begin CAN session
    g_can_handler = HAL_CAN_Begin(HAL_CAN_A);
    if (g_can_handler == NULL)
    {
        return -1; // Failed to acquire CAN handler
    }

    return 0; // Success
}

int messaging_send_heating_command(uint8_t command)
{
    message_t msg = {0};
    msg.id = CAN_ID_HEATER_CONTROL;
    msg.len = 1;
    msg.data[0] = command;

    return messaging_send_message(msg);
}

int messaging_send_status_message(uint8_t status)
{
    message_t msg = {0};
    msg.id = CAN_ID_STATUS_RESPONSE;
    msg.len = 1;
    msg.data[0] = status;

    return messaging_send_message(msg);
}

int messaging_send_battery_ack(uint8_t ack_code)
{
    message_t msg = {0};
    msg.id = CAN_ID_BATTERY_ACK;
    msg.len = 1;
    msg.data[0] = ack_code;

    return messaging_send_message(msg);
}

void messaging_rx_task(void *argument)
{
    (void)argument; // Unused parameter

    can_message_t rx_msg;
    message_t rx_msg_dto;
    HAL_Status_t rx_status;

    while (1)
    {
        HAL_Watchdog_Notify(osThreadGetId());

        rx_status = HAL_CAN_Receive(g_can_handler, &rx_msg.id, rx_msg.data, &rx_msg.dlc, CAN_RX_TIMEOUT);
        if (rx_status == HAL_TIMEOUT_ERROR)
        {
            continue;
        }

        if (rx_status != HAL_OK)
        {
            printf("Error with HAL_CAN_Receive: %d\r\n", rx_status);
            continue;
        }

        rx_msg_dto.id = rx_msg.id;
        memcpy(rx_msg_dto.data, rx_msg.data, 8);
        rx_msg_dto.len = rx_msg.dlc;
        routing_on_message_received(&rx_msg_dto);
    }

    osThreadExit(); // Should never reach here
}

// =============================================================================
// Private Functions
// =============================================================================

/**
 * @brief Send a message (uses CAN)
 * @param[in] msg Message to send
 * @return Status of operation (0 = success, -1 = failure)
 */
static int messaging_send_message(message_t msg)
{
    HAL_Status_t status = HAL_CAN_Transmit(g_can_handler, msg.id, msg.data, msg.len);
    return (status == HAL_OK) ? 0 : -1;
}
