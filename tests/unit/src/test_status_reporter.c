/**
 * @file    test_status_reporter.c
 * @brief   Tests for status reporter module of the Satellite Battery Thermal Controller app.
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
#include "status_reporter.h"
#include "thermal_service.h"

#include "fff.h"
#include "unity.h"

DEFINE_FFF_GLOBALS

FAKE_VALUE_FUNC(uint8_t, thermal_service_get_status_value)
FAKE_VALUE_FUNC(int, messaging_send_status_message, uint8_t)

#define FFF_FAKES_LIST(FAKE)                 \
    FAKE(thermal_service_get_status_value)   \
    FAKE(messaging_send_status_message)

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

void test_StatusRequestIdle(void)
{
    // given
    thermal_service_get_status_value_fake.return_val = STATUS_IDLE;

    // when
    status_reporter_on_status_request();

    // then
    TEST_ASSERT_EQUAL(1, thermal_service_get_status_value_fake.call_count);
    TEST_ASSERT_EQUAL(1, messaging_send_status_message_fake.call_count);
    TEST_ASSERT_EQUAL(STATUS_IDLE, messaging_send_status_message_fake.arg0_val);
}

void test_StatusRequestHeating(void)
{
    // given
    thermal_service_get_status_value_fake.return_val = STATUS_HEATING;

    // when
    status_reporter_on_status_request();

    // then
    TEST_ASSERT_EQUAL(1, thermal_service_get_status_value_fake.call_count);
    TEST_ASSERT_EQUAL(1, messaging_send_status_message_fake.call_count);
    TEST_ASSERT_EQUAL(STATUS_HEATING, messaging_send_status_message_fake.arg0_val);
}

void test_StatusRequestFault(void)
{
    // given
    thermal_service_get_status_value_fake.return_val = STATUS_FAULT;

    // when
    status_reporter_on_status_request();

    // then
    TEST_ASSERT_EQUAL(1, thermal_service_get_status_value_fake.call_count);
    TEST_ASSERT_EQUAL(1, messaging_send_status_message_fake.call_count);
    TEST_ASSERT_EQUAL(STATUS_FAULT, messaging_send_status_message_fake.arg0_val);
}

static void test_task(void *pvParameters)
{
    (void)pvParameters;

    UNITY_BEGIN();

    RUN_TEST(test_StatusRequestIdle);
    RUN_TEST(test_StatusRequestHeating);
    RUN_TEST(test_StatusRequestFault);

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

