# tm_core: pure game logic. No raylib here, so tests run without a window.
add_library(tm_core STATIC
    core/fixed_timestep.cpp
    core/frame_stats.cpp
    core/headless.cpp
    core/map_camera.cpp
    core/options.cpp
    core/text/bidi.cpp
    core/world.cpp
)
target_include_directories(tm_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
tm_set_warnings(tm_core)

# transport_minister: the game. The raylib layer stays thin.
if(TM_BUILD_GAME)
    add_executable(transport_minister
        main.cpp
        game/window_app.cpp
    )
    target_link_libraries(transport_minister PRIVATE tm_core raylib)
    # Where to find data/ and assets/ when the game runs from another folder.
    target_compile_definitions(transport_minister PRIVATE
        TM_DATA_DIR="${PROJECT_SOURCE_DIR}/data"
        TM_ASSETS_DIR="${PROJECT_SOURCE_DIR}/assets")
    tm_set_warnings(transport_minister)
endif()
