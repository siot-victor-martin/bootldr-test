# This file centralizes all external project declarations.

include(FetchContent)

# --- libhal-rtos ---
FetchContent_Declare(
    libhal-rtos
    GIT_REPOSITORY git@github.com:Sateliot/libhal-rtos.git
    GIT_TAG        v0.1.57
)
