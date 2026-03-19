#include <stdio.h>

#include "HAL_Console.h"
#include "HAL_Init.h"
#include "HAL_Thread.h"

#include "app_config.h"
#include "messaging.h"
#include "routing.h"
#include "thermal_app_entrypoint.h"

#include "fff.h"
#include "unity.h"

DEFINE_FFF_GLOBALS

FAKE_VALUE_FUNC(int, messaging_init)
FAKE_VALUE_FUNC(int, messaging_send_heating_command, uint8_t)
FAKE_VALUE_FUNC(int, messaging_send_status_message, uint8_t)
FAKE_VALUE_FUNC(int, messaging_send_battery_ack, uint8_t)
FAKE_VOID_FUNC(messaging_rx_task, void *)

#define FFF_FAKES_LIST(FAKE)              \
    FAKE(messaging_init)                  \
    FAKE(messaging_send_heating_command)  \
    FAKE(messaging_send_status_message)   \
    FAKE(messaging_send_battery_ack)      \
    FAKE(messaging_rx_task)

void messaging_rx_task_custom_fake(void *pvParameters)
{
    (void)pvParameters;

    HAL_Thread_Terminate(osThreadGetId());
}

void setUp(void)
{
    // Register resets
    FFF_FAKES_LIST(RESET_FAKE);

    // Reset common FFF internal structures
    FFF_RESET_HISTORY();

    thermal_system_init();
}

void tearDown(void)
{
}

void simulate_incoming_message(const message_t *msg)
{
    routing_on_message_received(msg);
}

