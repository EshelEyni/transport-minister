add_executable(tm_tests
    test_main.cpp
    test_bidi.cpp
    test_fixed_timestep.cpp
    test_frame_stats.cpp
    test_headless.cpp
    test_map_camera.cpp
    test_options.cpp
    test_world.cpp
)
target_link_libraries(tm_tests PRIVATE tm_core doctest::doctest)
tm_set_warnings(tm_tests)

add_test(NAME tm_tests COMMAND tm_tests)

# Tests read sample files from this folder.
target_compile_definitions(tm_tests PRIVATE
    TM_TEST_DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/data")
