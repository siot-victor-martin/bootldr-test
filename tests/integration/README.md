# Integration Tests

This directory contains integration tests for the libhal-rtos application template. Integration tests verify that multiple modules work together correctly by testing their interactions with only the I/O boundaries mocked.

## Overview

### Purpose

Integration tests focus on testing **how multiple modules interact** within the complete application. Unlike unit tests which isolate individual modules, integration tests verify:

- End-to-end workflows across multiple modules
- Correct data flow between components
- State transitions in complex scenarios
- System behavior under realistic conditions
- Timing and concurrency behaviors

### Testing Strategy

The key principle is **mock only the I/O layer**:

- **What's Mocked**: External I/O interfaces (CAN messages, GPIO, UART, etc.)
- **What's Real**: All application logic modules run without mocking
- **Result**: Tests verify that the complete module chain processes inputs and produces correct outputs

For example, in the thermal controller application:
- ✅ **Mock**: `messaging` module (CAN communication)
- ✅ **Real**: `routing`, `thermal_service`, `heater`, `status_reporter` modules all interact naturally
- ✅ **Validate**: Inject CAN messages → verify correct output CAN messages are sent

### Testing Frameworks

Integration tests use the same frameworks as unit tests:

- **[Unity](https://github.com/ThrowTheSwitch/Unity)** (v2.6.1): Provides test assertions and test runner infrastructure
- **[FFF (Fake Function Framework)](https://github.com/meekrosoft/fff)**: Provides function mocking for I/O boundaries

### Why Run on Real Hardware?

Integration tests execute on the actual target hardware (SAMV71Q21B microcontroller) for the same reasons as unit tests:

1. **True RTOS Behavior**: Validate actual task scheduling, priorities, and concurrency
2. **Timing Accuracy**: Real hardware timing for delays and message processing
3. **Architecture Validation**: Ensure correct behavior on ARM Cortex-M7 with actual FPU
4. **Complete Binary Validation**: The tested binary is identical to production

For more details, see the [main README](../../README.md#why-run-unit-tests-on-real-hardware-instead-of-pc).

## Available Tests

| Test File | Modules Tested | Description |
|-----------|----------------|-------------|
| `test_thermal_cycles.c` | Routing, Thermal Service, Heater, Status Reporter | Complete thermal control workflows including all state transitions, boundary conditions, and error handling |

## Running Tests

### Prerequisites

- **Hardware**: SAMV71Q21B board connected via EDBG debugger
- **Software**: 
  - ARM GNU Toolchain (`arm-none-eabi-gcc`)
  - CMake 3.20 or higher
  - Python 3 with pyserial: `sudo apt install python3-serial`

### Build and Run

```bash
# Navigate to integration tests directory
cd tests/integration

# Configure build (first time only)
cmake -B build

# Run all integration tests
MODE=all_tests cmake --build build --target run_tests

# Run a specific test
MODE=test_thermal_cycles cmake --build build --target run_tests

# Alternative with Ninja
MODE=all_tests ninja -C build run_tests
MODE=test_thermal_cycles ninja -C build run_tests
```

### Test Output

Tests produce:
- **Console output**: Real-time test results showing state transitions
- **JUnit XML report**: `test_report.xml` for CI/CD integration
- **Binary artifacts**: `build/<test_name>.bin` and `build/<test_name>.elf`

## Test Structure

### Anatomy of an Integration Test File

Integration tests follow a structure similar to unit tests but with key differences:

```c
#include <stdio.h>
#include "HAL_Console.h"
#include "HAL_Init.h"
#include "HAL_Thread.h"

// Include application modules (not mocked)
#include "app_config.h"
#include "routing.h"
#include "thermal_app_entrypoint.h"

// Include I/O modules to mock
#include "messaging.h"

#include "fff.h"
#include "unity.h"

DEFINE_FFF_GLOBALS

// Mock only I/O functions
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

// Custom fake implementations if needed
void messaging_rx_task_custom_fake(void *pvParameters)
{
    (void)pvParameters;
    HAL_Thread_Terminate(osThreadGetId());
}

// Run before each test
void setUp(void)
{
    FFF_FAKES_LIST(RESET_FAKE);
    FFF_RESET_HISTORY();
    thermal_system_init();  // Initialize the system under test
}

void tearDown(void)
{
    // Cleanup if needed
}

// Helper function to inject messages
void simulate_incoming_message(const message_t *msg)
{
    routing_on_message_received(msg);
}

// Integration test - tests complete workflows
void test_CompleteWorkflow(void)
{
    // given: Initial state
    message_t temp_msg = {
        .id = CAN_ID_BATTERY_SENSOR,
        .data = {0x00, 0xFA},  // 25°C
        .len = 2
    };
    
    // when: Process message through system
    simulate_incoming_message(&temp_msg);
    osDelay(HAL_MS_TO_TICKS(300U));  // Allow async processing
    
    // then: Verify outputs at I/O boundary
    TEST_ASSERT_EQUAL(1, messaging_send_battery_ack_fake.call_count);
    TEST_ASSERT_EQUAL(BATTERY_ACK_SUCCESS, messaging_send_battery_ack_fake.arg0_val);
    
    // Continue testing state transitions...
}

// Test task (runs in RTOS context)
static void test_integration_task(void *pvParameters)
{
    (void)pvParameters;
    
    UNITY_BEGIN();
    RUN_TEST(test_CompleteWorkflow);
    UNITY_END();
    
    osThreadExit();
}

// Main function - initializes complete system
int main(void)
{
    HAL_Init();
    
    // Configure mocks with custom implementations
    messaging_rx_task_fake.custom_fake = messaging_rx_task_custom_fake;
    
    // Initialize system
    if (thermal_system_init() != 0)
    {
        printf_blocking("[main] thermal_system_init() failed.\r\n");
        while (1) {}
    }
    
    // Create test task
    const osThreadAttr_t testTaskAttr = {
        .stack_size = HAL_MIN_TASK_STACK * 6,
        .priority = osPriorityNormal,
        .name = "test_integration_task",
    };
    osThreadNew(test_integration_task, NULL, &testTaskAttr);
    
    // Create application tasks
    if (thermal_system_create_tasks() != 0)
    {
        printf_blocking("[main] thermal_system_create_tasks() failed.\r\n");
        while (1) {}
    }
    
    // Start RTOS
    if (osKernelStart() != osOK)
    {
        printf_blocking("[main] osKernelStart() failed.\r\n");
        while (1) {}
    }
    
    return 0;
}
```

### Key Differences from Unit Tests

| Aspect | Unit Tests | Integration Tests |
|--------|-----------|------------------|
| **Scope** | Single module | Multiple interacting modules |
| **Mocking** | All dependencies | Only I/O boundaries |
| **Test Duration** | Fast (single operations) | Slower (complete workflows) |
| **Delays** | Minimal | Required for async processing |
| **Initialization** | Module-specific setup | Complete system initialization |
| **Assertions** | Module outputs | System-level outputs |
| **Test Complexity** | Simple, focused | Complex scenarios with state transitions |

## Writing New Integration Tests

### Step 1: Identify Test Scope

Determine what end-to-end workflow you want to test:
- Complete feature workflows
- State machine transitions
- Error handling across modules
- Edge cases spanning multiple components

### Step 2: Define I/O Boundaries

Identify which modules handle I/O and should be mocked:

```c
// Mock CAN messaging
FAKE_VALUE_FUNC(int, messaging_send_command, uint8_t)

// Mock GPIO
FAKE_VOID_FUNC(gpio_set_pin, uint8_t, bool)

// Mock UART
FAKE_VALUE_FUNC(int, uart_write, uint8_t*, size_t)
```

### Step 3: Create Helper Functions

Build test utilities to stimulate the system:

```c
// Inject input messages
void simulate_incoming_message(const message_t *msg)
{
    routing_on_message_received(msg);
}

// Helper to create messages
message_t create_temp_message(int16_t temp_tenths)
{
    return (message_t){
        .id = CAN_ID_BATTERY_SENSOR,
        .data = {(temp_tenths >> 8) & 0xFF, temp_tenths & 0xFF},
        .len = 2
    };
}
```

### Step 4: Write Workflow Tests

Test complete scenarios with Given-When-Then structure:

```c
void test_HeatingCycle(void)
{
    // given: System at optimal temperature
    message_t temp_msg = create_temp_message(250);  // 25.0°C
    simulate_incoming_message(&temp_msg);
    osDelay(HAL_MS_TO_TICKS(300U));
    
    // then: System remains idle
    TEST_ASSERT_EQUAL(0, messaging_send_heating_command_fake.call_count);
    
    // given: Temperature drops to critical
    temp_msg = create_temp_message(120);  // 12.0°C
    RESET_FAKE(messaging_send_heating_command);
    
    // when: Cold temperature received
    simulate_incoming_message(&temp_msg);
    osDelay(HAL_MS_TO_TICKS(300U));
    
    // then: Heating activates
    TEST_ASSERT_EQUAL(1, messaging_send_heating_command_fake.call_count);
    TEST_ASSERT_EQUAL(HEATER_ON, messaging_send_heating_command_fake.arg0_val);
    
    // given: Temperature recovers
    temp_msg = create_temp_message(220);  // 22.0°C
    RESET_FAKE(messaging_send_heating_command);
    
    // when: Normal temperature received
    simulate_incoming_message(&temp_msg);
    osDelay(HAL_MS_TO_TICKS(300U));
    
    // then: Heating deactivates
    TEST_ASSERT_EQUAL(1, messaging_send_heating_command_fake.call_count);
    TEST_ASSERT_EQUAL(HEATER_OFF, messaging_send_heating_command_fake.arg0_val);
}
```

### Step 5: Test State Transitions

Verify the system correctly transitions through all states:

```c
void test_AllStateTransitions(void)
{
    // Test path: IDLE → HEATING → IDLE → MONITORING_HIGH → IDLE → FAULT
    
    // Each transition should:
    // 1. Set up preconditions (given)
    // 2. Trigger the transition (when)
    // 3. Verify the new state and outputs (then)
    // 4. Reset fakes for next transition
}
```

### Step 6: Include Error Cases

Test how the system handles errors across modules:

```c
void test_ErrorRecovery(void)
{
    // Test invalid inputs
    // Test out-of-range values
    // Test malformed messages
    // Test recovery from fault states
}
```

## Important Timing Considerations

### Use Delays for Async Processing

Integration tests involve real RTOS tasks processing messages asynchronously:

```c
// Send message
simulate_incoming_message(&msg);

// Wait for async processing
osDelay(HAL_MS_TO_TICKS(300U));

// Now check results
TEST_ASSERT_EQUAL(expected_count, fake_function_fake.call_count);
```

### Typical Delay Values

- **After message injection**: 100-300ms for processing
- **After state transitions**: 200-500ms for tasks to complete
- **Complex operations**: 500-1000ms for multi-step workflows

**Note**: Delays should be long enough for reliable operation but short enough to keep test execution reasonable.

## Common Unity Assertions

```c
// Equality checks
TEST_ASSERT_EQUAL(expected, actual)
TEST_ASSERT_EQUAL_INT(expected, actual)
TEST_ASSERT_EQUAL_UINT8(expected, actual)

// Boolean checks
TEST_ASSERT_TRUE(condition)
TEST_ASSERT_FALSE(condition)

// Pointer checks
TEST_ASSERT_NULL(pointer)
TEST_ASSERT_NOT_NULL(pointer)

// Memory comparison
TEST_ASSERT_EQUAL_MEMORY(expected, actual, length)

// Custom message on failure
TEST_ASSERT_EQUAL_MESSAGE(expected, actual, "State should be HEATING")
```

## Common FFF Patterns for Integration Tests

### Verify Call Sequences

```c
// Check that operations happened in correct order
TEST_ASSERT_EQUAL(1, messaging_send_battery_ack_fake.call_count);
// ... do something else ...
TEST_ASSERT_EQUAL(1, messaging_send_heating_command_fake.call_count);
// Heating command should come after ACK
```

### Track State Changes

```c
// Initial state
simulate_incoming_message(&temp_msg);
osDelay(HAL_MS_TO_TICKS(300U));

// First check
TEST_ASSERT_EQUAL(STATUS_IDLE, messaging_send_status_message_fake.arg0_val);

// Trigger transition
RESET_FAKE(messaging_send_status_message);
simulate_incoming_message(&cold_temp_msg);
osDelay(HAL_MS_TO_TICKS(300U));

// Second check
TEST_ASSERT_EQUAL(STATUS_HEATING, messaging_send_status_message_fake.arg0_val);
```

### Custom Fake Implementations

```c
// Create custom behavior for mocked I/O
static int custom_send_command(uint8_t command)
{
    // Custom logic here
    return (command < 2) ? 0 : -1;
}

// Assign in main() before starting system
messaging_send_heating_command_fake.custom_fake = custom_send_command;
```

## Best Practices

1. **Test Complete Workflows**: Each test should exercise a meaningful end-to-end scenario
2. **Mock Only I/O**: Let application logic modules interact naturally
3. **Use Realistic Timing**: Include appropriate delays for async operations
4. **Test All State Transitions**: Cover every possible state change
5. **Include Boundary Conditions**: Test edge cases and limits
6. **Test Error Paths**: Verify graceful handling of invalid inputs
7. **Reset Fakes Between Checks**: Use `RESET_FAKE()` to track new calls
8. **Use Descriptive Messages**: Add context to assertions for easier debugging
9. **Keep Tests Independent**: Each test should work regardless of execution order
10. **Document Complex Scenarios**: Explain multi-step workflows with comments

## Example Test Scenarios

### Nominal Operation

```c
void test_NormalTemperatureMonitoring(void)
{
    // Test optimal temperature range
    // Verify system remains in IDLE
    // Ensure no unnecessary state changes
}
```

### State Machine Coverage

```c
void test_AllStateTransitions(void)
{
    // IDLE → HEATING (cold temp)
    // HEATING → IDLE (warming up)
    // IDLE → MONITORING_HIGH (hot temp)
    // MONITORING_HIGH → IDLE (cooling down)
    // Any state → FAULT (critical condition)
}
```

### Error Handling

```c
void test_InvalidInputHandling(void)
{
    // Out-of-range temperatures
    // Malformed messages (wrong length)
    // Unknown message IDs
    // Invalid parameters
}
```

### Boundary Conditions

```c
void test_TemperatureBoundaries(void)
{
    // Test exactly at TEMP_OPTIMAL_MIN
    // Test exactly at TEMP_OPTIMAL_MAX
    // Test just below and just above boundaries
    // Verify correct state transitions at edges
}
```

### Recovery Scenarios

```c
void test_FaultRecovery(void)
{
    // Enter FAULT state
    // Send valid recovery data
    // Verify system returns to normal operation
}
```

## Integration vs Unit vs System Tests

| Test Type | Scope | Mocking | Hardware | Example |
|-----------|-------|---------|----------|---------|
| **Unit** | Single module | All dependencies | Target MCU | Test `heater.c` with mocked `messaging` |
| **Integration** | Multiple modules | Only I/O boundaries | Target MCU | Test complete thermal cycle with mocked CAN |
| **System** | Multiple applications | None | Real hardware | Two MCUs communicating via real CAN bus |

**When to Use Integration Tests**:
- Verify module interactions work correctly
- Test complete feature workflows
- Validate state machine behavior
- Ensure proper data flow through system
- Catch integration bugs that unit tests miss

## Integration with CI/CD

Integration tests run automatically in the CI/CD pipeline:

- **Trigger**: Every push to `main` and every pull request
- **Environment**: Docker container with ARM toolchain + Test runner server
- **Hardware**: SAMV71Q21B board connected to Test runner
- **Concurrency**: Uses `samv71-tests-runner` group to prevent parallel execution
- **Results**: JUnit XML reports uploaded as GitHub Actions artifacts
- **Status**: Test failures block PR merging

See the [main README](../../README.md#cicd) for complete CI/CD documentation.

## Additional Resources

- [Unity Documentation](https://github.com/ThrowTheSwitch/Unity/blob/master/docs/UnityAssertionsReference.md)
- [FFF Documentation](https://github.com/meekrosoft/fff)
- [Main Project README](../../README.md)
- [Unit Tests README](../unit/README.md)