void test_NominalFullStateCycle(void)
{
    // given
    message_t temp_msg = {
        .id = CAN_ID_BATTERY_SENSOR,
        .data = {0x00, 0xFA}, // 25ºC; in optimal range
        .len = 2
    };
    message_t status_req = {.id = CAN_ID_STATUS_REQUEST, .data = {0}, .len = 0};
    // System at IDLE

    // when
    simulate_incoming_message(&temp_msg);
    osDelay(HAL_MS_TO_TICKS(300U));
    simulate_incoming_message(&status_req);
    osDelay(HAL_MS_TO_TICKS(100U));

    // then
    TEST_ASSERT_EQUAL(1, messaging_send_battery_ack_fake.call_count);
    TEST_ASSERT_EQUAL(BATTERY_ACK_SUCCESS, messaging_send_battery_ack_fake.arg0_val);
    TEST_ASSERT_EQUAL(1, messaging_send_status_message_fake.call_count);
    TEST_ASSERT_EQUAL(STATUS_IDLE, messaging_send_status_message_fake.arg0_val);
    TEST_ASSERT_EQUAL(0, messaging_send_heating_command_fake.call_count);

    // given - Cold temperature, transition to HEATING
    temp_msg.data[0] = 0x00;
    temp_msg.data[1] = 0x78; // 12.0ºC; below critical low
    RESET_FAKE(messaging_send_battery_ack);
    RESET_FAKE(messaging_send_status_message);
    RESET_FAKE(messaging_send_heating_command);
    // System at IDLE

    // when
    simulate_incoming_message(&temp_msg);
    osDelay(HAL_MS_TO_TICKS(300U));
    simulate_incoming_message(&status_req);
    osDelay(HAL_MS_TO_TICKS(100U));

    // then
    TEST_ASSERT_EQUAL(1, messaging_send_battery_ack_fake.call_count);
    TEST_ASSERT_EQUAL(BATTERY_ACK_SUCCESS, messaging_send_battery_ack_fake.arg0_val);
    TEST_ASSERT_EQUAL(1, messaging_send_heating_command_fake.call_count);
    TEST_ASSERT_EQUAL(HEATER_ON, messaging_send_heating_command_fake.arg0_val);
    TEST_ASSERT_EQUAL(1, messaging_send_status_message_fake.call_count);
    TEST_ASSERT_EQUAL(STATUS_HEATING, messaging_send_status_message_fake.arg0_val);

    // given - Gradual warming, remain in HEATING
    temp_msg.data[0] = 0x00;
    temp_msg.data[1] = 0x96; // 15.0ºC; still below optimal
    RESET_FAKE(messaging_send_battery_ack);
    RESET_FAKE(messaging_send_status_message);
    RESET_FAKE(messaging_send_heating_command);
    // System at HEATING

    // when
    simulate_incoming_message(&temp_msg);
    osDelay(HAL_MS_TO_TICKS(300U));
    simulate_incoming_message(&status_req);
    osDelay(HAL_MS_TO_TICKS(100U));

    // then
    TEST_ASSERT_EQUAL(1, messaging_send_battery_ack_fake.call_count);
    TEST_ASSERT_EQUAL(0, messaging_send_heating_command_fake.call_count); // Still heating
    TEST_ASSERT_EQUAL(1, messaging_send_status_message_fake.call_count);
    TEST_ASSERT_EQUAL(STATUS_HEATING, messaging_send_status_message_fake.arg0_val);

    // given - Reaching optimal, return to IDLE
    temp_msg.data[0] = 0x00;
    temp_msg.data[1] = 0xDC; // 22.0ºC; in optimal range
    RESET_FAKE(messaging_send_battery_ack);
    RESET_FAKE(messaging_send_status_message);
    RESET_FAKE(messaging_send_heating_command);
    // System at HEATING

    // when
    simulate_incoming_message(&temp_msg);
    osDelay(HAL_MS_TO_TICKS(300U));
    simulate_incoming_message(&status_req);
    osDelay(HAL_MS_TO_TICKS(100U));

    // then
    TEST_ASSERT_EQUAL(1, messaging_send_battery_ack_fake.call_count);
    TEST_ASSERT_EQUAL(1, messaging_send_heating_command_fake.call_count);
    TEST_ASSERT_EQUAL(HEATER_OFF, messaging_send_heating_command_fake.arg0_val);
    TEST_ASSERT_EQUAL(1, messaging_send_status_message_fake.call_count);
    TEST_ASSERT_EQUAL(STATUS_IDLE, messaging_send_status_message_fake.arg0_val);

    // given - Temperature rises, transition to MONITORING_HIGH
    temp_msg.data[0] = 0x01;
    temp_msg.data[1] = 0x72; // 37.0ºC; above optimal
    RESET_FAKE(messaging_send_battery_ack);
    RESET_FAKE(messaging_send_status_message);
    RESET_FAKE(messaging_send_heating_command);
    // System at IDLE

    // when
    simulate_incoming_message(&temp_msg);
    osDelay(HAL_MS_TO_TICKS(300U));
    simulate_incoming_message(&status_req);
    osDelay(HAL_MS_TO_TICKS(100U));

    // then
    TEST_ASSERT_EQUAL(1, messaging_send_battery_ack_fake.call_count);
    TEST_ASSERT_EQUAL(0, messaging_send_heating_command_fake.call_count);
    TEST_ASSERT_EQUAL(1, messaging_send_status_message_fake.call_count);
    TEST_ASSERT_EQUAL(STATUS_MONITORING_HIGH, messaging_send_status_message_fake.arg0_val);

    // given - Cooling down, return to IDLE
    temp_msg.data[0] = 0x01;
    temp_msg.data[1] = 0x40; // 32.0ºC; back to optimal
    RESET_FAKE(messaging_send_battery_ack);
    RESET_FAKE(messaging_send_status_message);
    RESET_FAKE(messaging_send_heating_command);
    // System at MONITORING_HIGH

    // when
    simulate_incoming_message(&temp_msg);
    osDelay(HAL_MS_TO_TICKS(300U));
    simulate_incoming_message(&status_req);
    osDelay(HAL_MS_TO_TICKS(100U));

    // then
    TEST_ASSERT_EQUAL(1, messaging_send_battery_ack_fake.call_count);
    TEST_ASSERT_EQUAL(0, messaging_send_heating_command_fake.call_count);
    TEST_ASSERT_EQUAL(1, messaging_send_status_message_fake.call_count);
    TEST_ASSERT_EQUAL(STATUS_IDLE, messaging_send_status_message_fake.arg0_val);

    // given - Final validation, stable IDLE
    temp_msg.data[0] = 0x01;
    temp_msg.data[1] = 0x18; // 28.0ºC; optimal
    RESET_FAKE(messaging_send_battery_ack);
    RESET_FAKE(messaging_send_status_message);
    RESET_FAKE(messaging_send_heating_command);
    // System at IDLE

    // when
    simulate_incoming_message(&temp_msg);
    osDelay(HAL_MS_TO_TICKS(300U));
    simulate_incoming_message(&status_req);
    osDelay(HAL_MS_TO_TICKS(100U));

    // then
    TEST_ASSERT_EQUAL(1, messaging_send_battery_ack_fake.call_count);
    TEST_ASSERT_EQUAL(0, messaging_send_heating_command_fake.call_count);
    TEST_ASSERT_EQUAL(1, messaging_send_status_message_fake.call_count);
    TEST_ASSERT_EQUAL(STATUS_IDLE, messaging_send_status_message_fake.arg0_val);
}

