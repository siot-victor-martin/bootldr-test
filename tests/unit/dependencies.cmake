# This file centralizes all external project declarations.

include(FetchContent)

# --- payload-ci-tools ---
FetchContent_Declare(
    payload-ci-tools
    GIT_REPOSITORY git@github.com:Sateliot/payload-ci-tools.git
    GIT_TAG        origin/main
)

# --- unity ---
FetchContent_Declare(
    unity
    GIT_REPOSITORY https://github.com/ThrowTheSwitch/Unity.git
    GIT_TAG        v2.6.1
)

# --- fff ---
FetchContent_Declare(
    fff
    GIT_REPOSITORY https://github.com/meekrosoft/fff.git
    GIT_TAG        origin/master
)
