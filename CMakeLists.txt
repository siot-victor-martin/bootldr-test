cmake_minimum_required(VERSION 3.20)

set(CMAKE_TOOLCHAIN_FILE ${CMAKE_CURRENT_SOURCE_DIR}/toolchain.cmake)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON) # For static analysis with SonarQube
set(PROJECT_NAME libhal-rtos-app-template)
project(${PROJECT_NAME} VERSION 0.1.0 LANGUAGES C)

###############################################################################
### Include dependencies
###############################################################################

if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/.local_dependencies.cmake)
    include(${CMAKE_CURRENT_SOURCE_DIR}/.local_dependencies.cmake)
endif()
include(${CMAKE_CURRENT_SOURCE_DIR}/dependencies.cmake)

FetchContent_MakeAvailable(libhal-rtos)
set_property(TARGET libhal-rtos PROPERTY INTERPROCEDURAL_OPTIMIZATION OFF)

###############################################################################
### Compilation flags
###############################################################################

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

###############################################################################
### Define project as library
###############################################################################

file(GLOB PROJECT_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.c
)

set(PROJECT_INCLUDES
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_library(${PROJECT_NAME}_lib ${PROJECT_SOURCES})

set(PARENT_PROJECT_NAME ${PROJECT_NAME} PARENT_SCOPE) # For test CMakeLists.txt

target_include_directories(${PROJECT_NAME}_lib PUBLIC ${PROJECT_INCLUDES})

target_compile_options(${PROJECT_NAME}_lib PRIVATE ${CFLAGS})

target_link_libraries(${PROJECT_NAME}_lib
    PUBLIC libhal-rtos
    PRIVATE libhal-rtos-syscalls
)

###############################################################################
### Linking
###############################################################################

set(CMAKE_EXECUTABLE_SUFFIX ".elf")

file(GLOB MAIN_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/src/main/*.c
)

add_executable(${PROJECT_NAME} ${MAIN_SOURCES})

target_compile_options(${PROJECT_NAME} PRIVATE ${CFLAGS})

target_link_libraries(${PROJECT_NAME} PRIVATE
    ${PROJECT_NAME}_lib
)

###############################################################################
### Post-build commands
###############################################################################

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    # This code only runs when this CMakeLists.txt is the top-level project.
    add_custom_command(TARGET ${CMAKE_PROJECT_NAME} POST_BUILD 
        COMMAND ${CMAKE_SIZE}
        $<TARGET_FILE:${CMAKE_PROJECT_NAME}>
    )

    # Convert ELF to BIN after building
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_OBJCOPY} -O binary
        $<TARGET_FILE:${PROJECT_NAME}>
        ${CMAKE_BINARY_DIR}/${PROJECT_NAME}.bin
    )
endif()

###############################################################################
### Documentation generation with Doxygen
###############################################################################

find_package(Doxygen QUIET)

if(DOXYGEN_FOUND)
    set(DOXYGEN_PROJECT_NAME ${PROJECT_NAME})
    set(DOXYGEN_PROJECT_VERSION ${PROJECT_VERSION})
    set(DOXYGEN_OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR})

    doxygen_add_docs(docs
        ${PROJECT_SOURCE_DIR}/README.md ${PROJECT_SOURCE_DIR}/include
        COMMENT "Generate unified docs for the project and its dependencies"
    )
else()
    message(STATUS "Doxygen not found. 'doc' target will not be available.")
endif()
