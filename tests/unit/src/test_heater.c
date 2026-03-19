/**
 * @file    test_heater.c
 * @brief   Tests for heater module of the Satellite Battery Thermal Controller app.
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

#include "heater.h"
#include "messaging.h"

#include "fff.h"
#include "unity.h"

DEFINE_FFF_GLOBALS

FAKE_VALUE_FUNC(int, messaging_send_heating_command, uint8_t)

#define FFF_FAKES_LIST(FAKE)              \
    FAKE(messaging_send_heating_command)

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

void test_HeaterOn(void)
{
    // given
    heater_command_t command = HEATER_CMD_ON;

    // when
    heater_set_command(command);

    // then
    TEST_ASSERT_EQUAL(1, messaging_send_heating_command_fake.call_count);
    TEST_ASSERT_EQUAL(1, messaging_send_heating_command_fake.arg0_val);
}

void test_ReturnValuePropagation(void)
{
    // given
    messaging_send_heating_command_fake.return_val = 0; // Will return OK

    // when
    int result = heater_set_command(HEATER_CMD_ON);

    // then
    TEST_ASSERT_EQUAL(0, result);

    // Reset fake for next call
    RESET_FAKE(messaging_send_heating_command);

    // given
    messaging_send_heating_command_fake.return_val = -1; // Will return Error

    // when
    result = heater_set_command(HEATER_CMD_OFF);

    // then
    TEST_ASSERT_EQUAL(-1, result);
}

void test_MultipleCommands(void)
{
    // when
    heater_set_command(HEATER_CMD_OFF); // Send OFF command

    // then
    TEST_ASSERT_EQUAL(1, messaging_send_heating_command_fake.call_count);
    TEST_ASSERT_EQUAL(0, messaging_send_heating_command_fake.arg0_val);

    // when
    heater_set_command(HEATER_CMD_ON); // Send ON command

    // then
    TEST_ASSERT_EQUAL(2, messaging_send_heating_command_fake.call_count);
    TEST_ASSERT_EQUAL(1, messaging_send_heating_command_fake.arg0_val);

    // when
    heater_set_command(HEATER_CMD_OFF); // Send OFF command

    // then
    TEST_ASSERT_EQUAL(3, messaging_send_heating_command_fake.call_count);
    TEST_ASSERT_EQUAL(0, messaging_send_heating_command_fake.arg0_val);
}

static void test_task(void *pvParameters)
{
    (void)pvParameters;

    UNITY_BEGIN();

    RUN_TEST(test_HeaterOn);
    RUN_TEST(test_ReturnValuePropagation);
    RUN_TEST(test_MultipleCommands);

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
