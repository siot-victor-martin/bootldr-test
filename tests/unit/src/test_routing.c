/**
 * @file    test_routing.c
 * @brief   Tests for routing module of the Satellite Battery Thermal Controller app.
 * @author  Martí Mortés
 * @date    22-10-2025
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
 * or distributed without the prior written permission of Satelio IoT Services
 * S.L. \n This file is provided "as is", without warranty of any kind, express
 * or implied, including but not limited to the warranties of merchantability,
 * fitness for a particular purpose and noninfringement.
 */

#include "HAL_Init.h"

#include "app_config.h"
#include "messaging.h"
#include "routing.h"
#include "status_reporter.h"
#include "thermal_service.h"

#include "fff.h"
#include "unity.h"

DEFINE_FFF_GLOBALS

FAKE_VOID_FUNC(thermal_service_on_temp_received, temperature_t)
FAKE_VALUE_FUNC(int, messaging_send_battery_ack, uint8_t)
FAKE_VOID_FUNC(status_reporter_on_status_request)

#define FFF_FAKES_LIST(FAKE)                    \
    FAKE(thermal_service_on_temp_received)      \
    FAKE(messaging_send_battery_ack)            \
    FAKE(status_reporter_on_status_request)

void setUp(void)
{
    // Register resets
    FFF_FAKES_LIST(RESET_FAKE);

    // Reset common FFF internal structures
    FFF_RESET_HISTORY();
}

void tearDown(void)
{
}

void test_NullMessage(void)
{
    // given
    message_t *msg = NULL;

    // when
    routing_on_message_received(msg);

    // then
    TEST_ASSERT_EQUAL(0, thermal_service_on_temp_received_fake.call_count);
    TEST_ASSERT_EQUAL(0, messaging_send_battery_ack_fake.call_count);
    TEST_ASSERT_EQUAL(0, status_reporter_on_status_request_fake.call_count);
}

void test_BatterySensorValidTemperature(void)
{
    // given
    message_t msg = {
        .id = CAN_ID_BATTERY_SENSOR,
        .data = {0x00, 0xC8}, // 200 in decimal (20.0°C)
        .len = 2
    };

    // when
    routing_on_message_received(&msg);

    // then
    TEST_ASSERT_EQUAL(1, thermal_service_on_temp_received_fake.call_count);
    TEST_ASSERT_EQUAL(200, thermal_service_on_temp_received_fake.arg0_val);
    TEST_ASSERT_EQUAL(1, messaging_send_battery_ack_fake.call_count);
    TEST_ASSERT_EQUAL(BATTERY_ACK_SUCCESS, messaging_send_battery_ack_fake.arg0_val);
}

void test_BatterySensorInvalidTemperatureTooLow(void)
{
    // given
    message_t msg = {
        .id = CAN_ID_BATTERY_SENSOR,
        .data = {0xFE, 0x0C}, // -500 in decimal (-50.0°C) - below valid range
        .len = 2
    };

    // when
    routing_on_message_received(&msg);

    // then
    TEST_ASSERT_EQUAL(0, thermal_service_on_temp_received_fake.call_count);
    TEST_ASSERT_EQUAL(1, messaging_send_battery_ack_fake.call_count);
    TEST_ASSERT_EQUAL(BATTERY_ACK_INVALID_PARAM, messaging_send_battery_ack_fake.arg0_val);
}

void test_BatterySensorInvalidTemperatureTooHigh(void)
{
    // given
    message_t msg = {
        .id = CAN_ID_BATTERY_SENSOR,
        .data = {0x03, 0xED}, // 1005 in decimal (100.5°C) - above valid range
        .len = 2
    };

    // when
    routing_on_message_received(&msg);

    // then
    TEST_ASSERT_EQUAL(0, thermal_service_on_temp_received_fake.call_count);
    TEST_ASSERT_EQUAL(1, messaging_send_battery_ack_fake.call_count);
    TEST_ASSERT_EQUAL(BATTERY_ACK_INVALID_PARAM, messaging_send_battery_ack_fake.arg0_val);
}

void test_BatterySensorWrongLength(void)
{
    // given
    message_t msg = {
        .id = CAN_ID_BATTERY_SENSOR,
        .data = {0x00, 0xC8, 0x00},
        .len = 3  // Wrong length, should be 2
    };

    // when
    routing_on_message_received(&msg);

    // then
    TEST_ASSERT_EQUAL(0, thermal_service_on_temp_received_fake.call_count);
    TEST_ASSERT_EQUAL(1, messaging_send_battery_ack_fake.call_count);
    TEST_ASSERT_EQUAL(BATTERY_ACK_INVALID_PARAM, messaging_send_battery_ack_fake.arg0_val);
}

void test_StatusRequest(void)
{
    // given
    message_t msg = {.id = CAN_ID_STATUS_REQUEST, .data = {0}, .len = 0};

    // when
    routing_on_message_received(&msg);

    // then
    TEST_ASSERT_EQUAL(1, status_reporter_on_status_request_fake.call_count);
    TEST_ASSERT_EQUAL(0, thermal_service_on_temp_received_fake.call_count);
    TEST_ASSERT_EQUAL(0, messaging_send_battery_ack_fake.call_count);
}

void test_UnknownMessageId(void)
{
    // given
    message_t msg = {.id = 0xABCD, // Unknown message ID
                     .data = {0},
                     .len = 0};

    // when
    routing_on_message_received(&msg);

    // then
    TEST_ASSERT_EQUAL(0, thermal_service_on_temp_received_fake.call_count);
    TEST_ASSERT_EQUAL(0, messaging_send_battery_ack_fake.call_count);
    TEST_ASSERT_EQUAL(0, status_reporter_on_status_request_fake.call_count);
}

void test_BatterySensorNegativeValidTemperature(void)
{
    // given
    message_t msg = {
        .id = CAN_ID_BATTERY_SENSOR,
        .data = {0xFF, 0x9C}, // -100 in decimal (-10.0°C) - valid but negative
        .len = 2
    };

    // when
    routing_on_message_received(&msg);

    // then
    TEST_ASSERT_EQUAL(1, thermal_service_on_temp_received_fake.call_count);
    TEST_ASSERT_EQUAL(-100, thermal_service_on_temp_received_fake.arg0_val);
    TEST_ASSERT_EQUAL(1, messaging_send_battery_ack_fake.call_count);
    TEST_ASSERT_EQUAL(BATTERY_ACK_SUCCESS, messaging_send_battery_ack_fake.arg0_val);
}

static void test_task(void *pvParameters)
{
    (void)pvParameters;

    UNITY_BEGIN();

    RUN_TEST(test_NullMessage);
    RUN_TEST(test_BatterySensorValidTemperature);
    RUN_TEST(test_BatterySensorInvalidTemperatureTooLow);
    RUN_TEST(test_BatterySensorInvalidTemperatureTooHigh);
    RUN_TEST(test_BatterySensorWrongLength);
    RUN_TEST(test_StatusRequest);
    RUN_TEST(test_UnknownMessageId);
    RUN_TEST(test_BatterySensorNegativeValidTemperature);

    UNITY_END();

    osThreadExit();
}

int main(void)
{
    // Initialize HAL
    HAL_Init();

    const osThreadAttr_t testTaskAttr = {
        .stack_size = HAL_MIN_TASK_STACK * 4,
        .priority = osPriorityNormal,
        .name = "test_task",
    };
    osThreadNew(test_task, NULL, &testTaskAttr);

    osKernelStart();

    // Should never reach here
    return 0;
}
