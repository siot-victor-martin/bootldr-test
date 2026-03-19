# Unit Tests

This directory contains unit tests for the libhal-rtos application template. Unit tests verify the correctness of individual modules in isolation by mocking their dependencies.

## Overview

### Purpose

Unit tests focus on testing **one specific module at a time** while mocking all other modules and external dependencies. This approach allows us to:

- Verify module logic in isolation
- Test edge cases and error conditions systematically  
- Ensure each module behaves correctly regardless of external factors
- Catch bugs early in development
- Enable confident refactoring

### Testing Frameworks

The unit tests use two industry-standard testing frameworks:

- **[Unity](https://github.com/ThrowTheSwitch/Unity)** (v2.6.1): Provides test assertions and test runner infrastructure
- **[FFF (Fake Function Framework)](https://github.com/meekrosoft/fff)**: Provides function mocking capabilities for dependency injection

### Why Run on Real Hardware?

Unlike typical unit tests that run on a PC, these tests execute on the actual target hardware (SAMV71Q21B microcontroller). This ensures:

1. **Compiler Compatibility**: ARM cross-compiler behavior matches production environment
2. **Architecture Validation**: Endianness, alignment, and FPU behavior are correct
3. **True Validation**: The binary that passes tests is identical to production binaries

For more details, see the [main README](../../README.md#why-run-unit-tests-on-real-hardware-instead-of-pc).

## Available Tests

| Test File | Module Under Test | Description |
|-----------|-------------------|-------------|
| `test_heater.c` | `heater.c` | Heater control logic and command handling |
| `test_routing.c` | `routing.c` | CAN message routing and dispatch logic |
| `test_status_reporter.c` | `status_reporter.c` | Status reporting and request handling |
| `test_thermal_service.c` | `thermal_service.c` | Thermal control state machine and temperature thresholds |

## Running Tests

### Prerequisites

- **Hardware**: SAMV71Q21B board connected via EDBG debugger
- **Software**: 
  - ARM GNU Toolchain (`arm-none-eabi-gcc`)
  - CMake 3.20 or higher
  - Python 3 with pyserial: `sudo apt install python3-serial`

### Build and Run

```bash
# Navigate to unit tests directory
cd tests/unit

# Configure build (first time only)
cmake -B build

# Run all unit tests
MODE=all_tests cmake --build build --target run_tests

# Run a specific test
MODE=test_heater cmake --build build --target run_tests
MODE=test_routing cmake --build build --target run_tests
MODE=test_status_reporter cmake --build build --target run_tests
MODE=test_thermal_service cmake --build build --target run_tests

# Alternative with Ninja
MODE=all_tests ninja -C build run_tests
MODE=test_heater ninja -C build run_tests
```

### Test Output

Tests produce:
- **Console output**: Real-time test results and pass/fail status
- **JUnit XML report**: `test_report.xml` for CI/CD integration
- **Binary artifacts**: `build/<test_name>.bin` and `build/<test_name>.elf`

## Test Structure

### Anatomy of a Test File

Each test file follows a consistent structure:

```c
#include "HAL_Init.h"
#include "module_under_test.h"
#include "dependency_module.h"
#include "fff.h"
#include "unity.h"

DEFINE_FFF_GLOBALS

// Define fake functions for dependencies
FAKE_VALUE_FUNC(int, dependency_function, uint8_t)

// List all fakes for easy reset
#define FFF_FAKES_LIST(FAKE) \
    FAKE(dependency_function)

// Run before each test
void setUp(void)
{
    FFF_FAKES_LIST(RESET_FAKE);
    FFF_RESET_HISTORY();
}

// Run after each test
void tearDown(void)
{
    // Cleanup if needed
}

// Individual test cases
void test_SomeFeature(void)
{
    // given: Setup test conditions
    // when: Execute the code under test
    // then: Assert expected outcomes
}

// Test task (runs in RTOS context)
static void test_task(void *pvParameters)
{
    (void)pvParameters;
    
    UNITY_BEGIN();
    RUN_TEST(test_SomeFeature);
    UNITY_END();
    
    osThreadExit();
}

// Main function (starts RTOS)
int main(void)
{
    HAL_Init();
    
    const osThreadAttr_t testTaskAttr = {
        .stack_size = HAL_MIN_TASK_STACK * 4,
        .priority = osPriorityNormal,
        .name = "test_task",
    };
    osThreadNew(test_task, NULL, &testTaskAttr);
    
    osKernelStart();
    return 0;
}
```

### Key Components

1. **Fake Function Definitions**: Mock external dependencies using FFF macros
   - `FAKE_VALUE_FUNC(return_type, function_name, arg_types...)` for functions with return values
   - `FAKE_VOID_FUNC(function_name, arg_types...)` for void functions

2. **setUp/tearDown**: Executed before/after each test to ensure clean state
   - Reset all fakes to default behavior
   - Clear call history

3. **Test Functions**: Individual test cases using Given-When-Then pattern
   - **Given**: Set up preconditions and configure fake behavior
   - **When**: Execute the function under test
   - **Then**: Assert expected outcomes using Unity assertions

4. **Test Task**: Wraps test execution in an RTOS task context
   - Required because the modules under test may use RTOS primitives
   - Calls `UNITY_BEGIN()`, runs tests, calls `UNITY_END()`

## Writing New Tests

### Step 1: Create Test File

Create `src/test_<module_name>.c` following the structure above.

### Step 2: Define Mocks

Identify dependencies that need mocking and define fake functions:

```c
// For a function: int send_message(uint8_t *data, size_t len)
FAKE_VALUE_FUNC(int, send_message, uint8_t*, size_t)

// For a function: void set_led(bool state)
FAKE_VOID_FUNC(set_led, bool)
```

### Step 3: Write Test Cases

Follow the Given-When-Then pattern:

```c
void test_FeatureReturnsExpectedValue(void)
{
    // given
    send_message_fake.return_val = 0;  // Mock will return success
    
    // when
    int result = module_function_under_test(42);
    
    // then
    TEST_ASSERT_EQUAL(0, result);
    TEST_ASSERT_EQUAL(1, send_message_fake.call_count);
    TEST_ASSERT_EQUAL(42, send_message_fake.arg0_val);
}
```

### Step 4: Register Test

Add your test to the test task:

```c
static void test_task(void *pvParameters)
{
    UNITY_BEGIN();
    RUN_TEST(test_FeatureReturnsExpectedValue);
    RUN_TEST(test_AnotherFeature);
    // Add more tests...
    UNITY_END();
    osThreadExit();
}
```

### Step 5: Run Your Test

```bash
MODE=test_<module_name> cmake --build build --target run_tests
```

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

// Floating point
TEST_ASSERT_EQUAL_FLOAT(expected, actual)
TEST_ASSERT_FLOAT_WITHIN(delta, expected, actual)

// Custom message on failure
TEST_ASSERT_EQUAL_MESSAGE(expected, actual, "Custom failure message")
```

## Common FFF Patterns

### Checking Function Calls

```c
// Verify function was called
TEST_ASSERT_EQUAL(1, fake_function_fake.call_count);

// Verify function arguments
TEST_ASSERT_EQUAL(expected_value, fake_function_fake.arg0_val);
TEST_ASSERT_EQUAL(expected_value, fake_function_fake.arg1_val);

// Verify call sequence
TEST_ASSERT_EQUAL(2, fake_function_fake.call_count);
```

### Setting Return Values

```c
// Set return value before test
fake_function_fake.return_val = 42;

// Use custom fake implementation
int custom_fake(int arg) {
    return arg * 2;
}
fake_function_fake.custom_fake = custom_fake;
```

### Resetting Fakes

```c
// Reset a single fake
RESET_FAKE(fake_function);

// Reset all fakes (typically in setUp)
FFF_FAKES_LIST(RESET_FAKE);
FFF_RESET_HISTORY();
```

## Best Practices

1. **One Module Per Test File**: Focus each test file on a single module
2. **Mock All Dependencies**: Mock every external function the module calls
3. **Test One Thing**: Each test case should verify one specific behavior
4. **Use Descriptive Names**: Test names should describe what they verify
5. **Follow Given-When-Then**: Structure tests for clarity
6. **Keep Tests Independent**: Tests should not depend on execution order
7. **Reset State**: Always reset fakes in setUp to avoid test pollution
8. **Test Edge Cases**: Include boundary conditions and error paths

## Integration with CI/CD

Unit tests run automatically in the CI/CD pipeline:

- **Trigger**: Every push to `main` and every pull request
- **Environment**: Docker container with ARM toolchain + Test runner server
- **Hardware**: SAMV71Q21B board connected to Test runner
- **Results**: JUnit XML reports uploaded as GitHub Actions artifacts
- **Status**: Test failures block PR merging

See the [main README](../../README.md#cicd) for complete CI/CD documentation.

## Additional Resources

- [Unity Documentation](https://github.com/ThrowTheSwitch/Unity/blob/master/docs/UnityAssertionsReference.md)
- [FFF Documentation](https://github.com/meekrosoft/fff)
- [Main Project README](../../README.md)
- [Integration Tests README](../integration/README.md)
