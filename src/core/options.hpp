#pragma once

#include "core/math.hpp"

#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <string_view>

namespace transport::core {

// What the player (or an agent) asked for on the command line.
struct Options {
    bool headless = false;
    std::uint64_t frames = 600; // only used in headless mode
    bool showHelp = false;
    std::string screenshotPath; // --screenshot PATH: hidden window, save one frame as PNG, quit

    // Where the camera starts. Empty means the usual start.
    std::optional<Vec2> lookAt;      // --look-at X,Y: ground point in map meters
    std::optional<float> viewHeight; // --view-height M: meters of ground, screen top to bottom
    int benchFrames = 0; // --bench N: time N frames before the screenshot; 0 means no timing
};

// --bench draws at most this many timed frames. The cap stops a typo such
// as 1000000000 from running for hours, and it keeps the count in an int.
inline constexpr int kMaxBenchFrames = 100000;

// Either valid options, or an error message. Never both.
struct ParseResult {
    std::optional<Options> options;
    std::string error;
};

// Parses the arguments AFTER the program name.
// Supported: --headless, --frames N, --screenshot PATH, --look-at X,Y,
// --view-height M, --bench N, --help.
[[nodiscard]] ParseResult parseOptions(std::span<const std::string_view> args);

[[nodiscard]] std::string_view usageText();

} // namespace transport::core
