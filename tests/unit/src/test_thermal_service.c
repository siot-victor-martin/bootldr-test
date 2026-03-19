/**
 * @file    test_thermal_service.c
 * @brief   Tests for thermal service module of the Satellite Battery Thermal Controller app.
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
#include "heater.h"
#include "thermal_service.h"

#include "fff.h"
#include "unity.h"

DEFINE_FFF_GLOBALS

FAKE_VALUE_FUNC(int, heater_set_command, heater_command_t)

#define FFF_FAKES_LIST(FAKE) \
    FAKE(heater_set_command)

void setUp(void)
{
    // Register resets
    FFF_FAKES_LIST(RESET_FAKE);

    // Reset common FFF internal structures
    FFF_RESET_HISTORY();

    // Set default successful return
    heater_set_command_fake.return_val = 0;
}

void tearDown(void)
{
}

void test_StateToString(void)
{
    // when / then
    TEST_ASSERT_EQUAL_STRING("IDLE", thermal_service_state_to_string(THERMAL_STATE_IDLE));
    TEST_ASSERT_EQUAL_STRING("HEATING", thermal_service_state_to_string(THERMAL_STATE_HEATING));
    TEST_ASSERT_EQUAL_STRING("MONITORING_HIGH", thermal_service_state_to_string(THERMAL_STATE_MONITORING_HIGH));
    TEST_ASSERT_EQUAL_STRING("FAULT", thermal_service_state_to_string(THERMAL_STATE_FAULT));
    TEST_ASSERT_EQUAL_STRING("UNKNOWN", thermal_service_state_to_string((thermal_state_t)99));
}

void test_OnTempReceived(void)
{
    // given
    thermal_service_init();
    temperature_t temp = TEMP_CELSIUS_TO_TENTHS(22.5f);

    // when
    thermal_service_on_temp_received(temp);

    // then
    thermal_status_t status;
    thermal_service_get_status(&status);
    TEST_ASSERT_EQUAL(temp, status.temperature);
}

void test_GetStatusNull(void)
{
    // given
    thermal_service_init();

    // when
    int result = thermal_service_get_status(NULL);

    // then
    TEST_ASSERT_EQUAL(-1, result);
}

void test_GetStatusValue(void)
{
    // given
    thermal_service_init();

    // when
    uint8_t status = thermal_service_get_status_value();

    // then
    TEST_ASSERT_EQUAL(STATUS_IDLE, status);
}

void test_StateTransitionIdleToHeating(void)
{
    // given
    thermal_service_init();
    thermal_service_on_temp_received(TEMP_CELSIUS_TO_TENTHS(10.0f)); // Below TEMP_CRITICAL_LOW

    // when
    thermal_service_update();

    // then
    TEST_ASSERT_EQUAL(1, heater_set_command_fake.call_count);
    TEST_ASSERT_EQUAL(HEATER_CMD_ON, heater_set_command_fake.arg0_val);
    TEST_ASSERT_EQUAL(STATUS_HEATING, thermal_service_get_status_value());
}

void test_StateTransitionIdleToMonitoringHigh(void)
{
    // given
    thermal_service_init();
    thermal_service_on_temp_received(TEMP_CELSIUS_TO_TENTHS(38.0f)); // Above TEMP_OPTIMAL_MAX

    // when
    thermal_service_update();

    // then
    TEST_ASSERT_EQUAL(STATUS_MONITORING_HIGH, thermal_service_get_status_value());
}

void test_StateTransitionIdleToFault(void)
{
    // given
    thermal_service_init();
    thermal_service_on_temp_received(TEMP_CELSIUS_TO_TENTHS(45.0f)); // Above TEMP_CRITICAL_HIGH

    // when
    thermal_service_update();

    // then
    TEST_ASSERT_EQUAL(STATUS_FAULT, thermal_service_get_status_value());
}

void test_StateTransitionHeatingToIdle(void)
{
    // given
    thermal_service_init();
    thermal_service_on_temp_received(TEMP_CELSIUS_TO_TENTHS(10.0f)); // Start heating
    thermal_service_update();
    RESET_FAKE(heater_set_command);

    thermal_service_on_temp_received(TEMP_CELSIUS_TO_TENTHS(22.0f)); // In optimal range

    // when
    thermal_service_update();

    // then
    TEST_ASSERT_EQUAL(1, heater_set_command_fake.call_count);
    TEST_ASSERT_EQUAL(HEATER_CMD_OFF, heater_set_command_fake.arg0_val);
    TEST_ASSERT_EQUAL(STATUS_IDLE, thermal_service_get_status_value());
}

void test_StateTransitionHeatingToMonitoringHigh(void)
{
    // given
    thermal_service_init();
    thermal_service_on_temp_received(TEMP_CELSIUS_TO_TENTHS(10.0f)); // Start heating
    thermal_service_update();
    RESET_FAKE(heater_set_command);

    thermal_service_on_temp_received(TEMP_CELSIUS_TO_TENTHS(38.0f)); // Above optimal

    // when
    thermal_service_update();

    // then
    TEST_ASSERT_EQUAL(1, heater_set_command_fake.call_count);
    TEST_ASSERT_EQUAL(HEATER_CMD_OFF, heater_set_command_fake.arg0_val);
    TEST_ASSERT_EQUAL(STATUS_MONITORING_HIGH, thermal_service_get_status_value());
}

void test_StateTransitionHeatingToFault(void)
{
    // given
    thermal_service_init();
    thermal_service_on_temp_received(TEMP_CELSIUS_TO_TENTHS(10.0f)); // Start heating
    thermal_service_update();
    RESET_FAKE(heater_set_command);

    thermal_service_on_temp_received(TEMP_CELSIUS_TO_TENTHS(45.0f)); // Critical high

    // when
    thermal_service_update();

    // then
    TEST_ASSERT_EQUAL(1, heater_set_command_fake.call_count);
    TEST_ASSERT_EQUAL(HEATER_CMD_OFF, heater_set_command_fake.arg0_val);
    TEST_ASSERT_EQUAL(STATUS_FAULT, thermal_service_get_status_value());
}

void test_StateTransitionMonitoringHighToIdle(void)
{
    // given
    thermal_service_init();
    thermal_service_on_temp_received(TEMP_CELSIUS_TO_TENTHS(38.0f)); // Monitor high
    thermal_service_update();

    thermal_service_on_temp_received(TEMP_CELSIUS_TO_TENTHS(30.0f)); // Back to optimal

    // when
    thermal_service_update();

    // then
    TEST_ASSERT_EQUAL(STATUS_IDLE, thermal_service_get_status_value());
}

void test_StateTransitionMonitoringHighToFault(void)
{
    // given
    thermal_service_init();
    thermal_service_on_temp_received(TEMP_CELSIUS_TO_TENTHS(38.0f)); // Monitor high
    thermal_service_update();

    thermal_service_on_temp_received(TEMP_CELSIUS_TO_TENTHS(45.0f)); // Critical high

    // when
    thermal_service_update();

    // then
    TEST_ASSERT_EQUAL(STATUS_FAULT, thermal_service_get_status_value());
}

void test_StateTransitionFaultToIdle(void)
{
    // given
    thermal_service_init();
    thermal_service_on_temp_received(TEMP_CELSIUS_TO_TENTHS(45.0f)); // Fault
    thermal_service_update();

    thermal_service_on_temp_received(TEMP_CELSIUS_TO_TENTHS(25.0f)); // Back to optimal

    // when
    thermal_service_update();

    // then
    TEST_ASSERT_EQUAL(STATUS_IDLE, thermal_service_get_status_value());
}

void test_IdleRemainsIdleInOptimalRange(void)
{
    // given
    thermal_service_init();
    thermal_service_on_temp_received(TEMP_CELSIUS_TO_TENTHS(25.0f)); // Optimal range

    // when
    thermal_service_update();

    // then
    TEST_ASSERT_EQUAL(0, heater_set_command_fake.call_count);
    TEST_ASSERT_EQUAL(STATUS_IDLE, thermal_service_get_status_value());
}

static void test_task(void *pvParameters)
{
    (void)pvParameters;

    UNITY_BEGIN();

    RUN_TEST(test_StateToString);
    RUN_TEST(test_OnTempReceived);
    RUN_TEST(test_GetStatusNull);
    RUN_TEST(test_GetStatusValue);
    RUN_TEST(test_StateTransitionIdleToHeating);
    RUN_TEST(test_StateTransitionIdleToMonitoringHigh);
    RUN_TEST(test_StateTransitionIdleToFault);
    RUN_TEST(test_StateTransitionHeatingToIdle);
    RUN_TEST(test_StateTransitionHeatingToMonitoringHigh);
    RUN_TEST(test_StateTransitionHeatingToFault);
    RUN_TEST(test_StateTransitionMonitoringHighToIdle);
    RUN_TEST(test_StateTransitionMonitoringHighToFault);
    RUN_TEST(test_StateTransitionFaultToIdle);
    RUN_TEST(test_IdleRemainsIdleInOptimalRange);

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