void test_IrregularTemperatureHandling(void)
{
    // given
    message_t temp_msg = {
        .id = CAN_ID_BATTERY_SENSOR,
        .data = {0x00, 0xFA}, // 25ºC; in optimal range
        .len = 2
    };
    // System at IDLE

    // when
    simulate_incoming_message(&temp_msg);
    osDelay(HAL_MS_TO_TICKS(300U));

    // then
    TEST_ASSERT_EQUAL(0, messaging_send_heating_command_fake.call_count);

    // given - Sudden drop to extreme cold
    temp_msg.data[0] = 0x00;
    temp_msg.data[1] = 0x32; // 5.0ºC; sudden drop
    RESET_FAKE(messaging_send_battery_ack);
    RESET_FAKE(messaging_send_heating_command);
    // System at IDLE

    // when
    simulate_incoming_message(&temp_msg);
    osDelay(HAL_MS_TO_TICKS(300U));

    // then
    TEST_ASSERT_EQUAL(1, messaging_send_battery_ack_fake.call_count);
    TEST_ASSERT_EQUAL(BATTERY_ACK_SUCCESS, messaging_send_battery_ack_fake.arg0_val);
    TEST_ASSERT_EQUAL(1, messaging_send_heating_command_fake.call_count);
    TEST_ASSERT_EQUAL(HEATER_ON, messaging_send_heating_command_fake.arg0_val);

    // given - Wild temperature spike to critical during heating
    temp_msg.data[0] = 0x01;
    temp_msg.data[1] = 0xA4; // 42.0ºC; jump to critical high
    RESET_FAKE(messaging_send_battery_ack);
    RESET_FAKE(messaging_send_status_message);
    RESET_FAKE(messaging_send_heating_command);
    message_t status_req = {.id = CAN_ID_STATUS_REQUEST, .data = {0}, .len = 0};
    // System at HEATING

    // when
    simulate_incoming_message(&temp_msg);
    osDelay(HAL_MS_TO_TICKS(300U));
    simulate_incoming_message(&status_req);
    osDelay(HAL_MS_TO_TICKS(100U));

    // then
    TEST_ASSERT_EQUAL(1, messaging_send_battery_ack_fake.call_count);
    TEST_ASSERT_EQUAL(BATTERY_ACK_SUCCESS, messaging_send_battery_ack_fake.arg0_val);
    TEST_ASSERT_EQUAL(1, messaging_send_heating_command_fake.call_count);
    TEST_ASSERT_EQUAL(HEATER_OFF, messaging_send_heating_command_fake.arg0_val);
    TEST_ASSERT_EQUAL(1, messaging_send_status_message_fake.call_count);
    TEST_ASSERT_EQUAL(STATUS_FAULT, messaging_send_status_message_fake.arg0_val);

    // given - Invalid temperature out of range (too low)
    temp_msg.data[0] = 0xFD;
    temp_msg.data[1] = 0xA8; // -60.0ºC; invalid
    RESET_FAKE(messaging_send_battery_ack);
    RESET_FAKE(messaging_send_status_message);
    RESET_FAKE(messaging_send_heating_command);
    // System at FAULT

    // when
    simulate_incoming_message(&temp_msg);
    osDelay(HAL_MS_TO_TICKS(300U));
    simulate_incoming_message(&status_req);
    osDelay(HAL_MS_TO_TICKS(100U));

    // then
    TEST_ASSERT_EQUAL(1, messaging_send_battery_ack_fake.call_count);
    TEST_ASSERT_EQUAL(BATTERY_ACK_INVALID_PARAM, messaging_send_battery_ack_fake.arg0_val);
    TEST_ASSERT_EQUAL(0, messaging_send_heating_command_fake.call_count); // Temperature not updated
    TEST_ASSERT_EQUAL(1, messaging_send_status_message_fake.call_count);
    TEST_ASSERT_EQUAL(STATUS_FAULT, messaging_send_status_message_fake.arg0_val); // Remains in FAULT

    // given - Invalid temperature out of range (too high)
    temp_msg.data[0] = 0x04;
    temp_msg.data[1] = 0xB0; // 120.0ºC; invalid
    RESET_FAKE(messaging_send_battery_ack);
    RESET_FAKE(messaging_send_heating_command);
    // System at FAULT

    // when
    simulate_incoming_message(&temp_msg);
    osDelay(HAL_MS_TO_TICKS(300U));

    // then
    TEST_ASSERT_EQUAL(1, messaging_send_battery_ack_fake.call_count);
    TEST_ASSERT_EQUAL(BATTERY_ACK_INVALID_PARAM, messaging_send_battery_ack_fake.arg0_val);
    TEST_ASSERT_EQUAL(0, messaging_send_heating_command_fake.call_count);

    // given - Malformed message with wrong length
    temp_msg.data[0] = 0x00;
    temp_msg.data[1] = 0xFA;
    temp_msg.data[2] = 0x00;
    temp_msg.len = 3; // Wrong length
    RESET_FAKE(messaging_send_battery_ack);
    // System at FAULT

    // when
    simulate_incoming_message(&temp_msg);
    osDelay(HAL_MS_TO_TICKS(300U));

    // then
    TEST_ASSERT_EQUAL(1, messaging_send_battery_ack_fake.call_count);
    TEST_ASSERT_EQUAL(BATTERY_ACK_INVALID_PARAM, messaging_send_battery_ack_fake.arg0_val);

    // given - Recovery to valid temperature
    temp_msg.data[0] = 0x01;
    temp_msg.data[1] = 0x0E; // 27.0ºC; valid, optimal
    temp_msg.len = 2;        // Correct length
    RESET_FAKE(messaging_send_battery_ack);
    RESET_FAKE(messaging_send_status_message);
    RESET_FAKE(messaging_send_heating_command);
    // System at FAULT

    // when
    simulate_incoming_message(&temp_msg);
    osDelay(HAL_MS_TO_TICKS(300U));
    simulate_incoming_message(&status_req);
    osDelay(HAL_MS_TO_TICKS(100U));

    // then
    TEST_ASSERT_EQUAL(1, messaging_send_battery_ack_fake.call_count);
    TEST_ASSERT_EQUAL(BATTERY_ACK_SUCCESS, messaging_send_battery_ack_fake.arg0_val);
    TEST_ASSERT_EQUAL(1, messaging_send_status_message_fake.call_count);
    TEST_ASSERT_EQUAL(STATUS_IDLE, messaging_send_status_message_fake.arg0_val); // Recovered

    // given - Boundary value testing: TEMP_OPTIMAL_MIN (20.0ºC)
    temp_msg.data[0] = 0x00;
    temp_msg.data[1] = 0xC8; // 20.0ºC; at boundary
    RESET_FAKE(messaging_send_heating_command);
    // System at IDLE

    // when
    simulate_incoming_message(&temp_msg);
    osDelay(HAL_MS_TO_TICKS(300U));

    // then
    TEST_ASSERT_EQUAL(0, messaging_send_heating_command_fake.call_count); // Remains IDLE

    // given - Boundary value: TEMP_OPTIMAL_MAX (35.0ºC)
    temp_msg.data[0] = 0x01;
    temp_msg.data[1] = 0x5E; // 35.0ºC; at boundary
    RESET_FAKE(messaging_send_heating_command);
    // System at IDLE

    // when
    simulate_incoming_message(&temp_msg);
    osDelay(HAL_MS_TO_TICKS(300U));

    // then
    TEST_ASSERT_EQUAL(0, messaging_send_heating_command_fake.call_count); // Remains IDLE

    // given - Just above TEMP_OPTIMAL_MAX (35.1ºC)
    temp_msg.data[0] = 0x01;
    temp_msg.data[1] = 0x5F; // 35.1ºC; just above boundary
    RESET_FAKE(messaging_send_status_message);
    // System at IDLE

    // when
    simulate_incoming_message(&temp_msg);
    osDelay(HAL_MS_TO_TICKS(300U));
    simulate_incoming_message(&status_req);
    osDelay(HAL_MS_TO_TICKS(100U));

    // then
    TEST_ASSERT_EQUAL(1, messaging_send_status_message_fake.call_count);
    TEST_ASSERT_EQUAL(STATUS_MONITORING_HIGH, messaging_send_status_message_fake.arg0_val);

    // given - Unknown message ID
    message_t unknown_msg = {
        .id = 0xABCD, .data = {0x12, 0x34},
             .len = 2
    };
    RESET_FAKE(messaging_send_battery_ack);
    RESET_FAKE(messaging_send_status_message);
    // System at MONITORING_HIGH

    // when
    simulate_incoming_message(&unknown_msg);
    osDelay(HAL_MS_TO_TICKS(300U));

    // then
    TEST_ASSERT_EQUAL(0, messaging_send_battery_ack_fake.call_count);    // No ACK for unknown message
    TEST_ASSERT_EQUAL(0, messaging_send_status_message_fake.call_count); // No status change

    // given - Final stabilization
    temp_msg.id = CAN_ID_BATTERY_SENSOR;
    temp_msg.data[0] = 0x00;
    temp_msg.data[1] = 0xFA; // 25.0ºC; optimal
    temp_msg.len = 2;
    RESET_FAKE(messaging_send_status_message);
    // System at MONITORING_HIGH

    // when
    simulate_incoming_message(&temp_msg);
    osDelay(HAL_MS_TO_TICKS(300U));
    simulate_incoming_message(&status_req);
    osDelay(HAL_MS_TO_TICKS(100U));

    // then
    TEST_ASSERT_EQUAL(1, messaging_send_status_message_fake.call_count);
    TEST_ASSERT_EQUAL(STATUS_IDLE, messaging_send_status_message_fake.arg0_val);
}

static void test_integration_task(void *pvParameters)
{
    (void)pvParameters;

    // Start Unity test framework
    UNITY_BEGIN();

    RUN_TEST(test_NominalFullStateCycle);
    RUN_TEST(test_IrregularTemperatureHandling);

    UNITY_END();

    osThreadExit();
}

int main(void)
{
    // Initialize HAL
    HAL_Init();

    messaging_rx_task_fake.custom_fake = messaging_rx_task_custom_fake;

    if (thermal_system_init() != 0)
    {
        printf_blocking("[main] thermal_system_init() failed.\r\n");
        while (1)
        {
        }
    }

    const osThreadAttr_t testTaskAttr = {
        .stack_size = HAL_MIN_TASK_STACK * 6,
        .priority = osPriorityNormal,
        .name = "test_integration_task",
    };
    osThreadNew(test_integration_task, NULL, &testTaskAttr);

    if (thermal_system_create_tasks() != 0)
    {
        printf_blocking("[main] thermal_system_create_tasks() failed.\r\n");
        while (1)
        {
        }
    }

    if (osKernelStart() != osOK)
    {
        printf_blocking("[main] osKernelStart() failed.\r\n");
        while (1)
        {
        }
    }

    // Should never reach here
    return 0;
}
