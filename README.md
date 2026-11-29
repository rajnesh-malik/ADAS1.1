# ADAS1.1
ADAS Framework v1.1 – Event Manager + Execution Scheduler.
# New functionality

Component = Function
EventManager-Publish and dispatch events

Event=Standard event structure

ExecutionScheduler-Control application cycles

ApplicationManager-Execute registered applications

SensorManager-Acquire radar measurements

Logger-Record execution activity

# Build and execute ADAS v1.1
Open CMD in your project directory:
cmd
cd C:\Users\rajne\source\repos\ADAS

# Step 1 – Configure CMake
cmd
cmake -S . -B build -G "Visual Studio 17 2022" -A x64

# Step 2 – Build
cmd
cmake --build build --config Release

# Step 3 – Run FCW tests
cmd
ctest --test-dir build -C Release --output-on-failure
Expected:

Test results

Expected

text
Test #1: FCW_Tests ............... Passed
Test #2: Event_Manager_Tests ..... Passed

100% tests passed

# Step 4 – Run the platform
cmd
build\Release\adas_app.exe

# Expected execution flow
Your output should resemble:


[INFO] Starting ADAS Platform v1.1
[INFO] ADAS configuration loaded
[INFO] Registered sensor: RadarSimulator
[INFO] Initialized sensor: RadarSimulator
[INFO] Registered application: Forward Collision Warning
[INFO] FCW application initialized

[INFO] ADAS initialization successful
[INFO] Execution Scheduler started

[INFO] Starting execution cycle: 1
[INFO] Sensor event received - Cycle: 1
[INFO] FCW: No warning
[INFO] Completed execution cycle: 1

[INFO] Starting execution cycle: 2
[INFO] Sensor event received - Cycle: 2
[WARNING] FCW: Forward collision warning
[INFO] Completed execution cycle: 2

[INFO] Starting execution cycle: 3
[INFO] Sensor event received - Cycle: 3
[ERROR] FCW: Critical collision warning
[INFO] Completed execution cycle: 3
