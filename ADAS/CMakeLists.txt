
cmake_minimum_required(VERSION 3.20)

project(ADAS_Platform VERSION 1.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ==============================
# ADAS CORE LIBRARY
# ==============================

add_library(adas_core

    src/sensors/RadarSimulator.cpp

    src/applications/FCW.cpp

    src/managers/SensorManager.cpp

    src/managers/ApplicationManager.cpp

    src/services/Logger.cpp

    src/services/ConfigManager.cpp

    src/events/EventManager.cpp

    src/scheduler/ExecutionScheduler.cpp

)

target_include_directories(adas_core
    PUBLIC
    ${PROJECT_SOURCE_DIR}/include
)

# ==============================
# MAIN APPLICATION
# ==============================

add_executable(adas_app
    src/main.cpp
)

target_link_libraries(adas_app
    PRIVATE adas_core
)

set_property(TARGET adas_app PROPERTY
    VS_DEBUGGER_WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
)

# ==============================
# FCW UNIT TESTS
# ==============================

enable_testing()

add_executable(adas_tests
    tests/test_fcw.cpp
)

target_link_libraries(adas_tests
    PRIVATE adas_core
)

add_test(
    NAME FCW_Tests
    COMMAND adas_tests
)

# ==============================
# EVENT MANAGER TESTS
# ==============================

add_executable(adas_event_tests
    tests/test_event_manager.cpp
)

target_link_libraries(adas_event_tests
    PRIVATE adas_core
)

add_test(
    NAME Event_Manager_Tests
    COMMAND adas_event_tests
)
