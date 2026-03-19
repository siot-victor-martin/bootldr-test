cmake_minimum_required(VERSION 3.20)

set(PARENT_PROJECT_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../..)
set(CMAKE_TOOLCHAIN_FILE ${PARENT_PROJECT_DIR}/toolchain.cmake)
project(integration-tests C)

###############################################################################
### Include dependencies
###############################################################################

find_package(Python3 COMPONENTS Interpreter REQUIRED) # For tests runner

if(EXISTS .local_dependencies.cmake)
    include(.local_dependencies.cmake)
endif()
include(dependencies.cmake)

FetchContent_Populate(payload-ci-tools) # For tests runner

FetchContent_MakeAvailable(unity)

FetchContent_MakeAvailable(fff)

set(LIBHAL_RTOS_BOARD "devkit" CACHE STRING "" FORCE)
add_subdirectory(${PARENT_PROJECT_DIR} build) # This defines variable ${PARENT_PROJECT_NAME} & library ${PARENT_PROJECT_NAME}_lib

###############################################################################
### Test sources
###############################################################################

file(GLOB SRC_TESTS ${CMAKE_CURRENT_SOURCE_DIR}/src/${TEST}.c ${CMAKE_CURRENT_SOURCE_DIR}/src/startup_samv71q21b.c)

###############################################################################
### Linking
###############################################################################

add_executable(${TEST}.elf ${SRC_TESTS})

set(CFLAGS
    -g
    -Wall
    -Wpedantic
    -Wextra
    -Wunused
    -Wunused-parameter
    -Wsign-compare
    -Wformat=2
    -Wdouble-promotion
    -Wformat-overflow=2
    -Wnull-dereference
    -Wimplicit-fallthrough
    -Wduplicated-cond
    -Wlogical-op
    -Wswitch
    -Wswitch-enum
    -Walloc-zero
    -Wcast-align=strict
    -Wfloat-equal
    -Wmisleading-indentation
    -Wuninitialized
    -Wunreachable-code
    -Wshadow
    -Wstrict-prototypes
    -fdiagnostics-color=always
    -Werror
)
target_compile_options(${TEST}.elf PRIVATE ${CFLAGS})

target_link_libraries(${TEST}.elf PRIVATE
    ${PARENT_PROJECT_NAME}_lib
    unity
    fff
)

###############################################################################
### Test runner utility
###############################################################################

add_custom_target(
    run_tests
    COMMAND ${Python3_EXECUTABLE} ${payload-ci-tools_SOURCE_DIR}/edbg_tests_runner.py
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    USES_TERMINAL
)

###############################################################################
### Post-build commands
###############################################################################

add_custom_command(TARGET ${TEST}.elf POST_BUILD 
    COMMAND ${CMAKE_SIZE}
    $<TARGET_FILE:${TEST}.elf>
)

# Convert ELF to BIN after building
add_custom_command(TARGET ${TEST}.elf POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O binary
    $<TARGET_FILE:${TEST}.elf>
    ${CMAKE_BINARY_DIR}/${TEST}.bin
)
