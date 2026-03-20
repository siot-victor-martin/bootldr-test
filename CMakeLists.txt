cmake_minimum_required(VERSION 3.20)

set(CMAKE_TOOLCHAIN_FILE ${CMAKE_CURRENT_SOURCE_DIR}/toolchain.cmake)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(PROJECT_NAME samv71-bootloader)
project(${PROJECT_NAME} VERSION 0.1.0 LANGUAGES C)

if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/.local_dependencies.cmake)
    include(${CMAKE_CURRENT_SOURCE_DIR}/.local_dependencies.cmake)
endif()
include(${CMAKE_CURRENT_SOURCE_DIR}/dependencies.cmake)

FetchContent_MakeAvailable(libhal-rtos)
set_property(TARGET libhal-rtos PROPERTY INTERPROCEDURAL_OPTIMIZATION OFF)
set_property(TARGET libhal-rtos-thirdparty PROPERTY INTERPROCEDURAL_OPTIMIZATION OFF)

set(CMAKE_EXECUTABLE_SUFFIX ".elf")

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

set(BOOTLOADER_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/src/main/startup_samv71q21b.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/main/main.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/ota_bootloader.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/crc32.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/freertos_mcc_stub.c
)

add_executable(${PROJECT_NAME} ${BOOTLOADER_SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_options(${PROJECT_NAME} PRIVATE ${CFLAGS})

target_link_libraries(${PROJECT_NAME} PRIVATE
    libhal-rtos-thirdparty
    libhal-rtos-syscalls
)

set_property(TARGET ${PROJECT_NAME} PROPERTY INTERPROCEDURAL_OPTIMIZATION OFF)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_SIZE} $<TARGET_FILE:${PROJECT_NAME}>
    )

    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_OBJCOPY} -O binary
        $<TARGET_FILE:${PROJECT_NAME}>
        ${CMAKE_BINARY_DIR}/${PROJECT_NAME}.bin
    )
endif()

find_package(Doxygen QUIET)

if(DOXYGEN_FOUND)
    set(DOXYGEN_PROJECT_NAME ${PROJECT_NAME})
    set(DOXYGEN_PROJECT_VERSION ${PROJECT_VERSION})
    set(DOXYGEN_OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR})

    doxygen_add_docs(docs
        ${PROJECT_SOURCE_DIR}/README.md
        ${PROJECT_SOURCE_DIR}/include
        ${PROJECT_SOURCE_DIR}/src/main/main.c
        ${PROJECT_SOURCE_DIR}/src/ota_bootloader.c
        ${PROJECT_SOURCE_DIR}/src/crc32.c
        ${PROJECT_SOURCE_DIR}/src/freertos_mcc_stub.c
        COMMENT "Generate bootloader API docs"
    )
else()
    message(STATUS "Doxygen not found. 'docs' target will not be available.")
endif()
