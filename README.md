# libhal-rtos Application Template

This is a template repository for embedded applications built with [libhal-rtos](https://github.com/Sateliot/libhal-rtos). It provides a complete project structure, build system, testing framework, and CI/CD pipeline that serves as a starting point for new embedded software projects.

**Getting Started**: You can use this template by:
- Clicking the **"Use this template"** button on GitHub to create a new repository
- Cloning this repository directly: `git clone git@github.com:Sateliot/libhal-rtos-app-template.git`

## Demo Application: Satellite Battery Thermal Controller

This template includes a complete demo implementation of a thermal controller for satellite battery management. The demo application monitors battery temperature and controls heating elements to maintain optimal operating conditions via CAN bus communication.

This demo serves as a reference implementation showcasing:
- Modular architecture with clear separation of concerns
- CAN bus communication handling
- State machine implementation
- Unit and integration testing practices
- Documentation standards

## CAN Bus Communication

### Inbound Messages (Received by Controller)

| Message ID | Name | Data Bytes | Possible Values | Description |
|------------|------|------------|-----------------|-------------|
| 0x220 | Battery Temperature Sensor | 2 | 16-bit signed integer (big-endian)<br>Range: -3276.8°C to +3276.7°C<br>Resolution: 0.1°C | Temperature reading from battery sensors |
| 0x440 | Status Request | 0 | (no data) | Request for current thermal controller status |

### Outbound Messages (Sent by Controller)

| Message ID | Name | Data Bytes | Possible Values | Description |
|------------|------|------------|-----------------|-------------|
| 0x330 | Battery Sensor ACK | 1 | 0x00 = SUCCESS<br>0xFE = INVALID_PARAM | Acknowledgment response after processing temperature data |
| 0x550 | Status Response | 1 | 0x00 = IDLE<br>0x01 = HEATING<br>0x02 = MONITORING_HIGH<br>0xFF = FAULT | Current thermal controller status |
| 0x660 | Heater Control | 1 | 0x00 = OFF<br>0x01 = ON | Sends control command to battery heater module |

## Temperature Thresholds

- **Optimal Range**: 20.0°C to 35.0°C (200 to 350 tenths)
- **Critical Low**: 15.0°C (150 tenths) - triggers heating
- **Critical High**: 40.0°C (400 tenths) - triggers fault condition

## Thermal States

- **IDLE**: Temperature within optimal range, no action needed
- **HEATING**: Temperature below critical threshold, actively heating
- **MONITORING_HIGH**: Temperature above optimal but not critical, monitoring
- **FAULT**: Critical fault condition, requires manual intervention

## Message Flow

1. **Temperature Update**: Send temperature data (ID 0x220) → Receive ACK (ID 0x330)
2. **Status Request**: Send status request (ID 0x440) → Receive status response (ID 0x550)
3. **Heater Control**: When status enters or exits **HEATING**, (ID 0x660) Heater control

---

## Development Guide

### Prerequisites

- **ARM GNU Toolchain**: `arm-none-eabi-gcc`
- **CMake**: Version 3.20 or higher
- **Doxygen**: For documentation generation (optional)
- **Python 3 with pyserial**: For running tests (`sudo apt install python3-serial`)
- **Git SSH Access**: Required for fetching private CMake dependencies

### How to Build

This project uses CMake with a custom ARM cross-compilation toolchain targeting the SAMV71Q21B microcontroller (Cortex-M7).

```bash
# Configure the build
cmake -B build -DLIBHAL_RTOS_BOARD=devkit

# Build the project
cmake --build build
```

This will generate:
- `build/libhal-rtos-app-template.elf` - The executable in ELF format
- `build/libhal-rtos-app-template.bin` - The binary file ready for flashing

#### Flashing to Hardware

Use `edbg` or your preferred flash tool:

```bash
edbg -b -t samv71 -p -f build/libhal-rtos-app-template.bin
```

### Generate Documentation

The project uses Doxygen to generate API documentation from source code comments.

```bash
# Configure if not already done
cmake -B build

# Generate documentation
make -C build docs
```

Documentation will be generated in `build/html/`. Open `build/html/index.html` in a web browser to view.

### Static Analysis

Static code analysis is performed using **SonarQube** to detect bugs, code smells, and security vulnerabilities. Analysis runs **automatically in CI/CD** on every push and pull request.

The project is configured in `sonar-project.properties`:
- **Project Key**: `libhal-rtos-app-template`
- **Sources**: Defined in `.analysis-sources` file (currently `src/` and `include/`)
- **Tests**: `tests/unit/src/` and `tests/integration/src/`
- **Compile Commands**: Generated via CMake for C/C++ analysis

### Linting (Enforced in CI/CD)

Code formatting is enforced using **clang-format** to maintain consistent code style across the project.

#### Local Formatting

You can format your code using the `format.sh` script. This script is **not tracked** in the repository, so create it with the following content:

```bash
#!/bin/bash

TARGETS_FILE=".analysis-sources"
TESTS_DIRECTORIES="tests/unit/src\ntests/integration/src"

file_list=()

while IFS= read -r dir; do
  # Find all .c and .h files recursively in the directory
  while IFS= read -r file; do
    file_list+=("$file")
  done < <(find "$dir" -type f \( -name "*.c" -o -name "*.h" \))
done < <(cat $TARGETS_FILE && echo -e $TESTS_DIRECTORIES)

clang-format --verbose -i "${file_list[@]}"
```

The script formats:
- All `.c` and `.h` files in directories listed in `.analysis-sources`
- All test files in `tests/unit/src` and `tests/integration/src`

**Usage**: You can use this script in two ways:
1. **Manual execution**: Run `./format.sh` before committing
2. **Editor integration**: Configure as an on-save format hook in VSCode or any other editor

The choice is up to your personal preference.

#### CI/CD Enforcement

- Linting runs as a separate job in the CI/CD pipeline
- Uses [payload-ci-tools](https://github.com/Sateliot/payload-ci-tools) to check formatting
- **Pull requests with formatting violations will fail the lint check**

**Best Practice**: Format your code before committing to avoid CI/CD failures.

### CMake Dependencies

The project uses CMake's `FetchContent` to manage external dependencies. Dependencies are automatically downloaded by CMake during the configuration phase of the build.

#### Main Dependencies

Defined in `dependencies.cmake`:
- **libhal-rtos**: Real-time operating system library for embedded systems
  - Repository: `git@github.com:Sateliot/libhal-rtos.git`
  - Provides RTOS primitives and syscalls

You can add any public or private repository as a dependency. CMake will automatically clone and build them during configuration. Both GitHub public repositories and private repositories (with proper SSH credentials) are supported.

#### Local Dependencies Override

For local development, you can override dependency versions by creating `.local_dependencies.cmake` from `.local_dependencies.cmake.example`. This file is gitignored and allows you to point to different branches or local versions of dependencies without modifying the tracked `dependencies.cmake` file.

## Testing

The project includes three types of tests:
- **Unit Tests**: Test individual modules in isolation with mocked dependencies
- **Integration Tests**: Test module interactions within a single application with I/O boundaries mocked
- **System Tests**: Test interactions between multiple complete applications on real hardware (implemented in external repositories)

### Why Run Unit Tests on Real Hardware Instead of PC?

While running tests on a PC is faster, we run tests on actual ARM hardware (SAMV71Q21B) for several critical reasons:

1. **Compiler Discrepancies**: The ARM cross-compiler (`arm-none-eabi-gcc`) may behave differently than native GCC:
   - Different optimization behaviors
   - Different structure padding and alignment rules
   - Different integer promotion and type conversion behaviors
   - Different handling of undefined behavior

2. **Hardware-Specific Behavior**: Even with mocking, certain behaviors are hardware-dependent:
   - Endianness (ARM is little-endian)
   - Floating-point unit behavior (FPU flags, rounding modes)
   - Memory layout and alignment requirements
   - Interrupt behavior and timing

3. **True Validation**: Running on target hardware ensures the binary that passes tests is the exact binary that will run in production.

### How to Run Tests

#### Unit Tests

Unit tests run on a connected SAMV71 board.

```bash
# Navigate to unit tests directory
cd tests/unit

# Configure build
cmake -B build

# Build and run all unit tests
MODE=all_tests cmake --build build --target run_tests

# Run a specific test
MODE=test_heater cmake --build build --target run_tests

# Alternative with Ninja
MODE=all_tests ninja -C build run_tests
```

**Requirements**:
- Python 3 with pyserial library: `sudo apt install python3-serial`
- SAMV71 board connected via EDBG debugger

#### Integration Tests

Integration tests verify end-to-end system behavior.

```bash
# Navigate to integration tests directory
cd tests/integration

# Configure build
cmake -B build

# Build, run and validate all integration tests
MODE=all_tests cmake --build build --target run_tests

# Run a specific test
MODE=test_thermal_cycles cmake --build build --target run_tests

# Alternative with Ninja
MODE=all_tests ninja -C build run_tests
```

### Mocking: Unit vs Integration vs System Tests

#### Unit Tests
- **Purpose**: Test a specific module in isolation
- **Mocking Strategy**: 
  - Each test suite (file) focuses on testing one specific module
  - Other modules that the tested module interacts with are mocked
  - **No real hardware interaction** - all peripherals and external dependencies are mocked
  - Allows testing of edge cases and error conditions
  - Fast execution and deterministic results
  - Example: Test `thermal_service.c` by mocking the heater module and CAN message handlers it depends on

#### Integration Tests
- **Purpose**: Test interactions between multiple modules
- **Mocking Strategy**:
  - The application is structured with separate modules for input/output (CAN messages, GPIO, etc.)
  - We mock only the I/O modules to stimulate the system and validate outputs
  - Internal business logic modules interact with each other without mocking
  - Tests verify that modules work together correctly
  - Example: Mock CAN input messages and GPIO outputs, then verify the thermal controller correctly processes inputs and triggers appropriate outputs through the entire module chain

#### System Tests
- **Purpose**: Test the interaction of multiple, complete applications running on real hardware
- **Testing Strategy**:
  - **No mocking** - tests run on actual hardware with real peripherals
  - Multiple applications are deployed to separate microcontrollers
  - Tests verify end-to-end communication and behavior between applications
  - Validates real-world timing, communication protocols, and hardware interactions
  - Example: Deploy the thermal controller application to one SAMV71 board and a CAN bus simulator application to another board, then verify complete system behavior with real CAN communication
  - **Note**: The setup for automated system tests is planned for future implementation

**Key Differences**: 
- **Unit tests** verify *correctness of individual modules* with all dependencies mocked
- **Integration tests** verify *correctness of module interactions* with only I/O boundaries mocked
- **System tests** verify *correctness of multi-application systems* on real hardware with no mocking

## CI/CD

The project uses **GitHub Actions** for continuous integration and deployment.

### Pipeline Overview

The CI/CD pipeline (`.github/workflows/main.yml`) consists of 5 jobs:

1. **Build**: Compile project, generate docs, run static analysis
2. **Lint**: Check code formatting
3. **Unit Tests**: Run unit tests on hardware via Tests runner server
4. **Integration Tests**: Run integration tests on hardware
5. **Release**: Create GitHub release with automatic versioning (main branch only)

### Setup Requirements

#### GitHub Secrets

The following secrets must be configured in repository settings:

| Secret | Description |
|--------|-------------|
| `SONAR_DN` | SonarQube server domain name |
| `SONAR_PROJECT_TOKEN` | SonarQube project authentication token |
| `SERVICE_ACCOUNT_PRIVATE_KEY` | SSH private key for accessing private repositories and test hardware |

#### GitHub Variables

| Variable | Description |
|----------|-------------|
| `TESTS_RUNNER_USER` | Username for Test runner server |
| `TESTS_RUNNER_HOST` | Hostname/IP of RTest runner server |

### Branch Protection Rules

**Recommended branch protection for `main` branch**:

- ✅ Require pull request before merging
  - Require approvals: 1 minimum
- ✅ Require status checks to pass before merging
  - Required checks:
    - `Build`
    - `Lint`
    - `Unit Tests`
    - `Integration Tests`
- ✅ Require branches to be up to date before merging
- ✅ Require linear history (squash merging recommended)
- ✅ Do not allow bypassing the above settings (even for administrators)

### Automated Testing

Tests run automatically on:
- Every push to `main` branch
- Every pull request (opened or synchronized)

**Test Execution**:
1. Tests are built inside Docker container with ARM cross-compiler
2. Test binaries (`.bin` files) are copied to Test runner server
3. Test runner server flashes binaries to connected SAMV71 board via EDBG
4. Python runner script executes tests and collects results
5. Results are uploaded as JUnit XML reports
6. Test reports are displayed in GitHub Actions UI

**Concurrency Control**: Unit and integration tests use concurrency groups (`samv71-tests-runner`) to prevent simultaneous hardware access.

### Automated Linting

- Runs in isolated Docker container (`xianpengshen/clang-tools:20`)
- Uses `payload-ci-tools/lint.sh` script
- Checks formatting of all source and header files
- **Failures block PR merging**

## Semantic Versioning Releases

The project follows **Semantic Versioning** (semver): `MAJOR.MINOR.PATCH`

### Automated Versioning

Releases are created automatically when changes are merged to `main`:

1. **Version Calculation**: 
   - CI/CD reads the latest Git tag (e.g., `v0.1.0`)
   - Automatically increments the PATCH version (e.g., `v0.1.1`)
   
2. **Release Process**:
   - Updates `include/version.h` with new version and commit hash
   - Creates Git commit: `[skip ci] Bump to version X.Y.Z for release`
   - Tags commit with version (e.g., `v0.1.1`)
   - Pushes commit and tag to repository
   - Creates GitHub Release with:
     - Binary artifacts (`*.bin` files)
     - Documentation (`docs.zip`)
     - Release notes from PR squash message

### Manual Initial Setup

⚠️ **IMPORTANT**: You must create the initial Git tag manually before CI/CD can auto-increment versions.

```bash
# Create initial tag (only needed once)
git tag v0.1.0
git push origin v0.1.0
```

### Manual Version Bumps

For MAJOR or MINOR version changes, manually tag before merging to `main`:

```bash
# For breaking changes (MAJOR)
git tag v2.0.0
git push origin v2.0.0

# For new features (MINOR)
git tag v0.2.0
git push origin v0.2.0
```

Subsequent merges will auto-increment from this new base version.

### Skipping CI/CD

The release commit includes `[skip ci]` in the message to prevent recursive pipeline triggers.
