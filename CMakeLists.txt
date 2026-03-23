cmake_minimum_required(VERSION 3.20)
project(Thermometer CXX C ASM)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Build options
option(BUILD_TARGET_TEST "Build unit tests" ON)
option(BUILD_TARGET_SIM "Build simulator" ON)

# FetchContent for external libraries
include(FetchContent)

# Google Test
if(BUILD_TARGET_TEST)
  FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.17.0
  )
  set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
  FetchContent_MakeAvailable(googletest)
endif()

# FFF (Fake Function Framework)
if(BUILD_TARGET_TEST)
  FetchContent_Declare(
    fff
    GIT_REPOSITORY https://github.com/meekrosoft/fff.git
    GIT_TAG master
  )
  FetchContent_MakeAvailable(fff)
endif()

# ============================================================================
# Common Compiler Options
# ============================================================================

function(add_common_compile_options target_name)
  target_compile_options(${target_name} PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall -Wextra -Wpedantic>
    $<$<CXX_COMPILER_ID:MSVC>:/W4>
  )
endfunction()

# ============================================================================
# Target: Simulator
# ============================================================================

if(BUILD_TARGET_SIM)
  add_executable(simulator
    ${CMAKE_CURRENT_SOURCE_DIR}/global_defs.c
    ${CMAKE_CURRENT_SOURCE_DIR}/app/app_controller.c
    ${CMAKE_CURRENT_SOURCE_DIR}/app/app_event_queue.c
    ${CMAKE_CURRENT_SOURCE_DIR}/app/app_fsm.c
    ${CMAKE_CURRENT_SOURCE_DIR}/app/app_os.c
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/simple-fifo/byte_fifo.c
    ${CMAKE_CURRENT_SOURCE_DIR}/targets/sim/main.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/targets/sim/hal_button_sim.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/targets/sim/hal_display_sim.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/targets/sim/hal_mcu_sim.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/targets/sim/hal_sensor_sim.cpp
  )

  target_include_directories(simulator PRIVATE
    .
    app/
    lib/etl/include/
    lib/simple-fifo/
    targets/sim/
  )

  add_common_compile_options(simulator)
endif()

# ============================================================================
# Target: Unit Tests
# ============================================================================

if(BUILD_TARGET_TEST)
  enable_testing()

  set(UNIT_TEST_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/global_defs.c
    ${CMAKE_CURRENT_SOURCE_DIR}/app/app_controller.c
    ${CMAKE_CURRENT_SOURCE_DIR}/app/app_fsm.c
    ${CMAKE_CURRENT_SOURCE_DIR}/targets/test/mocks.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/targets/test/main.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/targets/test/test_controller.cpp
  )

  add_executable(unit_tests ${UNIT_TEST_SOURCES})

  target_include_directories(unit_tests PRIVATE
    .  
    app/
    lib/etl/include
    lib/simple-fifo/
    lib/fff/
    targets/test/
    ${fff_SOURCE_DIR}
  )

  target_link_libraries(unit_tests PRIVATE
    gtest
    gtest_main
  )

  add_common_compile_options(unit_tests)

  # Register tests with CTest
  include(GoogleTest)
  gtest_discover_tests(unit_tests)

endif()