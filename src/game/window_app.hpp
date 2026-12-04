#pragma once

#include "core/world.hpp"

#include <string>

namespace transport::game {

// What --screenshot and --bench asked for. The defaults mean normal play.
struct ScreenshotSettings {
    std::string path;    // save one frame here as a PNG, then quit; empty means play
    int benchFrames = 0; // time this many frames, with vsync off, before the shot
};

// Opens the game window and runs until the player closes it.
// If `shot.path` is not empty, the window stays hidden and never takes
// keyboard focus. It saves one frame there and quits. With benchFrames > 0
// it first times that many frames and prints one BENCH_RESULT line.
// Returns the process exit code.
int runWindowed(core::World& world, const ScreenshotSettings& shot);

} // namespace transport::game
