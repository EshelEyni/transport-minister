# Third-party libraries, fetched at configure time and pinned to release tags.
# To upgrade one, change its GIT_TAG, rebuild, and run all tests.
include(FetchContent)

# SYSTEM marks the include folders as system headers, so their warnings
# never break our /WX build.

# --- raylib: window, input, 2D drawing (only needed by the game) ---
if(TM_BUILD_GAME)
    set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(BUILD_GAMES OFF CACHE BOOL "" FORCE)
    set(CUSTOMIZE_BUILD OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG 6.2
        GIT_SHALLOW TRUE
        SYSTEM)
    FetchContent_MakeAvailable(raylib)
endif()

# --- doctest: unit tests ---
if(TM_BUILD_TESTS)
    set(DOCTEST_NO_INSTALL ON CACHE BOOL "" FORCE)
    FetchContent_Declare(doctest
        GIT_REPOSITORY https://github.com/doctest/doctest.git
        GIT_TAG v2.5.3
        GIT_SHALLOW TRUE
        SYSTEM)
    FetchContent_MakeAvailable(doctest)
endif()

# Milestone 1 adds nlohmann/json here, for the map file loader. Haganav pins
# it as the v3.12.0 release tarball with this SHA-256:
# 42f6e95cad6ec532fd372391373363b62a14af6d771056dbfc86160e6dfff7aa
